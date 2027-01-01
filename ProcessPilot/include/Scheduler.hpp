#ifndef PROCESSPILOT_SCHEDULER_HPP
#define PROCESSPILOT_SCHEDULER_HPP

#include "Metrics.hpp"
#include "Process.hpp"

#include <memory>
#include <string>
#include <vector>

namespace processpilot {

class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual std::string name() const = 0;
    virtual ScheduleResult schedule(const std::vector<Process>& processes) const = 0;
};

class FCFSScheduler : public Scheduler {
public:
    std::string name() const override { return "FCFS"; }
    ScheduleResult schedule(const std::vector<Process>& processes) const override;
};

class SJFScheduler : public Scheduler {
public:
    std::string name() const override { return "SJF (Non-Preemptive)"; }
    ScheduleResult schedule(const std::vector<Process>& processes) const override;
};

class SRTFScheduler : public Scheduler {
public:
    std::string name() const override { return "SRTF (Preemptive SJF)"; }
    ScheduleResult schedule(const std::vector<Process>& processes) const override;
};

class PriorityScheduler : public Scheduler {
public:
    std::string name() const override { return "Priority (Non-Preemptive)"; }
    ScheduleResult schedule(const std::vector<Process>& processes) const override;
};

class RoundRobinScheduler : public Scheduler {
public:
    explicit RoundRobinScheduler(int quantum);
    int quantum() const { return quantum_; }
    std::string name() const override { return "Round Robin"; }
    ScheduleResult schedule(const std::vector<Process>& processes) const override;

private:
    int quantum_;
};

}  // namespace processpilot

#endif  // PROCESSPILOT_SCHEDULER_HPP
