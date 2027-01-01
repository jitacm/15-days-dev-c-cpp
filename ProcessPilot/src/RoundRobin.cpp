#include "Scheduler.hpp"

#include <algorithm>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <vector>

namespace processpilot {

RoundRobinScheduler::RoundRobinScheduler(int quantum) : quantum_(quantum) {
    if (quantum_ <= 0) {
        throw std::invalid_argument("Time quantum must be a positive integer.");
    }
}

ScheduleResult RoundRobinScheduler::schedule(const std::vector<Process>& processes) const {
    if (processes.empty()) {
        throw std::invalid_argument("Cannot schedule an empty process list.");
    }
    if (quantum_ <= 0) {
        throw std::invalid_argument("Time quantum must be a positive integer.");
    }

    std::vector<Process> working = processes;
    for (auto& p : working) {
        p.validate();
        p.resetRemaining();
    }

    const std::size_t n = working.size();
    std::vector<std::size_t> arrivalOrder(n);
    std::iota(arrivalOrder.begin(), arrivalOrder.end(), 0);
    std::stable_sort(arrivalOrder.begin(), arrivalOrder.end(), [&](std::size_t a, std::size_t b) {
        if (working[a].arrivalTime != working[b].arrivalTime) {
            return working[a].arrivalTime < working[b].arrivalTime;
        }
        return working[a].id < working[b].id;
    });

    std::vector<int> firstExec(n, -1);
    std::vector<int> completion(n, 0);
    std::queue<std::size_t> readyQueue;

    ScheduleResult result;
    result.algorithmName = name() + " (Q=" + std::to_string(quantum_) + ")";
    result.timeQuantum = quantum_;

    int currentTime = 0;
    std::size_t nextArrivalCursor = 0;
    std::size_t completedCount = 0;

    auto enqueueArrivalsUpTo = [&](int timeLimit) {
        while (nextArrivalCursor < n &&
               working[arrivalOrder[nextArrivalCursor]].arrivalTime <= timeLimit) {
            readyQueue.push(arrivalOrder[nextArrivalCursor]);
            ++nextArrivalCursor;
        }
    };

    enqueueArrivalsUpTo(currentTime);

    while (completedCount < n) {
        if (readyQueue.empty()) {
            int nextArr = working[arrivalOrder[nextArrivalCursor]].arrivalTime;
            if (currentTime < nextArr) {
                result.gantt.push_back(
                    GanttSlice{0, "IDLE", currentTime, nextArr, true});
                currentTime = nextArr;
            }
            enqueueArrivalsUpTo(currentTime);
            continue;
        }

        std::size_t idx = readyQueue.front();
        readyQueue.pop();

        Process& proc = working[idx];
        if (firstExec[idx] == -1) {
            firstExec[idx] = currentTime;
        }

        int sliceTime = std::min(quantum_, proc.remainingTime);
        int start = currentTime;
        int end = start + sliceTime;
        currentTime = end;
        proc.remainingTime -= sliceTime;

        result.gantt.push_back(
            GanttSlice{proc.id, "P" + std::to_string(proc.id), start, end, false});

        // Enqueue processes that arrived during this time slice before re-queuing proc.
        enqueueArrivalsUpTo(currentTime);

        if (proc.remainingTime > 0) {
            readyQueue.push(idx);
        } else {
            completion[idx] = currentTime;
            ++completedCount;
        }
    }

    std::vector<ProcessMetrics> metrics;
    metrics.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        ProcessMetrics pm;
        pm.id = working[i].id;
        pm.name = working[i].name;
        pm.arrivalTime = working[i].arrivalTime;
        pm.burstTime = working[i].burstTime;
        pm.priority = working[i].priority;
        pm.firstExecutionTime = firstExec[i];
        pm.completionTime = completion[i];
        pm.turnaroundTime = pm.completionTime - pm.arrivalTime;
        pm.waitingTime = pm.turnaroundTime - pm.burstTime;
        pm.responseTime = pm.firstExecutionTime - pm.arrivalTime;
        metrics.push_back(pm);
    }

    std::sort(metrics.begin(), metrics.end(), [](const ProcessMetrics& a, const ProcessMetrics& b) {
        return a.id < b.id;
    });

    result.processMetrics = std::move(metrics);
    result.summary = MetricsCalculator::computeAggregate(result.processMetrics, result.gantt);
    return result;
}

}  // namespace processpilot
