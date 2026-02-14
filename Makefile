CXX = g++
CXXFLAGS = -std=c++17 -pthread -Wall -Wextra -I./include
TARGET = scheduler
SOURCES = src/main.cpp src/Task.cpp src/Scheduler.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean run debug release

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)

release: CXXFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

clean:
	rm -f $(TARGET) $(OBJECTS) logs/*.log

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	@echo "Running scheduler tests..."
	@./$(TARGET)

help:
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make release  - Build optimized version"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make run      - Build and run"
	@echo "  make test     - Run tests"
