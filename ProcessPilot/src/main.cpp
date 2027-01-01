#include "FileManager.hpp"
#include "GanttChart.hpp"
#include "Metrics.hpp"
#include "Process.hpp"
#include "Scheduler.hpp"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace processpilot;

namespace {

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool readLineTrimmed(std::string& out) {
    if (!std::getline(std::cin, out)) {
        return false;
    }
    out = trim(out);
    return true;
}

bool promptInt(const std::string& prompt, int& outVal) {
    std::cout << prompt;
    std::string line;
    if (!readLineTrimmed(line) || line.empty()) {
        return false;
    }
    try {
        std::size_t idx = 0;
        int val = std::stoi(line, &idx);
        if (idx != line.size()) {
            return false;
        }
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool promptString(const std::string& prompt, std::string& outStr) {
    std::cout << prompt;
    if (!readLineTrimmed(outStr)) {
        return false;
    }
    return !outStr.empty();
}

bool promptConfirm(const std::string& prompt) {
    std::cout << prompt << " (y/n): ";
    std::string line;
    if (!readLineTrimmed(line)) {
        return false;
    }
    return line == "y" || line == "Y";
}

void waitEnter() {
    std::cout << "\nPress Enter to return to the main menu...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

bool processIdExists(const std::vector<Process>& procs, int pid) {
    for (const auto& p : procs) {
        if (p.id == pid) {
            return true;
        }
    }
    return false;
}

void printBanner() {
    std::cout << "\n";
    std::cout << "+======================================================================+\n";
    std::cout << "|             PROCESSPILOT - CPU SCHEDULING SIMULATOR                  |\n";
    std::cout << "| FCFS, SJF, SRTF, Priority & Round Robin Scheduling Analyzer          |\n";
    std::cout << "+======================================================================+\n";
}

void printMenu(std::size_t processCount) {
    std::cout << "\n  [Loaded Processes: " << processCount << "]\n";
    std::cout << "+----------------------------------------------------------------------+\n";
    std::cout << "|  1. Add Process                                                      |\n";
    std::cout << "|  2. View Processes                                                   |\n";
    std::cout << "|  3. Load Sample Dataset                                              |\n";
    std::cout << "|  4. Run FCFS                                                         |\n";
    std::cout << "|  5. Run SJF                                                          |\n";
    std::cout << "|  6. Run Priority Scheduling                                          |\n";
    std::cout << "|  7. Run Round Robin                                                  |\n";
    std::cout << "|  8. Run SRTF (Preemptive)                                            |\n";
    std::cout << "|  9. Compare All Algorithms                                           |\n";
    std::cout << "| 10. Export Results                                                   |\n";
    std::cout << "| 11. Clear Processes                                                  |\n";
    std::cout << "| 12. Exit                                                             |\n";
    std::cout << "+----------------------------------------------------------------------+\n";
}

void printProcessTable(const std::vector<Process>& procs) {
    if (procs.empty()) {
        std::cout << "\n  [Info] No processes registered. Add processes or load a sample dataset.\n";
        return;
    }

    std::cout << "\n+------+------------------+---------+-------+----------+\n";
    std::cout << "| PID  | Name             | Arrival | Burst | Priority |\n";
    std::cout << "+------+------------------+---------+-------+----------+\n";
    for (const auto& p : procs) {
        std::cout << "| " << std::right << std::setw(4) << p.id
                  << " | " << std::left << std::setw(16) << p.name.substr(0, 16)
                  << " | " << std::right << std::setw(7) << p.arrivalTime
                  << " | " << std::right << std::setw(5) << p.burstTime
                  << " | " << std::right << std::setw(8) << p.priority << " |\n";
    }
    std::cout << "+------+------------------+---------+-------+----------+\n";
}

void displayScheduleResult(const ScheduleResult& res) {
    std::cout << "\n========================================================================\n";
    std::cout << "  Algorithm: " << res.algorithmName << "\n";
    std::cout << "========================================================================\n";

    GanttChart::render(res.gantt, std::cout);

    std::cout << "\n+------+--------------+-----+-------+------+------+------+------+------+\n";
    std::cout << "| PID  | Name         | Arr | Burst | Prio | Resp | Wait | Turn | Comp |\n";
    std::cout << "+------+--------------+-----+-------+------+------+------+------+------+\n";
    for (const auto& pm : res.processMetrics) {
        std::cout << "| " << std::right << std::setw(4) << pm.id
                  << " | " << std::left << std::setw(12) << pm.name.substr(0, 12)
                  << " | " << std::right << std::setw(3) << pm.arrivalTime
                  << " | " << std::right << std::setw(5) << pm.burstTime
                  << " | " << std::right << std::setw(4) << pm.priority
                  << " | " << std::right << std::setw(4) << pm.responseTime
                  << " | " << std::right << std::setw(4) << pm.waitingTime
                  << " | " << std::right << std::setw(4) << pm.turnaroundTime
                  << " | " << std::right << std::setw(4) << pm.completionTime << " |\n";
    }
    std::cout << "+------+--------------+-----+-------+------+------+------+------+------+\n";

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n  Summary Metrics:\n";
    std::cout << "   - Average Waiting Time    : " << res.summary.averageWaitingTime << " units\n";
    std::cout << "   - Average Turnaround Time : " << res.summary.averageTurnaroundTime << " units\n";
    std::cout << "   - Average Response Time   : " << res.summary.averageResponseTime << " units\n";
    std::cout << "   - CPU Utilization         : " << res.summary.cpuUtilization << "% "
              << "(Idle: " << res.summary.totalIdleTime << " / Total: " << res.summary.totalTime << ")\n";
    std::cout << "   - Throughput              : " << std::setprecision(4)
              << res.summary.throughput << " processes/unit\n";
}

void displayComparisonTable(const std::vector<ScheduleResult>& results) {
    std::cout << "\n+---------------------------+----------+----------+----------+----------+------------+\n";
    std::cout << "| Algorithm                 | Avg Wait | Avg Turn | Avg Resp | CPU Util | Throughput |\n";
    std::cout << "+---------------------------+----------+----------+----------+----------+------------+\n";
    for (const auto& r : results) {
        std::cout << "| " << std::left << std::setw(25) << r.algorithmName.substr(0, 25)
                  << " | " << std::right << std::setw(8) << std::fixed << std::setprecision(2)
                  << r.summary.averageWaitingTime
                  << " | " << std::right << std::setw(8) << r.summary.averageTurnaroundTime
                  << " | " << std::right << std::setw(8) << r.summary.averageResponseTime
                  << " | " << std::right << std::setw(7) << r.summary.cpuUtilization << "%"
                  << " | " << std::right << std::setw(10) << std::setprecision(4)
                  << r.summary.throughput << " |\n";
    }
    std::cout << "+---------------------------+----------+----------+----------+----------+------------+\n";
}

void handleAddProcess(std::vector<Process>& procs) {
    int pid = 0;
    std::string name;
    int arrival = 0;
    int burst = 0;
    int prio = 0;

    if (!promptInt("  Enter Process ID (positive integer): ", pid) || pid <= 0) {
        std::cout << "  [Error] Process ID must be a positive integer.\n";
        return;
    }
    if (processIdExists(procs, pid)) {
        std::cout << "  [Error] Process ID " << pid << " already exists.\n";
        return;
    }
    if (!promptString("  Enter Process Name: ", name)) {
        std::cout << "  [Error] Process name cannot be empty.\n";
        return;
    }
    if (!promptInt("  Enter Arrival Time (>= 0): ", arrival) || arrival < 0) {
        std::cout << "  [Error] Arrival time must be non-negative.\n";
        return;
    }
    if (!promptInt("  Enter Burst Time (> 0): ", burst) || burst <= 0) {
        std::cout << "  [Error] Burst time must be a positive integer.\n";
        return;
    }
    if (!promptInt("  Enter Priority (lower number = higher priority): ", prio)) {
        std::cout << "  [Error] Invalid integer priority.\n";
        return;
    }

    try {
        procs.emplace_back(pid, name, arrival, burst, prio);
        std::cout << "  [OK] Added process P" << pid << " (" << name << ").\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleLoadDataset(std::vector<Process>& procs) {
    std::cout << "\n  Available Sample Datasets:\n";
    std::cout << "    1. data/basic.csv\n";
    std::cout << "    2. data/priority.csv\n";
    std::cout << "    3. data/round_robin.csv\n";
    std::cout << "    4. data/mixed_arrivals.csv\n";
    std::cout << "    5. Custom CSV file path\n";

    int choice = 0;
    if (!promptInt("  Select dataset (1-5): ", choice) || choice < 1 || choice > 5) {
        std::cout << "  [Error] Invalid selection.\n";
        return;
    }

    std::string path;
    switch (choice) {
        case 1: path = "data/basic.csv"; break;
        case 2: path = "data/priority.csv"; break;
        case 3: path = "data/round_robin.csv"; break;
        case 4: path = "data/mixed_arrivals.csv"; break;
        case 5:
            if (!promptString("  Enter CSV file path: ", path)) {
                std::cout << "  [Error] File path cannot be empty.\n";
                return;
            }
            break;
        default: return;
    }

    try {
        std::vector<Process> loaded = FileManager::loadProcessesFromCsv(path);
        procs = std::move(loaded);
        std::cout << "  [OK] Loaded " << procs.size() << " processes from '" << path << "'.\n";
        printProcessTable(procs);
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

}  // namespace

int main() {
    std::vector<Process> processes;
    bool hasLastSingle = false;
    ScheduleResult lastSingleResult;
    std::vector<ScheduleResult> lastComparison;

    printBanner();

    bool running = true;
    while (running) {
        printMenu(processes.size());
        int choice = 0;
        if (!promptInt("Select an option (1-12): ", choice)) {
            if (std::cin.eof()) {
                std::cout << "\nEnd of input detected. Exiting ProcessPilot.\n";
                break;
            }
            std::cout << "\n  [Error] Please enter a valid integer option (1-12).\n";
            continue;
        }

        switch (choice) {
            case 1:
                handleAddProcess(processes);
                break;
            case 2:
                printProcessTable(processes);
                break;
            case 3:
                handleLoadDataset(processes);
                break;
            case 4:
            case 5:
            case 6: {
                if (processes.empty()) {
                    std::cout << "\n  [Error] No processes loaded. Add processes or load a CSV dataset first.\n";
                    break;
                }
                std::unique_ptr<Scheduler> scheduler;
                if (choice == 4) {
                    scheduler = std::make_unique<FCFSScheduler>();
                } else if (choice == 5) {
                    scheduler = std::make_unique<SJFScheduler>();
                } else {
                    scheduler = std::make_unique<PriorityScheduler>();
                }
                lastSingleResult = scheduler->schedule(processes);
                hasLastSingle = true;
                displayScheduleResult(lastSingleResult);
                break;
            }
            case 7: {
                if (processes.empty()) {
                    std::cout << "\n  [Error] No processes loaded. Add processes or load a CSV dataset first.\n";
                    break;
                }
                int quantum = 0;
                if (!promptInt("  Enter Time Quantum (positive integer): ", quantum) || quantum <= 0) {
                    std::cout << "  [Error] Time quantum must be a positive integer.\n";
                    break;
                }
                RoundRobinScheduler rr(quantum);
                lastSingleResult = rr.schedule(processes);
                hasLastSingle = true;
                displayScheduleResult(lastSingleResult);
                break;
            }
            case 8: {
                if (processes.empty()) {
                    std::cout << "\n  [Error] No processes loaded. Add processes or load a sample dataset first.\n";
                    break;
                }
                lastSingleResult = SRTFScheduler().schedule(processes);
                hasLastSingle = true;
                displayScheduleResult(lastSingleResult);
                break;
            }
            case 9: {
                if (processes.empty()) {
                    std::cout << "\n  [Error] No processes loaded. Add processes or load a sample dataset first.\n";
                    break;
                }
                int quantum = 0;
                if (!promptInt("  Enter Round Robin Time Quantum for comparison (> 0): ", quantum) ||
                    quantum <= 0) {
                    std::cout << "  [Error] Time quantum must be a positive integer.\n";
                    break;
                }
                lastComparison.clear();
                lastComparison.push_back(FCFSScheduler().schedule(processes));
                lastComparison.push_back(SJFScheduler().schedule(processes));
                lastComparison.push_back(SRTFScheduler().schedule(processes));
                lastComparison.push_back(PriorityScheduler().schedule(processes));
                lastComparison.push_back(RoundRobinScheduler(quantum).schedule(processes));
                displayComparisonTable(lastComparison);
                break;
            }
            case 10: {
                if (!hasLastSingle && lastComparison.empty()) {
                    std::cout << "\n  [Info] Run a scheduler or comparison before exporting results.\n";
                    break;
                }
                std::cout << "\n  Export Options:\n";
                if (hasLastSingle) {
                    std::cout << "    1. Export last single-algorithm result (" << lastSingleResult.algorithmName << ")\n";
                }
                if (!lastComparison.empty()) {
                    std::cout << "    2. Export last comparison summary\n";
                }
                int exportMode = 0;
                if (!promptInt("  Select export option: ", exportMode)) {
                    std::cout << "  [Error] Invalid selection.\n";
                    break;
                }
                std::string outPath;
                if (!promptString("  Enter destination CSV path (e.g. output/report.csv): ", outPath)) {
                    std::cout << "  [Error] Destination path cannot be empty.\n";
                    break;
                }
                try {
                    if (exportMode == 1 && hasLastSingle) {
                        FileManager::exportScheduleResultCsv(outPath, lastSingleResult);
                        std::cout << "  [OK] Exported schedule summary to '" << outPath << "'.\n";
                    } else if (exportMode == 2 && !lastComparison.empty()) {
                        FileManager::exportComparisonCsv(outPath, lastComparison);
                        std::cout << "  [OK] Exported comparison summary to '" << outPath << "'.\n";
                    } else {
                        std::cout << "  [Error] Selected export data is not available.\n";
                    }
                } catch (const std::exception& ex) {
                    std::cout << "  [Error] " << ex.what() << "\n";
                }
                break;
            }
            case 11:
                if (processes.empty()) {
                    std::cout << "\n  [Info] Process list is already empty.\n";
                } else if (promptConfirm("  Clear all loaded processes?")) {
                    processes.clear();
                    hasLastSingle = false;
                    lastComparison.clear();
                    std::cout << "  [OK] Process list cleared.\n";
                }
                break;
            case 12:
                if (promptConfirm("Are you sure you want to exit ProcessPilot?")) {
                    running = false;
                }
                break;
            default:
                std::cout << "\n  [Error] Option " << choice << " is out of range (1-12).\n";
                break;
        }

        if (running && !std::cin.eof()) {
            waitEnter();
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
