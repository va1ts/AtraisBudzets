# AtraisBudzets: Windows, MSYS2 UCRT64, Qt 6
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -MMD -MP

# Qt rīki un bibliotēkas
QT_BIN   = C:/msys64/ucrt64/share/qt6/bin
QT_INC   = C:/msys64/ucrt64/include/qt6
QT_FLAGS = -I$(QT_INC) -I$(QT_INC)/QtCore -I$(QT_INC)/QtGui -I$(QT_INC)/QtWidgets
QT_LIBS  = -lQt6Widgets -lQt6Gui -lQt6Core

OUT      = out
TARGET   = $(OUT)/AtraisBudzets.exe
TEST_BIN = $(OUT)/tests.exe

SRC      = $(wildcard src/*.cpp)
OBJ      = $(patsubst src/%.cpp,$(OUT)/%.o,$(SRC))
-include $(OBJ:.o=.d)
# Klases bez Qt, ko izmanto testi
CORE_SRC = src/Transaction.cpp src/Budget.cpp src/FileManager.cpp src/Income.cpp src/Expense.cpp

.PHONY: all run test clean rebuild help

all: $(TARGET)

$(TARGET): $(OBJ) $(OUT)/moc_MainWindow.o
	$(CXX) $^ -o $@ $(QT_LIBS)

# Katrs src/*.cpp tiek kompilēts par .o failu
$(OUT)/%.o: src/%.cpp $(OUT)/ui_MainWindow.h | $(OUT)
	$(CXX) $(CXXFLAGS) -Iinclude -I$(OUT) $(QT_FLAGS) -c $< -o $@

# Qt ģenerētie faili
$(OUT)/ui_MainWindow.h: ui/MainWindow.ui | $(OUT)
	$(QT_BIN)/uic.exe $< -o $@

$(OUT)/moc_MainWindow.cpp: include/MainWindow.h | $(OUT)
	$(QT_BIN)/moc.exe $< -o $@

$(OUT)/moc_MainWindow.o: $(OUT)/moc_MainWindow.cpp
	$(CXX) $(CXXFLAGS) -Iinclude -I$(OUT) $(QT_FLAGS) -c $< -o $@

$(OUT):
	if not exist $(OUT) mkdir $(OUT)

run: $(TARGET)
	$(subst /,\,$(TARGET))

test: $(TEST_BIN)
	$(subst /,\,$(TEST_BIN))

$(TEST_BIN): tests/test_main.cpp $(CORE_SRC) | $(OUT)
	$(CXX) $(CXXFLAGS) -Iinclude tests/test_main.cpp $(CORE_SRC) -o $@

clean:
	if exist $(OUT) rmdir /s /q $(OUT)

rebuild: clean all

help:
	@echo Komandas:
	@echo   make          - nokompile programmu
	@echo   make run      - nokompile un palaid programmu
	@echo   make test     - nokompile un palaid testus
	@echo   make clean    - dzest out mapi
	@echo   make rebuild  - dzest un nokompilet no jauna
	@echo   make help     - so saraksts