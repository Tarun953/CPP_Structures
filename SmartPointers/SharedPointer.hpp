template <typename T>
class SharedPointer
{
private:
    T *ptr;
    int *refCnt;

public:
    SharedPointer() : ptr(nullptr), refCnt(nullptr) {}
    explicit SharedPointer(T *ptr) : ptr(ptr), refCnt(new int(1)) {}

    // Copy Constructor
    SharedPointer(SharedPointer &other) : ptr(other.ptr), refCnt(other.refCnt)
    {
        ++(*refCnt);
    }

    // Move Constructor
    SharedPointer(SharedPointer &&other) : ptr(other.ptr), refCnt(other.refCnt)
    {
        other.ptr = nullptr;
        other.refCnt = nullptr;
    }

    // Copy assignment
    SharedPointer &operator=(SharedPointer &other)
    {
        if (this != &other)
        {
            if (refCnt && (--(*refCnt) == 0))
            {
                delete ptr;
                delete refCnt;
            }

            ptr = other.ptr;
            refCnt = other.refCnt;
            ++(*refCnt);
        }

        return *this;
    }

    // Move assignment
    SharedPointer &operator=(SharedPointer &&other)
    {
        if (this != &other)
        {
            if (refCnt && (--(*refCnt) == 0))
            {
                delete ptr;
                delete refCnt;
            }
            ptr = other.ptr;
            refCnt = other.refCnt;
            other.ptr = nullptr;
            other.refCnt = nullptr;
        }

        return *this;
    }

    // Getters functions
    T &operator*()
    {
        return *ptr;
    }

    T *operator->()
    {
        return ptr;
    }

    ~SharedPointer()
    {
        if (refCnt && --(*refCnt))
        {
            delete ptr;
            delete refCnt;
        }
    }
};