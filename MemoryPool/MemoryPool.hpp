#ifndef MEMORY_POOL_HPP
#define MEMORY_POOL_HPP

#include <memory>
#include <vector>

template <typename T>
union Block
{
    typename std::aligned_storage<sizeof(T), alignof(T)>::type element;
    Block *next;
};

template <typename T>
class MemoryPool
{
private:
    std::size_t capacity;
    std::size_t size;
    std::vector<Block<T> *> allocatedBlocks;
    Block<T> *freeList;

    // Reserve the amount of memory that is passed
    void reserve()
    {
        Block<T> *newBlocks = new Block<T>[capacity];
        allocatedBlocks.push_back(newBlocks);
        for (std::size_t i = 0; i < capacity; i++)
        {
            newBlocks[i].next = freeList;
            freeList = &newBlocks[i];
        }
        return;
    }

public:
    MemoryPool(std::size_t capacity) : size(0), capacity(capacity), freeList(nullptr)
    {
        reserve();
    }

    template <typename... Args>
    T *allocate(Args &&...args)
    {
        if (!freeList)
        {
            return nullptr;
        }
        Block<T> *newBlock = freeList;
        freeList = freeList->next;
        ::new (&(newBlock->element)) T(std::forward<Args>(args)...);
        return reinterpret_cast<T *>(&(newBlock->element));
    }

    void deallocate(T *ptr)
    {
        if (!ptr)
            return;
        // Custom call to destructor of T for pointer
        ptr->~T();

        // Cast pointer back to Block<T>*
        Block<T> *block = reinterpret_cast<Block<T> *>(ptr);
        block->next = freeList;
        freeList = block;
        return;
    }

    ~MemoryPool()
    {
        for (Block<T> *it : allocatedBlocks)
        {
            delete[] it;
        }
    }
};
#endif