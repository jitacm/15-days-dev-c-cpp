#include "Scheduler.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <vector>

namespace processpilot {

ScheduleResult SRTFScheduler::schedule(const std::vector<Process>& processes) const {
    if (processes.empty()) {
        throw std::invalid_argument("Cannot schedule an empty process list.");
    }

    std::vector<Process> working = processes;
    for (auto& p : working) {
        p.validate();
        p.resetRemaining();
    }

    const std::size_t n = working.size();
    std::vector<int> firstExecution(n, -1);
    std::vector<int> completion(n, 0);

    ScheduleResult result;
    result.algorithmName = name();

    int currentTime = 0;
    std::size_t completedCount = 0;

    while (completedCount < n) {
        std::size_t bestIdx = n;
        int nextArrival = std::numeric_limits<int>::max();

        for (std::size_t i = 0; i < n; ++i) {
            if (working[i].remainingTime == 0) {
                continue;
            }
            if (working[i].arrivalTime > currentTime) {
                if (working[i].arrivalTime < nextArrival) {
                    nextArrival = working[i].arrivalTime;
                }
                continue;
            }
            if (bestIdx == n ||
                working[i].remainingTime < working[bestIdx].remainingTime ||
                (working[i].remainingTime == working[bestIdx].remainingTime &&
                 (working[i].arrivalTime < working[bestIdx].arrivalTime ||
                  (working[i].arrivalTime == working[bestIdx].arrivalTime &&
                   working[i].id < working[bestIdx].id)))) {
                bestIdx = i;
            }
        }

        if (bestIdx == n) {
            result.gantt.push_back(
                GanttSlice{0, "IDLE", currentTime, nextArrival, true});
            currentTime = nextArrival;
            continue;
        }

        Process& proc = working[bestIdx];
        if (firstExecution[bestIdx] == -1) {
            firstExecution[bestIdx] = currentTime;
        }

        int runUntil = currentTime + proc.remainingTime;
        if (nextArrival < runUntil) {
            runUntil = nextArrival;
        }
        int sliceLength = runUntil - currentTime;
        proc.remainingTime -= sliceLength;

        if (!result.gantt.empty() && !result.gantt.back().isIdle &&
            result.gantt.back().processId == proc.id &&
            result.gantt.back().endTime == currentTime) {
            result.gantt.back().endTime = runUntil;
        } else {
            result.gantt.push_back(GanttSlice{proc.id,
                                              "P" + std::to_string(proc.id),
                                              currentTime, runUntil, false});
        }

        currentTime = runUntil;
        if (proc.remainingTime == 0) {
            completion[bestIdx] = currentTime;
            ++completedCount;
        }
    }

    std::vector<ProcessMetrics> metrics(n);
    for (std::size_t i = 0; i < n; ++i) {
        ProcessMetrics pm;
        pm.id = working[i].id;
        pm.name = working[i].name;
        pm.arrivalTime = working[i].arrivalTime;
        pm.burstTime = working[i].burstTime;
        pm.priority = working[i].priority;
        pm.firstExecutionTime = firstExecution[i];
        pm.completionTime = completion[i];
        pm.turnaroundTime = completion[i] - working[i].arrivalTime;
        pm.waitingTime = pm.turnaroundTime - working[i].burstTime;
        pm.responseTime = firstExecution[i] - working[i].arrivalTime;
        metrics[i] = pm;
    }

    std::sort(metrics.begin(), metrics.end(),
              [](const ProcessMetrics& a, const ProcessMetrics& b) {
                  return a.id < b.id;
              });

    result.processMetrics = std::move(metrics);
    result.summary =
        MetricsCalculator::computeAggregate(result.processMetrics, result.gantt);
    return result;
}

}  // namespace processpilot
