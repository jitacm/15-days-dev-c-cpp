#include "FileManager.hpp"
#include "GanttChart.hpp"
#include "Metrics.hpp"
#include "Process.hpp"
#include "Scheduler.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace processpilot;

namespace {

int gTestsRun = 0;
int gTestsPassed = 0;

#define ASSERT_TRUE(cond, msg)                                                 \
    do {                                                                       \
        if (!(cond)) {                                                         \
            std::cerr << "  [FAIL] " << (msg) << " (line " << __LINE__ << ")\n"; \
            return false;                                                      \
        }                                                                      \
    } while (0)

#define RUN_TEST(fn)                                                           \
    do {                                                                       \
        ++gTestsRun;                                                           \
        std::cout << "Running " << #fn << " ... ";                             \
        if (fn()) {                                                            \
            ++gTestsPassed;                                                    \
            std::cout << "PASS\n";                                             \
        } else {                                                               \
            std::cout << "FAIL\n";                                             \
        }                                                                      \
    } while (0)

const ProcessMetrics& findMetric(const ScheduleResult& res, int pid) {
    for (const auto& pm : res.processMetrics) {
        if (pm.id == pid) {
            return pm;
        }
    }
    throw std::runtime_error("Missing process metric");
}

bool test_fcfs_scheduling() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 5, 2),
        Process(2, "P2", 1, 3, 1),
        Process(3, "P3", 2, 8, 4),
        Process(4, "P4", 3, 6, 3)
    };
    const std::vector<Process> snapshot = procs;

    ScheduleResult res = FCFSScheduler().schedule(procs);
    ASSERT_TRUE(procs.size() == snapshot.size(), "input vector preserved");
    ASSERT_TRUE(findMetric(res, 1).completionTime == 5, "P1 comp 5");
    ASSERT_TRUE(findMetric(res, 2).completionTime == 8, "P2 comp 8");
    ASSERT_TRUE(findMetric(res, 3).completionTime == 16, "P3 comp 16");
    ASSERT_TRUE(findMetric(res, 4).completionTime == 22, "P4 comp 22");
    ASSERT_TRUE(std::fabs(res.summary.averageWaitingTime - 5.75) < 1e-6, "avg wait 5.75");
    ASSERT_TRUE(std::fabs(res.summary.averageTurnaroundTime - 11.25) < 1e-6, "avg turn 11.25");
    return true;
}

bool test_sjf_scheduling() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 5, 2),
        Process(2, "P2", 1, 3, 1),
        Process(3, "P3", 2, 8, 4),
        Process(4, "P4", 3, 6, 3)
    };

    ScheduleResult res = SJFScheduler().schedule(procs);
    ASSERT_TRUE(findMetric(res, 1).completionTime == 5, "P1 comp 5");
    ASSERT_TRUE(findMetric(res, 2).completionTime == 8, "P2 comp 8");
    ASSERT_TRUE(findMetric(res, 4).completionTime == 14, "P4 comp 14");
    ASSERT_TRUE(findMetric(res, 3).completionTime == 22, "P3 comp 22");
    ASSERT_TRUE(std::fabs(res.summary.averageWaitingTime - 5.25) < 1e-6, "avg wait 5.25");
    ASSERT_TRUE(std::fabs(res.summary.averageTurnaroundTime - 10.75) < 1e-6, "avg turn 10.75");
    return true;
}

bool test_priority_scheduling() {
    std::vector<Process> procs = {
        Process(1, "Background", 0, 7, 4),
        Process(2, "Realtime", 0, 4, 1),
        Process(3, "Telemetry", 2, 5, 2),
        Process(4, "Watchdog", 2, 3, 2)
    };

    ScheduleResult res = PriorityScheduler().schedule(procs);
    ASSERT_TRUE(findMetric(res, 2).completionTime == 4, "P2 highest priority runs first");
    ASSERT_TRUE(findMetric(res, 3).completionTime == 9, "P3 wins priority/arrival tie over P4");
    ASSERT_TRUE(findMetric(res, 4).completionTime == 12, "P4 runs third");
    ASSERT_TRUE(findMetric(res, 1).completionTime == 19, "P1 lowest priority runs last");
    return true;
}

