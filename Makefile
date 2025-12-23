# Makefile for Deliver Eats project
# Author: gaodongqi
# Created: 18/12/2025
# Updated: 21/12/2025

# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g

# Target executable
TARGET = deliver_eats
TEST_TARGET = test_runner

# Source files
SRCS = main.cpp \
       delivery_rider.cpp \
       moped_rider.cpp \
       bicycle_rider.cpp \
       order.cpp \
       order_processor.cpp \
       file_parser.cpp

# Test source files
TEST_SRCS = test_main.cpp \
            test_riders.cpp \
            test_order.cpp \
            delivery_rider.cpp \
            moped_rider.cpp \
            bicycle_rider.cpp \
            order.cpp \
            order_processor.cpp \
            file_parser.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)
TEST_OBJS = $(TEST_SRCS:.cpp=.o)

# Default target - build main program
.PHONY: all
all: $(TARGET)

# Link the main program
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Build and run tests
.PHONY: check
check: $(TEST_TARGET)
	./$(TEST_TARGET)

# Link test program
$(TEST_TARGET): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Clean all compiled files
.PHONY: clean
clean:
	rm -f $(TARGET) $(TEST_TARGET) *.o *.dat

# Generate documentation
.PHONY: docs
docs:
	doxygen Doxyfile
