#include "Metrics.hpp"

namespace processpilot {

AggregateMetrics MetricsCalculator::computeAggregate(
    const std::vector<ProcessMetrics>& procMetrics,
    const std::vector<GanttSlice>& gantt) {
    AggregateMetrics agg;
    if (procMetrics.empty()) {
        return agg;
    }

    double sumWait = 0.0;
    double sumTurnaround = 0.0;
    double sumResponse = 0.0;

    for (const auto& pm : procMetrics) {
        sumWait += static_cast<double>(pm.waitingTime);
        sumTurnaround += static_cast<double>(pm.turnaroundTime);
        sumResponse += static_cast<double>(pm.responseTime);
        agg.totalBurstTime += pm.burstTime;
    }

    const double count = static_cast<double>(procMetrics.size());
    agg.averageWaitingTime = sumWait / count;
    agg.averageTurnaroundTime = sumTurnaround / count;
    agg.averageResponseTime = sumResponse / count;

    if (!gantt.empty()) {
        agg.startTime = gantt.front().startTime;
        agg.endTime = gantt.back().endTime;
        agg.totalTime = agg.endTime - agg.startTime;
        for (const auto& slice : gantt) {
            if (slice.isIdle) {
                agg.totalIdleTime += (slice.endTime - slice.startTime);
            }
        }
    }

    if (agg.totalTime > 0) {
        agg.cpuUtilization =
            (static_cast<double>(agg.totalBurstTime) / static_cast<double>(agg.totalTime)) *
            100.0;
        agg.throughput = count / static_cast<double>(agg.totalTime);
    }

    return agg;
}

}  // namespace processpilot
