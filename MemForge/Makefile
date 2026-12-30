CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
TARGET = memforge
TEST_TARGET = memforge_tests

APP_SRCS = src/main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c src/visualization.c src/utils.c
TEST_SRCS = tests/test_main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c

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
	$(CC) $(CFLAGS) $(APP_SRCS) -o $(TARGET)$(EXE)

$(TEST_TARGET)$(EXE): $(TEST_SRCS)
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)$(EXE)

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
