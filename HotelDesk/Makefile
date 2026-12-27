CC = gcc
FLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = src/main.c src/hotel.c src/utils.c
HEADERS = include/hotel.h include/utils.h
TARGET = hoteldesk
ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
endif

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(FLAGS) $(SOURCES) -o $@
