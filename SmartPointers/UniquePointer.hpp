template <typename T>
class UniquePointer
{
private:
    T *ptr;

public:
    UniquePointer() : ptr(nullptr) {}

    explicit UniquePointer(T *ptr) : ptr(ptr) {}

    // Copy constructor delete
    UniquePointer(UniquePointer &) = delete;
    // Copy assignment delete
    UniquePointer &operator=(UniquePointer &) = delete;

    // Move Constructor
    UniquePointer(UniquePointer &&obj) : ptr(obj.ptr)
    {
        obj.ptr = nullptr;
    }

    // Move assignment
    UniquePointer &operator=(UniquePointer &&obj) noexcept
    {
        if (this != &obj)
        {
            delete ptr;
            ptr = obj.ptr;
            obj.ptr = nullptr;
        }
        return *this;
    }

    T &operator*()
    {
        return *ptr;
    }

    T *operator->()
    {
        return ptr;
    }

    void reset(T *p = nullptr)
    {
        if (ptr != p)
        {
            delete ptr;
            ptr = p;
        }
    }

    T *get()
    {
        return ptr;
    }

    ~UniquePointer()
    {
        delete ptr;
    }
};