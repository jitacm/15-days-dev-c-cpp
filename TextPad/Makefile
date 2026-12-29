CXX = g++
FLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = src/main.cpp src/TextEditor.cpp src/TextSearch.cpp src/Utils.cpp
HEADERS = include/TextEditor.hpp include/TextSearch.hpp include/Utils.hpp
TARGET = textpad
TEST_TARGET = textsearch_test
ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
TEST_TARGET := $(TEST_TARGET).exe
endif

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(FLAGS) $(SOURCES) -o $@

$(TEST_TARGET): tests/test_text_search.cpp src/TextSearch.cpp include/TextSearch.hpp
	$(CXX) $(FLAGS) tests/test_text_search.cpp src/TextSearch.cpp -o $@

.PHONY: test
test: $(TEST_TARGET)
	"$(CURDIR)/$(TEST_TARGET)"
