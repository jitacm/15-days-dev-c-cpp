@'
# ProcessPilot Manual & Automated Test Cases

| Test ID | Test Scenario | Input | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| PP-01 | FCFS scheduling | `P1(0,5), P2(1,3), P3(2,8), P4(3,6)` | Avg Wait=`5.75`, Avg Turn=`11.25` | `test_fcfs_scheduling` |
| PP-02 | SJF scheduling | `P1(0,5), P2(1,3), P3(2,8), P4(3,6)` | Avg Wait=`5.25`, Avg Turn=`10.75` | `test_sjf_scheduling` |
| PP-03 | Priority scheduling | `P1(0,7,4), P2(0,4,1), P3(2,5,2), P4(2,3,2)` | Execution order `P2 -> P3 -> P4 -> P1` | `test_priority_scheduling` |
| PP-04 | Round Robin scheduling | `P1(0,5), P2(1,4), P3(2,2)`, `Q=3` | 5 Gantt slices; comp `P3=8, P1=10, P2=11` | `test_round_robin_scheduling` |
| PP-05 | Simultaneous arrivals | `P3, P1, P2` all arriving at `0` | Tie-break orders `P1 -> P2 -> P3` | `test_simultaneous_arrivals` |
| PP-06 | CPU idle periods | `P1(2,3), P2(10,4)` | `totalIdleTime = 7`, `cpuUtilization = 50%` | `test_cpu_idle_periods` |
| PP-07 | Invalid burst time | `burstTime = 0` and `-4` | `std::invalid_argument` thrown | `test_invalid_burst_time` |
| PP-08 | Invalid quantum | `quantum = 0` and `-2` | `std::invalid_argument` thrown | `test_invalid_quantum` |
| PP-09 | Waiting time formula | `data/mixed_arrivals.csv` | `waitingTime == turnaroundTime - burstTime` | `test_waiting_time_calculation` |
| PP-10 | Turnaround & response formulas | `data/round_robin.csv`, `Q=2` | Exact completion/firstExec identities hold | `test_turnaround_and_response_time_calculation` |
| PP-11 | SRTF preemption | `P1(0,9), P2(2,4), P3(4,1)` | Gantt: `P1(0-2) -> P2(2-4) -> P3(4-5) -> P2(5-7) -> P1(7-14)` | `test_srtf_preemption` |
| PP-12 | Equal remaining-time tie | `P1(0,4), P2(2,2)` | P1 continues until `4`; P2 runs from `4-6` | `test_srtf_equal_remaining_time_keeps_current` |
| PP-13 | SRTF idle periods | `P1(3,2), P2(10,1)` | Idle `0-3` and `5-10`; total idle time=`8` | `test_srtf_idle_periods` |
| PP-14 | SRTF input immutability | `P1(0,8), P2(2,3), P3(4,1)` | Original process fields, including `remainingTime`, remain unchanged | `test_srtf_preserves_input_processes` |
| PP-15 | Empty SRTF input | Empty process vector | `std::invalid_argument` thrown | `test_srtf_empty_input_rejected` |
