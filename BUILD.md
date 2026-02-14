# Build Instructions

## Quick Start

```bash
cd scheduler_simulation
g++ -std=c++17 -pthread -o scheduler src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
./scheduler
```

---

## Detailed Build Options

### 1. Development Build (with debug symbols)
```bash
g++ -std=c++17 -g -pthread -Wall -Wextra -o scheduler_debug \
    src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
```

### 2. Release Build (optimized)
```bash
g++ -std=c++17 -O3 -pthread -DNDEBUG -o scheduler \
    src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
```

### 3. Static Analysis Build
```bash
g++ -std=c++17 -pthread -Wall -Wextra -Wpedantic -Werror \
    -o scheduler src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
```

### 4. Using Makefile (create this file)
```makefile
CXX = g++
CXXFLAGS = -std=c++17 -pthread -Wall -Wextra -I./include
TARGET = scheduler
SOURCES = src/main.cpp src/Task.cpp src/Scheduler.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) *.o logs/*.log

run: $(TARGET)
	./$(TARGET)
```

Then build with:
```bash
make
make run
```

---

## Platform-Specific Instructions

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential
g++ -std=c++17 -pthread -o scheduler src/*.cpp -I./include
./scheduler
```

### Windows (MinGW)
```bash
g++ -std=c++17 -pthread -o scheduler.exe src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
scheduler.exe
```

### Windows (WSL)
```bash
wsl
cd /mnt/c/scheduler_simulation
g++ -std=c++17 -pthread -o scheduler src/*.cpp -I./include
./scheduler
```

### macOS
```bash
clang++ -std=c++17 -pthread -o scheduler src/*.cpp -I./include
./scheduler
```

---

## Troubleshooting

### Error: "pthread not found"
**Solution**: Add `-lpthread` flag
```bash
g++ -std=c++17 -o scheduler src/*.cpp -I./include -lpthread
```

### Error: "C++17 features not supported"
**Solution**: Update g++ or use explicit flag
```bash
g++ --version  # Check version (need 7.0+)
g++ -std=gnu++17 -pthread -o scheduler src/*.cpp -I./include
```

### Error: "Cannot open include file"
**Solution**: Verify include path
```bash
g++ -std=c++17 -pthread -o scheduler src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
```

### Error: "Undefined reference to std::thread"
**Solution**: Link pthread library
```bash
g++ -std=c++17 -pthread -o scheduler src/*.cpp -I./include
```

---

## Verification

### Check compilation
```bash
./scheduler
# Should display menu without errors
```

### Check log generation
```bash
ls logs/
# Should show scheduler.log after running
```

### Run with valgrind (memory check)
```bash
valgrind --leak-check=full ./scheduler
```

---

## Performance Profiling

### Using gprof
```bash
g++ -std=c++17 -pthread -pg -o scheduler src/*.cpp -I./include
./scheduler
gprof scheduler gmon.out > analysis.txt
```

### Using perf (Linux)
```bash
perf record ./scheduler
perf report
```

---

## Cross-Compilation (Embedded Systems)

### ARM Cortex-A
```bash
arm-linux-gnueabihf-g++ -std=c++17 -pthread -o scheduler_arm src/*.cpp -I./include
```

### RISC-V
```bash
riscv64-linux-gnu-g++ -std=c++17 -pthread -o scheduler_riscv src/*.cpp -I./include
```

---

## IDE Integration

### Visual Studio Code (tasks.json)
```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Build Scheduler",
            "type": "shell",
            "command": "g++",
            "args": [
                "-std=c++17",
                "-pthread",
                "-g",
                "-o",
                "scheduler",
                "src/main.cpp",
                "src/Task.cpp",
                "src/Scheduler.cpp",
                "-I./include"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```

### CLion (CMakeLists.txt)
```cmake
cmake_minimum_required(VERSION 3.10)
project(scheduler_simulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

include_directories(include)

add_executable(scheduler
    src/main.cpp
    src/Task.cpp
    src/Scheduler.cpp
)

target_link_libraries(scheduler pthread)
```

---

## Testing

### Unit Test Example (add to project)
```cpp
// test_scheduler.cpp
#include "../include/Task.h"
#include <cassert>

void testTaskCreation() {
    Task t(1, 2, 0, 5);
    assert(t.getTaskId() == 1);
    assert(t.getPriority() == 2);
    assert(t.getRemainingTime() == 5);
}

int main() {
    testTaskCreation();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
```

Compile and run:
```bash
g++ -std=c++17 -o test_scheduler test_scheduler.cpp src/Task.cpp -I./include
./test_scheduler
```

---

## Deployment

### Create distributable package
```bash
mkdir -p scheduler_release
cp scheduler scheduler_release/
cp README.md scheduler_release/
cp -r logs scheduler_release/
tar -czf scheduler_v1.0.tar.gz scheduler_release/
```

### Install system-wide (Linux)
```bash
sudo cp scheduler /usr/local/bin/
sudo chmod +x /usr/local/bin/scheduler
scheduler  # Run from anywhere
```
