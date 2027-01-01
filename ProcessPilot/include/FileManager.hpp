#ifndef PROCESSPILOT_FILE_MANAGER_HPP
#define PROCESSPILOT_FILE_MANAGER_HPP

#include "Metrics.hpp"
#include "Process.hpp"

#include <string>
#include <vector>

namespace processpilot {

class FileManager {
public:
    static std::vector<Process> loadProcessesFromCsv(const std::string& path);
    static void exportScheduleResultCsv(const std::string& path,
                                        const ScheduleResult& result);
    static void exportComparisonCsv(const std::string& path,
                                    const std::vector<ScheduleResult>& results);
};

}  // namespace processpilot

#endif  // PROCESSPILOT_FILE_MANAGER_HPP
