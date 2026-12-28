CC = gcc
FLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = src/main.c src/election.c src/utils.c
HEADERS = include/election.h include/utils.h
TARGET = votetrack
ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
endif

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(FLAGS) $(SOURCES) -o $@
