CXX = g++
CXXFLAGS = -g -Wall -pedantic -std=c++17

# List all source files
SRCS = main.cpp cache_functions.cpp
# Generate corresponding object files
OBJS = $(SRCS:.cpp=.o)
# Header files
HEADERS = cache_functions.h

# Files to submit to Gradescope
FILES_TO_SUBMIT = $(shell ls *.cpp *.h README.txt 2> /dev/null)

# Default target
all: csim

# Rule for compiling .cpp to .o
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Executable target
csim: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# Target to create a solution.zip file for Gradescope
.PHONY: solution.zip
solution.zip:
	zip -9r $@ $(FILES_TO_SUBMIT)

# Generate header file dependencies
depend:
	$(CXX) $(CXXFLAGS) -MM $(SRCS) > depend.mak

# Include dependencies
-include depend.mak

# Clean up
.PHONY: clean
clean:
	rm -f csim *.o depend.mak

# Phony targets
.PHONY: all clean