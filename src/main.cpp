#include <iostream>
#include "LockFreeQueue.hpp"

int main() {
    LockFreeQueue<int> q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    if (int* val = q.dequeue()) {
        std::cout << "Dequeued: " << *val << std::endl;
        delete val;
    }

    if (int* val = q.dequeue()) {
        std::cout << "Dequeued: " << *val << std::endl;
        delete val;
    }

    return 0;
}
