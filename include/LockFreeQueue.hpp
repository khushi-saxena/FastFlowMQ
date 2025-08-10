#ifndef LOCKFREEQUEUE_HPP
#define LOCKFREEQUEUE_HPP

#include <atomic>
#include <cassert>

template <typename T>
class LockFreeQueue {
private:
    struct Node {
        T value;
        std::atomic<Node*> next;
        Node(const T& val) : value(val), next(nullptr) {}
    };

    std::atomic<Node*> head;
    std::atomic<Node*> tail;

public:
    LockFreeQueue() {
        Node* dummy = new Node(T());
        head.store(dummy);
        tail.store(dummy);
    }

    ~LockFreeQueue() {
        while (dequeue()); // Clean up
        delete head.load();
    }

    void enqueue(const T& val) {
        Node* newNode = new Node(val);
        Node* oldTail;
        while (true) {
            oldTail = tail.load();
            Node* next = oldTail->next.load();
            if (oldTail == tail.load()) {
                if (next == nullptr) {
                    if (oldTail->next.compare_exchange_weak(next, newNode)) {
                        break;
                    }
                } else {
                    tail.compare_exchange_weak(oldTail, next);
                }
            }
        }
        tail.compare_exchange_weak(oldTail, newNode);
    }

    T* dequeue() {
        Node* oldHead;
        while (true) {
            oldHead = head.load();
            Node* oldTail = tail.load();
            Node* next = oldHead->next.load();
            if (oldHead == head.load()) {
                if (oldHead == oldTail) {
                    if (next == nullptr) {
                        return nullptr; // empty
                    }
                    tail.compare_exchange_weak(oldTail, next);
                } else {
                    if (next != nullptr && head.compare_exchange_weak(oldHead, next)) {
                        T* val = new T(next->value);
                        delete oldHead;
                        return val;
                    }
                }
            }
        }
    }
};

#endif // LOCKFREEQUEUE_HPP
