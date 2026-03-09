# Define the C compiler to use
CC=gcc

#Define any compile-time flags
CFLAGS=-Wall -g

#Define the target executable name
TARGET=Pages

#'all' is the default target
all: $(TARGET)

#the target will e rebuilt when "make" is run
$(TARGET): Pages.c
		$(CC) $(CFLAGS) -o $(TARGET) Pages.c