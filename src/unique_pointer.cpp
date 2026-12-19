#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>

namespace experimental
{

template <typename _T>
struct default_delete
{
    constexpr default_delete() noexcept = default;

    constexpr void operator()(_T* ptr) const noexcept
    {
        static_assert(sizeof(_T) > 0, "Can't delete incomplete type!");
        delete ptr;
    }
};

template <typename _T>
struct default_delete<_T[]>
{
    constexpr default_delete() noexcept = default;

    constexpr void operator()(_T* ptr) const noexcept
    {
        static_assert(sizeof(_T) > 0, "Can't delete incomplete type!");
        delete[] ptr;
    }
};

template <typename _T, typename _Del = experimental::default_delete<_T>>
class unique_ptr
{
public:
    using type = _T;
    using pointer = type*;
    using reference = type&;
    using deleter = _Del;

    unique_ptr();
    unique_ptr(pointer ptr);

    unique_ptr(const unique_ptr<type, deleter>&) = delete;
    unique_ptr<type, deleter>&
    operator=(const unique_ptr<type, deleter>&) = delete;

    unique_ptr(unique_ptr<type, deleter>&& other) noexcept;
    unique_ptr<type, deleter>&
    operator=(unique_ptr<type, deleter>&& rhs) noexcept;

    ~unique_ptr();

    pointer get() noexcept;
    void reset();
    void swap(unique_ptr<type, deleter>& other) noexcept;

    bool empty() const noexcept;
    operator bool() const noexcept;

    pointer operator->();
    reference operator*();
    reference operator[](size_t index);

private:
    pointer m_ptr;
    [[no_unique_address]] deleter m_deleter;
};

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::unique_ptr() : unique_ptr<_T, _Del>(nullptr)
{
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::unique_ptr(pointer ptr) : m_ptr(ptr), m_deleter()
{
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::unique_ptr(unique_ptr<_T, _Del>&& other) noexcept
{
    m_ptr = std::exchange(other.m_ptr, nullptr);
    m_deleter = std::exchange(other.m_deleter, m_deleter);
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>&
unique_ptr<_T, _Del>::operator=(unique_ptr<_T, _Del>&& other) noexcept
{
    m_ptr = std::exchange(other.m_ptr, nullptr);
    m_deleter = std::exchange(other.m_deleter, m_deleter);
    return *this;
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::~unique_ptr()
{
    reset();
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::pointer unique_ptr<_T, _Del>::get() noexcept
{
    return m_ptr;
}

template <typename _T, typename _Del>
void unique_ptr<_T, _Del>::reset()
{
    m_deleter(m_ptr);
}

template <typename _T, typename _Del>
void unique_ptr<_T, _Del>::swap(unique_ptr<_T, _Del>& other) noexcept
{
    std::swap(m_ptr, other.m_ptr);
    std::swap(m_deleter, other.m_deleter);
}

template <typename _T, typename _Del>
bool unique_ptr<_T, _Del>::empty() const noexcept
{
    return m_ptr == nullptr;
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::operator bool() const noexcept
{
    return !empty();
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::pointer unique_ptr<_T, _Del>::operator->()
{
    return m_ptr;
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::reference unique_ptr<_T, _Del>::operator*()
{
    return *m_ptr;
}

template <typename _T, typename _Del>
unique_ptr<_T, _Del>::reference unique_ptr<_T, _Del>::operator[](size_t index)
{
    return m_ptr[index];
}

template <typename _T, typename _Del = default_delete<_T>, typename... Args>
unique_ptr<_T, _Del> make_unique(Args... args)
{
    unique_ptr<_T, _Del> ptr = new _T(std::forward<Args>(args)...);
    return ptr;
}

} // namespace experimental

int main()
{
    experimental::unique_ptr<int> i_ptr;
    experimental::unique_ptr<double> d_ptr = new double(4.2);
    assert(i_ptr.empty() && "i_ptr.empty() returned false");
    assert(d_ptr && "d_ptr.operator bool() returned false");

    auto s_ptr = experimental::make_unique<std::string>("HelloWorld");
    std::cout << *s_ptr << std::endl;

    experimental::unique_ptr i_arr =
        new int[10](42, 42, 42, 42, 42, 42, 42, 42, 42, 42);
    for (int i = 0; i < 10; ++i)
        std::cout << i_arr[i] << ' ';

    std::cout << std::endl;

    return EXIT_SUCCESS;
}
