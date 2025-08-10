#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "../include/LockFreeQueue.hpp"

constexpr int NUM_PRODUCERS = 4;
constexpr int NUM_CONSUMERS = 4;
constexpr int OPS_PER_THREAD = 1'000'000;

LockFreeQueue<int> queue;

void producer(int startVal) {
    for (int i = 0; i < OPS_PER_THREAD; ++i) {
        queue.enqueue(startVal + i);
    }
}

void consumer(int& counter) {
    int localCount = 0;
    while (localCount < OPS_PER_THREAD) {
        int* val = queue.dequeue();
        if (val) {
            ++localCount;
            delete val;
        }
    }
    counter += localCount;
}

int main() {
    std::vector<std::thread> threads;
    std::vector<int> counters(NUM_CONSUMERS, 0);

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        threads.emplace_back(producer, i * OPS_PER_THREAD);
    }

    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        threads.emplace_back(consumer, std::ref(counters[i]));
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = std::chrono::high_resolution_clock::now();
    double duration = std::chrono::duration<double>(end - start).count();

    int totalOps = 0;
    for (auto c : counters) totalOps += c;

    std::cout << "Total Dequeued: " << totalOps << "\n";
    std::cout << "Time taken: " << duration << " seconds\n";
    std::cout << "Throughput: " << (totalOps / duration) / 1e6 << " Mops/sec\n";

    return 0;
}
