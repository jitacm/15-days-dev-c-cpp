#ifndef PROCESSPILOT_GANTT_CHART_HPP
#define PROCESSPILOT_GANTT_CHART_HPP

#include <ostream>
#include <string>
#include <vector>

namespace processpilot {

struct GanttSlice {
    int processId = 0;  // 0 indicates CPU IDLE
    std::string label;
    int startTime = 0;
    int endTime = 0;
    bool isIdle = false;
};

class GanttChart {
public:
    static void render(const std::vector<GanttSlice>& slices, std::ostream& out);
    static void renderTimelineTable(const std::vector<GanttSlice>& slices, std::ostream& out);
};

}  // namespace processpilot

#endif  // PROCESSPILOT_GANTT_CHART_HPP
