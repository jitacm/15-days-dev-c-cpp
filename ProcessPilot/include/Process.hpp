#ifndef PROCESSPILOT_PROCESS_HPP
#define PROCESSPILOT_PROCESS_HPP

#include <string>

namespace processpilot {

struct Process {
    int id = 0;
    std::string name;
    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 0;
    int remainingTime = 0;

    Process() = default;
    Process(int pid, const std::string& pname, int arrival, int burst, int prio);

    void validate() const;
    void resetRemaining();
};

}  // namespace processpilot

#endif  // PROCESSPILOT_PROCESS_HPP
