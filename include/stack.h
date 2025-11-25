#pragma once

#include <memory_resource>
#include <vector>
#include <cstddef>
#include <stdexcept>
#include <cstdlib>

template <typename T>
class Stack {
public:
    using allocator_type = std::pmr::polymorphic_allocator<T>;

    explicit Stack(std::size_t capacity, std::pmr::memory_resource* mr = std::pmr::get_default_resource());
    ~Stack() noexcept;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    template <typename... Args>
    void push(Args&&... args);

    void pop();
    T& top();
    const T& top() const;

    bool empty() const noexcept;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

    void clear();

private:
    allocator_type alloc;
    T** data_;
    std::size_t size_;
    std::size_t capacity_;
};

#include "stack.ipp"