#include <memory>

namespace experimental
{

template <typename _T, typename _Del = std::default_delete<_T>>
class unique_ptr
{
public:
    using type = _T;
    using pointer = type*;
    using reference = type&;

    unique_ptr();
    unique_ptr(pointer ptr);

    unique_ptr(const unique_ptr<type>&) = delete;
    unique_ptr<type>& operator=(const unique_ptr<type>&) = delete;

    unique_ptr(unique_ptr<type>&& other) noexcept;
    unique_ptr<type>& operator=(unique_ptr<type> rhs) noexcept;

    ~unique_ptr();

    pointer get();
    void reset();
    void swap();

    bool empty();
    operator bool();

    pointer operator->();
    reference operator*();

private:
    pointer m_ptr;
};
} // namespace experimental
