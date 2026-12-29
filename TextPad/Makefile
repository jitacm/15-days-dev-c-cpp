CXX = g++
FLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = src/main.cpp src/TextEditor.cpp src/Utils.cpp
HEADERS = include/TextEditor.hpp include/Utils.hpp
TARGET = textpad
ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
endif

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(FLAGS) $(SOURCES) -o $@
