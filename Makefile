# APX Wiping Engine Makefile

# Compiler and flags
CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -std=c99
LDFLAGS =

# Source directories
CORE_SRC_DIR = src/core
METHODS_SRC_DIR = src/methods
VM_SPECIFIC_SRC_DIR = src/vm_specific
HIDDEN_AREAS_SRC_DIR = src/hidden_areas
UTILS_SRC_DIR = src/utils

# Target executable
TARGET = apx_wiper

# Source files
SRCS = src/main.c

# Platform-specific settings
ifeq ($(OS),Windows_NT)
    # Windows settings
    TARGET := $(TARGET).exe
    SRCS += $(VM_SPECIFIC_SRC_DIR)/windows_os.c
    LDFLAGS += -lsetupapi
    CFLAGS += -D_WIN32
	RM = del /Q
	MKDIR_P = mkdir
else
    # Linux/Unix settings
    SRCS += $(VM_SPECIFIC_SRC_DIR)/linux_os.c
    LDFLAGS +=
	RM = rm -f
	MKDIR_P = mkdir -p
endif

# Automatically find all .c files in the source directories
CORE_SRCS = $(wildcard $(CORE_SRC_DIR)/*.c)
METHODS_SRCS = $(wildcard $(METHODS_SRC_DIR)/*.c)
VM_SPECIFIC_SRCS = $(wildcard $(VM_SPECIFIC_SRC_DIR)/*/*.c)
HIDDEN_AREAS_SRCS = $(wildcard $(HIDDEN_AREAS_SRC_DIR)/*.c)
UTILS_SRCS = $(wildcard $(UTILS_SRC_DIR)/*.c)

SRCS += $(CORE_SRCS) $(METHODS_SRCS) $(VM_SPECIFIC_SRCS) $(HIDDEN_AREAS_SRCS) $(UTILS_SRCS)

# Object files
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link the program
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build complete. Executable: $(TARGET)"

# Compile source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean up build artifacts
clean:
	$(RM) $(TARGET) $(OBJS)
	@echo "Cleanup complete."

# Phony targets
.PHONY: all clean