#include <thread>

class joining_thread
{
private:
    std::thread t;

public:
    explicit joining_thread() noexcept = default;

    // Variadic template arguments
    template <typename Callable, typename... Args>
    explicit joining_thread(Callable &&func, Args &&...args) : t(std::thread(func, std::forward<Args>(args)...)) {}

    explicit joining_thread(std::thread t) noexcept : t(std::move(t)) {}

    // Move constructor
    joining_thread(joining_thread &&other) noexcept : t(std::move(other.t)) {}

    // Move assignment
    joining_thread &operator=(joining_thread &&other) noexcept
    {
        if (is_joinable)
            join_thread();

        t = std::move(other.t);
        return *this;
    }

    joining_thread &operator=(std::thread other) noexcept
    {
        if (is_joinable())
            join_thread();

        t = std::move(other);
        return *this;
    }

    // Copy things I do not want it as that will create a mess
    joining_thread(const joining_thread &other) = delete;
    joining_thread &operator=(const joining_thread &other) = delete;

    bool is_joinable() const noexcept
    {
        return t.joinable();
    }

    void join_thread()
    {
        t.join();
        return;
    }

    void detach()
    {
        t.detach();
    }

    ~joining_thread() noexcept
    {
        if (is_joinable())
            join_thread();
    }
};