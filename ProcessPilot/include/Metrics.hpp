#ifndef PROCESSPILOT_METRICS_HPP
#define PROCESSPILOT_METRICS_HPP

#include "GanttChart.hpp"
#include "Process.hpp"

#include <string>
#include <vector>

namespace processpilot {

struct ProcessMetrics {
    int id = 0;
    std::string name;
    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 0;
    int firstExecutionTime = 0;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
    int responseTime = 0;
};

struct AggregateMetrics {
    double averageWaitingTime = 0.0;
    double averageTurnaroundTime = 0.0;
    double averageResponseTime = 0.0;
    double cpuUtilization = 0.0;
    double throughput = 0.0;
    int totalBurstTime = 0;
    int totalIdleTime = 0;
    int totalTime = 0;
    int startTime = 0;
    int endTime = 0;
};

struct ScheduleResult {
    std::string algorithmName;
    int timeQuantum = 0;
    std::vector<ProcessMetrics> processMetrics;
    std::vector<GanttSlice> gantt;
    AggregateMetrics summary;
};

class MetricsCalculator {
public:
    static AggregateMetrics computeAggregate(const std::vector<ProcessMetrics>& procMetrics,
                                             const std::vector<GanttSlice>& gantt);
};

}  // namespace processpilot

#endif  // PROCESSPILOT_METRICS_HPP
