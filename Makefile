# Mandy Liu
# mliu6758@sdsu.edu 
# CS 530 Fall 2025
# Assignment #1, Hexadecimal Editor 
# Makefile

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g

# Target executable
TARGET = xed

# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -g

# Target executable
TARGET = xed 

# Source files 
SRCS = xed.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default target 
all: $(TARGET)

# Rule to build the target 
$(TARGET): $(OBJS) 
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Rule to build object files 
%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@ 

# Clean up files 
clean: 
	rm -f $(OBJS) $(TARGET) 

# Phony targets 
.PHONY: all clean
