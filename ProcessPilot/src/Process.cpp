#include "Process.hpp"

#include <stdexcept>

namespace processpilot {

Process::Process(int pid, const std::string& pname, int arrival, int burst, int prio)
    : id(pid),
      name(pname),
      arrivalTime(arrival),
      burstTime(burst),
      priority(prio),
      remainingTime(burst) {
    validate();
}

void Process::validate() const {
    if (id <= 0) {
        throw std::invalid_argument("Process ID must be a positive integer.");
    }
    if (name.empty()) {
        throw std::invalid_argument("Process name must not be empty.");
    }
    if (arrivalTime < 0) {
        throw std::invalid_argument("Arrival time must be non-negative.");
    }
    if (burstTime <= 0) {
        throw std::invalid_argument("Burst time must be positive.");
    }
}

void Process::resetRemaining() {
    remainingTime = burstTime;
}

}  // namespace processpilot