bool test_round_robin_scheduling() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 5, 1),
        Process(2, "P2", 1, 4, 1),
        Process(3, "P3", 2, 2, 1)
    };

    ScheduleResult res = RoundRobinScheduler(3).schedule(procs);
    ASSERT_TRUE(res.gantt.size() == 5, "5 RR slices");
    ASSERT_TRUE(findMetric(res, 3).completionTime == 8, "P3 comp 8");
    ASSERT_TRUE(findMetric(res, 1).completionTime == 10, "P1 comp 10");
    ASSERT_TRUE(findMetric(res, 2).completionTime == 11, "P2 comp 11");
    ASSERT_TRUE(findMetric(res, 2).responseTime == 2, "P2 response 2");
    ASSERT_TRUE(findMetric(res, 3).responseTime == 4, "P3 response 4");
    return true;
}

bool test_simultaneous_arrivals() {
    std::vector<Process> procs = {
        Process(3, "P3", 0, 4, 2),
        Process(1, "P1", 0, 4, 2),
        Process(2, "P2", 0, 4, 2)
    };

    ScheduleResult res = FCFSScheduler().schedule(procs);
    ASSERT_TRUE(res.gantt[0].processId == 1, "lowest PID 1 runs first");
    ASSERT_TRUE(res.gantt[1].processId == 2, "PID 2 runs second");
    ASSERT_TRUE(res.gantt[2].processId == 3, "PID 3 runs third");
    return true;
}

bool test_cpu_idle_periods() {
    std::vector<Process> procs = {
        Process(1, "First", 2, 3, 1),
        Process(2, "Second", 10, 4, 1)
    };

    ScheduleResult res = SJFScheduler().schedule(procs);
    ASSERT_TRUE(res.summary.totalIdleTime == 7, "idle 0..2 (2) + 5..10 (5) = 7");
    ASSERT_TRUE(res.summary.totalTime == 14, "ends at 14");
    ASSERT_TRUE(std::fabs(res.summary.cpuUtilization - 50.0) < 1e-6, "7/14 = 50% CPU util");
    ASSERT_TRUE(res.gantt.front().isIdle && res.gantt.front().endTime == 2, "leading idle slice");
    return true;
}

bool test_invalid_burst_time() {
    bool zeroThrew = false;
    bool negThrew = false;
    try {
        Process p(1, "Zero", 0, 0, 1);
    } catch (const std::invalid_argument&) {
        zeroThrew = true;
    }
    try {
        Process p(2, "Neg", 0, -4, 1);
    } catch (const std::invalid_argument&) {
        negThrew = true;
    }
    ASSERT_TRUE(zeroThrew && negThrew, "zero and negative burst times rejected");
    return true;
}

bool test_invalid_quantum() {
    bool zeroThrew = false;
    bool negThrew = false;
    try {
        RoundRobinScheduler rr(0);
    } catch (const std::invalid_argument&) {
        zeroThrew = true;
    }
    try {
        RoundRobinScheduler rr(-2);
    } catch (const std::invalid_argument&) {
        negThrew = true;
    }
    ASSERT_TRUE(zeroThrew && negThrew, "zero and negative time quantum rejected");
    return true;
}

bool test_waiting_time_calculation() {
    std::vector<Process> procs = FileManager::loadProcessesFromCsv("data/mixed_arrivals.csv");
    ScheduleResult res = FCFSScheduler().schedule(procs);
    for (const auto& pm : res.processMetrics) {
        ASSERT_TRUE(pm.waitingTime == pm.turnaroundTime - pm.burstTime,
                    "waiting == turnaround - burst");
        ASSERT_TRUE(pm.waitingTime >= 0, "waiting time non-negative");
    }
    return true;
}

