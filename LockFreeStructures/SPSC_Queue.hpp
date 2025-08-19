#ifndef SPSC_QUEUE_HPP
#define SPSC_QUEUE_HPP

#include <atomic>
#include <new>

template <typename T>
class SPSC_Queue
{
private:
    constexpr static const int CACHE_LINE_SIZE = std::hardware_destructive_interference_size;
    static const int maxSize = 10000;

    alignas(CACHE_LINE_SIZE) std::atomic<int> _head;
    alignas(CACHE_LINE_SIZE) std::atomic<int> _tail;
    T queue[maxSize];
    size_t _capacity;

public:
    SPSC_Queue() : _capacity(maxSize)
    {
        _head = 0;
        _tail = 0;
    }

    SPSC_Queue(size_t capcacity_)
    {
        SPSC_Queue();
        _capacity = capcacity_;
    }

    // Declare the Copy and Move operators and constructors

    ~SPSC_Queue();
};

#endif