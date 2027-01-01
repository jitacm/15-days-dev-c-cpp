#include "GanttChart.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace processpilot {

void GanttChart::render(const std::vector<GanttSlice>& slices, std::ostream& out) {
    if (slices.empty()) {
        out << "\n  [Info] No execution slices to display.\n";
        return;
    }

    out << "\n  Gantt Chart:\n";

    constexpr std::size_t kMaxInlineSlices = 14;
    if (slices.size() <= kMaxInlineSlices) {
        std::ostringstream topBar;
        std::ostringstream midBar;
        std::ostringstream botBar;
        std::ostringstream timeRow;

        topBar << "  +";
        midBar << "  |";
        botBar << "  +";

        std::string firstTime = std::to_string(slices.front().startTime);
        timeRow << "  " << firstTime;

        for (const auto& s : slices) {
            std::string endStr = std::to_string(s.endTime);
            std::size_t innerWidth = std::max<std::size_t>(s.label.size() + 2U, endStr.size() + 2U);
            innerWidth = std::max<std::size_t>(innerWidth, 5U);

            topBar << std::string(innerWidth, '-') << "+";
            botBar << std::string(innerWidth, '-') << "+";

            std::size_t leftPad = (innerWidth - s.label.size()) / 2U;
            std::size_t rightPad = innerWidth - s.label.size() - leftPad;
            midBar << std::string(leftPad, ' ') << s.label << std::string(rightPad, ' ') << "|";

            std::size_t cellSpan = innerWidth + 1U;
            if (cellSpan > endStr.size()) {
                timeRow << std::string(cellSpan - endStr.size(), ' ') << endStr;
            } else {
                timeRow << " " << endStr;
            }
        }

        out << topBar.str() << "\n"
            << midBar.str() << "\n"
            << botBar.str() << "\n"
            << timeRow.str() << "\n";
    } else {
        out << "  [Timeline exceeds inline display width (" << slices.size()
            << " slices) — showing structured timeline table]\n";
        renderTimelineTable(slices, out);
    }
}

void GanttChart::renderTimelineTable(const std::vector<GanttSlice>& slices, std::ostream& out) {
    out << "\n+-------+------------+----------+----------+----------+\n";
    out << "| Slice | State      | Start    | End      | Duration |\n";
    out << "+-------+------------+----------+----------+----------+\n";
    for (std::size_t i = 0; i < slices.size(); ++i) {
        const auto& s = slices[i];
        int dur = s.endTime - s.startTime;
        out << "| " << std::right << std::setw(5) << (i + 1)
            << " | " << std::left << std::setw(10) << s.label
            << " | " << std::right << std::setw(8) << s.startTime
            << " | " << std::right << std::setw(8) << s.endTime
            << " | " << std::right << std::setw(8) << dur << " |\n";
    }
    out << "+-------+------------+----------+----------+----------+\n";
}

}  // namespace processpilot
