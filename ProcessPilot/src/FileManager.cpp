#include "FileManager.hpp"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

namespace processpilot {

namespace {

std::string trimCopy(const std::string& s) {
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

bool parseStrictInt(const std::string& token, int& outVal) {
    std::string trimmed = trimCopy(token);
    if (trimmed.empty()) {
        return false;
    }
    try {
        std::size_t idx = 0;
        int val = std::stoi(trimmed, &idx);
        if (idx != trimmed.size()) {
            return false;
        }
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ',')) {
        fields.push_back(trimCopy(item));
    }
    if (!line.empty() && line.back() == ',') {
        fields.emplace_back("");
    }
    return fields;
}

}  // namespace

std::vector<Process> FileManager::loadProcessesFromCsv(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        throw std::runtime_error("Unable to open CSV dataset: " + path);
    }

    std::vector<Process> loaded;
    std::unordered_set<int> seenIds;
    std::string line;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        std::string trimmed = trimCopy(line);
        if (trimmed.empty() || trimmed[0] == '#') {
            continue;
        }

        std::vector<std::string> cols = splitCsvLine(trimmed);
        if (cols.size() != 5) {
            throw std::runtime_error("Malformed CSV row at line " + std::to_string(lineNo) +
                                     ": expected 5 columns (id,name,arrival,burst,priority).");
        }

        int pid = 0;
        int arrival = 0;
        int burst = 0;
        int prio = 0;

        if (!parseStrictInt(cols[0], pid)) {
            if (loaded.empty() && seenIds.empty()) {
                // Header row such as id,name,arrival_time,burst_time,priority
                continue;
            }
            throw std::runtime_error("Invalid process ID at CSV line " + std::to_string(lineNo));
        }
        if (cols[1].empty()) {
            throw std::runtime_error("Empty process name at CSV line " + std::to_string(lineNo));
        }
        if (!parseStrictInt(cols[2], arrival) ||
            !parseStrictInt(cols[3], burst) ||
            !parseStrictInt(cols[4], prio)) {
            throw std::runtime_error("Invalid numeric field at CSV line " + std::to_string(lineNo));
        }
        if (seenIds.count(pid) > 0) {
            throw std::runtime_error("Duplicate process ID " + std::to_string(pid) +
                                     " at CSV line " + std::to_string(lineNo));
        }

        Process proc(pid, cols[1], arrival, burst, prio);
        seenIds.insert(pid);
        loaded.push_back(std::move(proc));
    }

    if (loaded.empty()) {
        throw std::runtime_error("CSV dataset contains no valid process records: " + path);
    }

    return loaded;
}

void FileManager::exportScheduleResultCsv(const std::string& path,
                                          const ScheduleResult& result) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open output CSV file: " + path);
    }

    out << "# Algorithm," << result.algorithmName << "\n";
    out << "process_id,name,arrival_time,burst_time,priority,first_exec,completion_time,turnaround_time,waiting_time,response_time\n";
    for (const auto& pm : result.processMetrics) {
        out << pm.id << ","
            << pm.name << ","
            << pm.arrivalTime << ","
            << pm.burstTime << ","
            << pm.priority << ","
            << pm.firstExecutionTime << ","
            << pm.completionTime << ","
            << pm.turnaroundTime << ","
            << pm.waitingTime << ","
            << pm.responseTime << "\n";
    }

    out << "\n# Summary Metrics\n";
    out << "avg_waiting_time,avg_turnaround_time,avg_response_time,cpu_utilization_pct,throughput,total_time,idle_time\n";
    out << std::fixed << std::setprecision(4)
        << result.summary.averageWaitingTime << ","
        << result.summary.averageTurnaroundTime << ","
        << result.summary.averageResponseTime << ","
        << result.summary.cpuUtilization << ","
        << result.summary.throughput << ","
        << result.summary.totalTime << ","
        << result.summary.totalIdleTime << "\n";

    if (!out) {
        throw std::runtime_error("Failed writing schedule CSV report to: " + path);
    }
}

void FileManager::exportComparisonCsv(const std::string& path,
                                      const std::vector<ScheduleResult>& results) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open comparison CSV file: " + path);
    }

    out << "algorithm,avg_waiting_time,avg_turnaround_time,avg_response_time,cpu_utilization_pct,throughput,total_time,idle_time\n";
    for (const auto& res : results) {
        out << res.algorithmName << ","
            << std::fixed << std::setprecision(4)
            << res.summary.averageWaitingTime << ","
            << res.summary.averageTurnaroundTime << ","
            << res.summary.averageResponseTime << ","
            << res.summary.cpuUtilization << ","
            << res.summary.throughput << ","
            << res.summary.totalTime << ","
            << res.summary.totalIdleTime << "\n";
    }

    if (!out) {
        throw std::runtime_error("Failed writing comparison CSV report to: " + path);
    }
}

}  // namespace processpilot
