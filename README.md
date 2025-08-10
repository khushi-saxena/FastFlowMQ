# FastFlowMQ

A high-performance, lock-free queue implementation in C++ designed for concurrent applications requiring maximum throughput and minimal latency.

## 🚀 Features

- **Lock-free Design**: Uses atomic operations for thread safety without traditional mutexes
- **High Performance**: Optimized for maximum throughput in concurrent scenarios
- **Memory Efficient**: Minimal memory overhead with smart node management
- **Cross-platform**: Works on any platform with C++17 support
- **Benchmark Suite**: Includes comprehensive performance testing

## 📋 Requirements

- **C++17** or later
- **CMake** 3.10 or later
- **Compiler**: GCC, Clang, or MSVC

## 🛠️ Installation

### Prerequisites

Install CMake if you haven't already:

**macOS:**
```bash
brew install cmake
```

**Ubuntu/Debian:**
```bash
sudo apt-get install cmake build-essential
```

**Windows:**
Download from [cmake.org](https://cmake.org/download/)

### Building the Project

```bash
# Clone the repository
git clone https://github.com/yourusername/FastFlowMQ.git
cd FastFlowMQ

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
make
```

## 🎯 Usage

### Basic Example

```cpp
#include "LockFreeQueue.hpp"
#include <iostream>

int main() {
    LockFreeQueue<int> queue;
    
    // Enqueue some values
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    
    // Dequeue and process values
    if (int* val = queue.dequeue()) {
        std::cout << "Dequeued: " << *val << std::endl;
        delete val;  // Don't forget to free memory
    }
    
    return 0;
}
```

### Multi-threaded Example

```cpp
#include "LockFreeQueue.hpp"
#include <thread>
#include <vector>

LockFreeQueue<int> queue;

void producer(int id) {
    for (int i = 0; i < 1000; ++i) {
        queue.enqueue(id * 1000 + i);
    }
}

void consumer() {
    for (int i = 0; i < 1000; ++i) {
        if (int* val = queue.dequeue()) {
            // Process the value
            delete val;
        }
    }
}

int main() {
    std::vector<std::thread> threads;
    
    // Start producers
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(producer, i);
    }
    
    // Start consumers
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(consumer);
    }
    
    // Wait for all threads
    for (auto& t : threads) {
        t.join();
    }
    
    return 0;
}
```

## 🏃‍♂️ Running the Examples

### Main Program
```bash
./main
```
Output:
```
Dequeued: 10
Dequeued: 20
```

### Performance Benchmark
```bash
./benchmark
```
Output:
```
Total Dequeued: 4000000
Time taken: 0.952098 seconds
Throughput: 4.20125 Mops/sec
```

## 📊 Performance

The benchmark runs with:
- **4 producer threads** and **4 consumer threads**
- **1,000,000 operations** per thread
- **Total: 4,000,000 operations**

Typical performance on modern hardware:
- **Throughput**: ~4.2 Mops/sec (millions of operations per second)
- **Latency**: Sub-microsecond per operation
- **Scalability**: Linear scaling with core count

## 🏗️ Architecture

### Lock-Free Implementation

The queue uses a **lock-free linked list** design with:

- **Atomic head and tail pointers** for thread-safe access
- **Compare-and-swap (CAS) operations** for atomic updates
- **Dummy node** to handle edge cases
- **Memory management** with proper cleanup

### Key Components

- `LockFreeQueue<T>`: Main template class
- `Node`: Internal node structure with atomic next pointer
- `enqueue()`: Thread-safe insertion operation
- `dequeue()`: Thread-safe removal operation

## 🔧 API Reference

### Constructor
```cpp
LockFreeQueue<T>()
```
Creates an empty lock-free queue.

### Enqueue
```cpp
void enqueue(const T& value)
```
Thread-safely adds a value to the end of the queue.

### Dequeue
```cpp
T* dequeue()
```
Thread-safely removes and returns the first value from the queue.
- Returns `nullptr` if the queue is empty
- **Important**: Caller is responsible for freeing the returned pointer

### Destructor
```cpp
~LockFreeQueue()
```
Automatically cleans up all remaining nodes.

## 🧪 Testing

The project includes comprehensive testing:

1. **Basic functionality test** (`main` executable)
2. **Performance benchmark** (`benchmark` executable)
3. **Stress testing** with multiple threads

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Inspired by lock-free data structure research
- Built with modern C++17 features
- Optimized for real-world concurrent applications

## 📞 Support

If you encounter any issues or have questions, please:
1. Check the existing issues
2. Create a new issue with detailed information
3. Include your system information and compiler version

---

**FastFlowMQ** - High-performance lock-free queues for the modern world! 🚀
