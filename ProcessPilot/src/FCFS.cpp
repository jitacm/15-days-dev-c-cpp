#include "Scheduler.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace processpilot {

ScheduleResult FCFSScheduler::schedule(const std::vector<Process>& processes) const {
    if (processes.empty()) {
        throw std::invalid_argument("Cannot schedule an empty process list.");
    }

    std::vector<Process> working = processes;
    for (auto& p : working) {
        p.validate();
        p.resetRemaining();
    }

    std::vector<std::size_t> order(working.size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        if (working[a].arrivalTime != working[b].arrivalTime) {
            return working[a].arrivalTime < working[b].arrivalTime;
        }
        return working[a].id < working[b].id;
    });

    ScheduleResult result;
    result.algorithmName = name();

    int currentTime = 0;
    std::vector<ProcessMetrics> metrics(working.size());

    for (std::size_t idx : order) {
        Process& proc = working[idx];
        if (currentTime < proc.arrivalTime) {
            result.gantt.push_back(
                GanttSlice{0, "IDLE", currentTime, proc.arrivalTime, true});
            currentTime = proc.arrivalTime;
        }

        int start = currentTime;
        int finish = start + proc.burstTime;
        currentTime = finish;
        proc.remainingTime = 0;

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
        metrics[idx] = pm;
    }

    std::sort(metrics.begin(), metrics.end(), [](const ProcessMetrics& a, const ProcessMetrics& b) {
        return a.id < b.id;
    });

    result.processMetrics = std::move(metrics);
    result.summary = MetricsCalculator::computeAggregate(result.processMetrics, result.gantt);
    return result;
}

}  // namespace processpilot
