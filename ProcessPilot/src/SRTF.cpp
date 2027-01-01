
#include "Scheduler.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace processpilot {

ScheduleResult SRTFScheduler::schedule(
    const std::vector<Process>& processes) const {

    if (processes.empty()) {
        throw std::invalid_argument("Cannot schedule an empty process list.");
    }

    std::vector<Process> working = processes;

    for (Process& process : working) {
        process.validate();
        process.resetRemaining();
    }

    const std::size_t count = working.size();
    const std::size_t none = count;

    std::vector<bool> completed(count, false);
    std::vector<bool> started(count, false);
    std::vector<ProcessMetrics> metrics(count);

    ScheduleResult result;
    result.algorithmName = name();

    int currentTime = 0;
    std::size_t completedCount = 0;
    std::size_t running = none;

    while (completedCount < count) {
        std::size_t selected = none;
        int nextArrival = std::numeric_limits<int>::max();
        bool hasNextArrival = false;

        for (std::size_t i = 0; i < count; ++i) {
            if (completed[i]) {
                continue;
            }

            const Process& candidate = working[i];

            if (candidate.arrivalTime > currentTime) {
                if (!hasNextArrival || candidate.arrivalTime < nextArrival) {
                    nextArrival = candidate.arrivalTime;
                    hasNextArrival = true;
                }
                continue;
            }

            if (selected == none ||
                candidate.remainingTime < working[selected].remainingTime) {
                selected = i;
            } else if (candidate.remainingTime ==
                       working[selected].remainingTime) {
                if (i == running) {
                    selected = i;
                } else if (selected != running &&
                           (candidate.arrivalTime <
                                working[selected].arrivalTime ||
                            (candidate.arrivalTime ==
                                 working[selected].arrivalTime &&
                             candidate.id < working[selected].id))) {
                    selected = i;
                }
            }
        }

        if (selected == none) {
            if (!hasNextArrival) {
                throw std::logic_error(
                    "SRTF could not find an unfinished process.");
            }

            result.gantt.push_back(
                GanttSlice{0, "IDLE", currentTime, nextArrival, true});

            currentTime = nextArrival;
            running = none;
            continue;
        }

        Process& process = working[selected];

        if (!started[selected]) {
            ProcessMetrics& pm = metrics[selected];

            pm.id = process.id;
            pm.name = process.name;
            pm.arrivalTime = process.arrivalTime;
            pm.burstTime = process.burstTime;
            pm.priority = process.priority;
            pm.firstExecutionTime = currentTime;

            started[selected] = true;
        }

        int executionTime = process.remainingTime;

        if (hasNextArrival) {
            executionTime = std::min(
                executionTime, nextArrival - currentTime);
        }

        if (executionTime <= 0 ||
            executionTime >
                std::numeric_limits<int>::max() - currentTime) {
            throw std::overflow_error(
                "SRTF execution time exceeds the supported range.");
        }

        const int finishTime = currentTime + executionTime;

        if (!result.gantt.empty() &&
            !result.gantt.back().isIdle &&
            result.gantt.back().processId == process.id &&
            result.gantt.back().endTime == currentTime) {

            result.gantt.back().endTime = finishTime;
        } else {
            result.gantt.push_back(
                GanttSlice{
                    process.id,
                    "P" + std::to_string(process.id),
                    currentTime,
                    finishTime,
                    false
                });
        }

        process.remainingTime -= executionTime;
        currentTime = finishTime;
        running = selected;

        if (process.remainingTime == 0) {
            completed[selected] = true;
            ++completedCount;

            ProcessMetrics& pm = metrics[selected];

            pm.completionTime = currentTime;
            pm.turnaroundTime =
                pm.completionTime - pm.arrivalTime;
            pm.waitingTime =
                pm.turnaroundTime - pm.burstTime;
            pm.responseTime =
                pm.firstExecutionTime - pm.arrivalTime;

            running = none;
        }
    }

    std::sort(
        metrics.begin(),
        metrics.end(),
        [](const ProcessMetrics& a, const ProcessMetrics& b) {
            return a.id < b.id;
        });

    result.processMetrics = std::move(metrics);

    result.summary = MetricsCalculator::computeAggregate(
        result.processMetrics, result.gantt);

    return result;
}

}  // namespace processpilot
