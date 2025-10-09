#include "MemoryPool.hpp"
#include <iostream>
#include <string>
#include <chrono>

class Order
{
private:
    int64_t orderId;
    int64_t tokenNum;
    std::string symbol;
    int32_t quantity;
    long double price;
    char orderType;

public:
    Order(int64_t orderId, int64_t tokenNum, std::string symbol, int32_t quantity, long double price, char orderType)
        : orderId(orderId), tokenNum(tokenNum), symbol(symbol), quantity(quantity), price(price), orderType(orderType) {}

    ~Order()
    {
        orderId = 0;
        tokenNum = 0;
        symbol = "";
        quantity = 0;
        price = 0;
    }
};

int main()
{
    // Performance comparison between MemoryPool and normal allocations
    {
        constexpr int N = 1e6;
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<int *> ptrs;
        for (int i = 0; i < N; i++)
        {
            ptrs.push_back(new int(i));
        }

        for (int i = 0; i < N; i++)
        {
            delete ptrs[i];
        }
        auto end = std::chrono::high_resolution_clock::now();

        std::cout << "Time taken in allocation and freeing: " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << "\n";

        ptrs.clear();
        start = std::chrono::high_resolution_clock::now();
        MemoryPool<int> pool(N);
        for (int i = 0; i < N; i++)
        {
            ptrs.push_back(pool.allocate(i));
        }

        for (auto it : ptrs)
        {
            pool.deallocate(it);
        }
        end = std::chrono::high_resolution_clock::now();
        std::cout << "Time taken in allocation and freeing: " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << "\n";
    }
}