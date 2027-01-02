CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
TARGET = pixellab
TEST_TARGET = pixellab_tests

CORE_SRCS = src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c
APP_SRCS = src/main.c src/utils.c $(CORE_SRCS)
TEST_SRCS = tests/test_main.c $(CORE_SRCS)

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
