# -----------------------------------------
# OOPD Cellular Network Simulator - Makefile (FINAL)
# Flat directory layout + cleaned syscall.S (no _start)
# -----------------------------------------

CXX = g++
AS = nasm

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Assembler flags (simple, no hacks needed)
ASFLAGS = -f elf64

# C++ source files
CSRCS = main.cpp \
        UserDevice.cpp \
        CellTower.cpp \
        CellularCore.cpp \
        basicIO.cpp

# Assembly source file
ASRCS = syscall.S

# Object files
COBJS = $(CSRCS:.cpp=.o)
AOBJS = syscall.o

OBJS = $(COBJS) $(AOBJS)

# Output executable
TARGET = simulator

# Default build
all: $(TARGET)

# Link the final program
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# Compile C++ files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Assemble syscall.S
syscall.o: syscall.S
	$(AS) $(ASFLAGS) syscall.S -o syscall.o

# Cleanup
clean:
	rm -f $(TARGET) $(OBJS)
