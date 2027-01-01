#include "Scheduler.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <vector>

namespace processpilot {

ScheduleResult PriorityScheduler::schedule(const std::vector<Process>& processes) const {
    if (processes.empty()) {
        throw std::invalid_argument("Cannot schedule an empty process list.");
    }

    std::vector<Process> working = processes;
    for (auto& p : working) {
        p.validate();
        p.resetRemaining();
    }

    const std::size_t n = working.size();
    std::vector<bool> completed(n, false);
    std::vector<ProcessMetrics> metrics(n);

    ScheduleResult result;
    result.algorithmName = name();

    int currentTime = 0;
    std::size_t completedCount = 0;

    while (completedCount < n) {
        std::size_t bestIdx = n;
        int nextArrival = std::numeric_limits<int>::max();

        for (std::size_t i = 0; i < n; ++i) {
            if (completed[i]) {
                continue;
            }
            if (working[i].arrivalTime < nextArrival) {
                nextArrival = working[i].arrivalTime;
            }
            if (working[i].arrivalTime <= currentTime) {
                // Lower numerical priority value means higher scheduling priority.
                // Ties break by earlier arrivalTime, then lower Process ID.
                if (bestIdx == n ||
                    working[i].priority < working[bestIdx].priority ||
                    (working[i].priority == working[bestIdx].priority &&
                     (working[i].arrivalTime < working[bestIdx].arrivalTime ||
                      (working[i].arrivalTime == working[bestIdx].arrivalTime &&
                       working[i].id < working[bestIdx].id)))) {
                    bestIdx = i;
                }
            }
        }

        if (bestIdx == n) {
            result.gantt.push_back(
                GanttSlice{0, "IDLE", currentTime, nextArrival, true});
            currentTime = nextArrival;
            continue;
        }

        Process& proc = working[bestIdx];
        int start = currentTime;
        int finish = start + proc.burstTime;
        currentTime = finish;
        proc.remainingTime = 0;
        completed[bestIdx] = true;
        ++completedCount;

        result.gantt.push_back(
            GanttSlice{proc.id, "P" + std::to_string(proc.id), start, finish, false});

        ProcessMetrics pm;
        pm.id = proc.id;
        pm.name = proc.name;
        pm.arrivalTime = proc.arrivalTime;
        pm.burstTime = proc.burstTime;
        pm.priority = proc.priority;
        pm.firstExecutionTime = start;
        pm.completionTime = finish;
        pm.turnaroundTime = finish - proc.arrivalTime;
        pm.waitingTime = pm.turnaroundTime - proc.burstTime;
        pm.responseTime = start - proc.arrivalTime;
        metrics[bestIdx] = pm;
    }

    std::sort(metrics.begin(), metrics.end(), [](const ProcessMetrics& a, const ProcessMetrics& b) {
        return a.id < b.id;
    });

    result.processMetrics = std::move(metrics);
    result.summary = MetricsCalculator::computeAggregate(result.processMetrics, result.gantt);
    return result;
}

}  // namespace processpilot
