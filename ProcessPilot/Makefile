CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
TARGET = processpilot
TEST_TARGET = processpilot_tests

CORE_SRCS = src/Process.cpp src/FCFS.cpp src/SJF.cpp src/STRP.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp
APP_SRCS = src/main.cpp $(CORE_SRCS)
TEST_SRCS = tests/test_main.cpp $(CORE_SRCS)

ifeq ($(OS),Windows_NT)
	EXE = .exe
	RUN_PREFIX =
else
	EXE =
	RUN_PREFIX = ./
endif

.PHONY: all run test clean

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(APP_SRCS)
	$(CXX) $(CXXFLAGS) $(APP_SRCS) -o $(TARGET)$(EXE)

$(TEST_TARGET)$(EXE): $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)$(EXE)

run: $(TARGET)$(EXE)
	$(RUN_PREFIX)$(TARGET)$(EXE)

test: $(TEST_TARGET)$(EXE)
	$(RUN_PREFIX)$(TEST_TARGET)$(EXE)

clean:
ifeq ($(OS),Windows_NT)
	if exist $(TARGET).exe del /Q /F $(TARGET).exe
	if exist $(TEST_TARGET).exe del /Q /F $(TEST_TARGET).exe
else
	rm -f $(TARGET) $(TEST_TARGET) src/*.o tests/*.o
endif
