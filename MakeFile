CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude
TARGET = crashTech
SRCS = src/main.c src/year_data.c src/year_stats.c src/year_ui.c src/age_data.c src/age_stats.c src/age_ui.c src/crash_data.c src/crash_stats.c src/crash_ui.c
HDRS = include/year_data.h include/age_data.h include/crash_data.h

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all clean
