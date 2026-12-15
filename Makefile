CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
TARGET   = app.exe
SRC      =  $(wildcard src/*.cpp)

.PHONY: all run test clean rebuild help

all: $(TARGET)

$(TARGET): $(SRC)
    $(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
    .\$(TARGET)

test: $(TARGET)
    @echo --- Running automated tests ---
    .\$(TARGET) 
    .\$(TARGET)
    .\$(TARGET)

clean:
    if exist $(TARGET) del /f /q $(TARGET)

rebuild: clean all

help:
    @echo Available commands:
    @echo   make          - Compile $(SRC) into $(TARGET)
    @echo   make run      - Build (if needed) and run
    @echo   make test     - Run automated tests
    @echo   make clean    - Delete compiled binary
    @echo   make rebuild  - Clean and compile from scratch