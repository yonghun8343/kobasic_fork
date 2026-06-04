CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall
TARGET    = kobasic

ifeq ($(OS),Windows_NT)
    BIN := $(TARGET).exe
    RM  := del /Q
else
    BIN := $(TARGET)
    RM  := rm -f
endif

all: $(BIN)

$(BIN): interpreter.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: $(BIN)
	./$(BIN) TestCode/hello.kob

clean:
	$(RM) $(BIN)

.PHONY: all test clean