bool test_turnaround_and_response_time_calculation() {
    std::vector<Process> procs = FileManager::loadProcessesFromCsv("data/round_robin.csv");
    ScheduleResult res = RoundRobinScheduler(2).schedule(procs);
    for (const auto& pm : res.processMetrics) {
        ASSERT_TRUE(pm.turnaroundTime == pm.completionTime - pm.arrivalTime,
                    "turnaround == completion - arrival");
        ASSERT_TRUE(pm.responseTime == pm.firstExecutionTime - pm.arrivalTime,
                    "response == firstExec - arrival");
        ASSERT_TRUE(pm.responseTime >= 0 && pm.turnaroundTime >= pm.burstTime,
                    "metrics obey scheduling bounds");
    }
    return true;
}

// SRTF-specific tests

bool test_srtf_preemption() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 9, 1),
        Process(2, "P2", 2, 4, 1),
        Process(3, "P3", 4, 1, 1)
    };

    ScheduleResult res = SRTFScheduler().schedule(procs);

    ASSERT_TRUE(res.gantt.size() == 5, "SRTF produces five execution slices");

    ASSERT_TRUE(res.gantt[0].processId == 1 &&
                res.gantt[0].startTime == 0 &&
                res.gantt[0].endTime == 2, "P1 runs from 0 to 2");

    ASSERT_TRUE(res.gantt[1].processId == 2 &&
                res.gantt[1].startTime == 2 &&
                res.gantt[1].endTime == 4, "P2 preempts P1 from 2 to 4");

    ASSERT_TRUE(res.gantt[2].processId == 3 &&
                res.gantt[2].startTime == 4 &&
                res.gantt[2].endTime == 5, "P3 preempts P2 from 4 to 5");

    ASSERT_TRUE(res.gantt[3].processId == 2 &&
                res.gantt[3].startTime == 5 &&
                res.gantt[3].endTime == 7, "P2 resumes from 5 to 7");

    ASSERT_TRUE(res.gantt[4].processId == 1 &&
                res.gantt[4].startTime == 7 &&
                res.gantt[4].endTime == 14, "P1 resumes and finishes at 14");

    ASSERT_TRUE(findMetric(res, 1).completionTime == 14, "P1 completion 14");
    ASSERT_TRUE(findMetric(res, 2).completionTime == 7, "P2 completion 7");
    ASSERT_TRUE(findMetric(res, 3).completionTime == 5, "P3 completion 5");

    ASSERT_TRUE(findMetric(res, 1).waitingTime == 5, "P1 waiting time 5");
    ASSERT_TRUE(findMetric(res, 2).waitingTime == 1, "P2 waiting time 1");
    ASSERT_TRUE(findMetric(res, 3).waitingTime == 0, "P3 waiting time 0");

    return true;
}

bool test_srtf_equal_remaining_time_keeps_current() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 4, 1),
        Process(2, "P2", 2, 2, 1)
    };

    ScheduleResult res = SRTFScheduler().schedule(procs);

    ASSERT_TRUE(res.gantt.size() == 2, "equal remaining time does not cause preemption");
    ASSERT_TRUE(res.gantt[0].processId == 1, "currently running P1 retains CPU");
    ASSERT_TRUE(res.gantt[0].startTime == 0 && res.gantt[0].endTime == 4,
                "P1 completes from 0 to 4");
    ASSERT_TRUE(res.gantt[1].processId == 2, "P2 runs after P1");
    ASSERT_TRUE(res.gantt[1].startTime == 4 && res.gantt[1].endTime == 6,
                "P2 runs from 4 to 6");

    return true;
}

bool test_srtf_idle_periods() {
    std::vector<Process> procs = {
        Process(1, "First", 3, 2, 1),
        Process(2, "Second", 10, 1, 1)
    };

    ScheduleResult res = SRTFScheduler().schedule(procs);

    ASSERT_TRUE(res.gantt.size() == 4, "four slices including two idle periods");
    ASSERT_TRUE(res.gantt[0].isIdle &&
                res.gantt[0].startTime == 0 &&
                res.gantt[0].endTime == 3, "initial idle period");

    ASSERT_TRUE(res.gantt[1].processId == 1 &&
                res.gantt[1].startTime == 3 &&
                res.gantt[1].endTime == 5, "first process runs from 3 to 5");

    ASSERT_TRUE(res.gantt[2].isIdle &&
                res.gantt[2].startTime == 5 &&
                res.gantt[2].endTime == 10, "second idle period");

    ASSERT_TRUE(res.gantt[3].processId == 2 &&
                res.gantt[3].startTime == 10 &&
                res.gantt[3].endTime == 11, "second process runs from 10 to 11");

    ASSERT_TRUE(res.summary.totalIdleTime == 8, "total idle time is 8");

    return true;
}

bool test_srtf_preserves_input_processes() {
    std::vector<Process> procs = {
        Process(1, "P1", 0, 8, 2),
        Process(2, "P2", 2, 3, 1),
        Process(3, "P3", 4, 1, 3)
    };

    const std::vector<Process> snapshot = procs;

    SRTFScheduler().schedule(procs);

    ASSERT_TRUE(procs.size() == snapshot.size(), "input process count unchanged");

    for (std::size_t i = 0; i < procs.size(); ++i) {
        ASSERT_TRUE(procs[i].id == snapshot[i].id, "process ID unchanged");
        ASSERT_TRUE(procs[i].name == snapshot[i].name, "process name unchanged");
        ASSERT_TRUE(procs[i].arrivalTime == snapshot[i].arrivalTime,
                    "arrival time unchanged");
        ASSERT_TRUE(procs[i].burstTime == snapshot[i].burstTime,
                    "burst time unchanged");
        ASSERT_TRUE(procs[i].priority == snapshot[i].priority,
                    "priority unchanged");
        ASSERT_TRUE(procs[i].remainingTime == snapshot[i].remainingTime,
                    "remaining time unchanged");
    }

    return true;
}

bool test_srtf_empty_input_rejected() {
    const std::vector<Process> procs;
    bool threw = false;

    try {
        SRTFScheduler().schedule(procs);
    } catch (const std::invalid_argument&) {
        threw = true;
    }

    ASSERT_TRUE(threw, "empty process list must throw invalid_argument");

    return true;
}

}  // namespace

int main() {
    std::cout << "==================================================\n";
    std::cout << "     ProcessPilot Automated Verification Suite    \n";
    std::cout << "==================================================\n";

    RUN_TEST(test_fcfs_scheduling);
    RUN_TEST(test_sjf_scheduling);
    RUN_TEST(test_priority_scheduling);
    RUN_TEST(test_round_robin_scheduling);
    RUN_TEST(test_simultaneous_arrivals);
    RUN_TEST(test_cpu_idle_periods);
    RUN_TEST(test_invalid_burst_time);
    RUN_TEST(test_invalid_quantum);
    RUN_TEST(test_waiting_time_calculation);
    RUN_TEST(test_turnaround_and_response_time_calculation);

    RUN_TEST(test_srtf_preemption);
    RUN_TEST(test_srtf_equal_remaining_time_keeps_current);
    RUN_TEST(test_srtf_idle_periods);
    RUN_TEST(test_srtf_preserves_input_processes);
    RUN_TEST(test_srtf_empty_input_rejected);

    std::cout << "==================================================\n";
    std::cout << "Results: " << gTestsPassed << " / " << gTestsRun << " tests passed.\n";
    std::cout << "==================================================\n";

    return (gTestsPassed == gTestsRun) ? EXIT_SUCCESS : EXIT_FAILURE;
}
