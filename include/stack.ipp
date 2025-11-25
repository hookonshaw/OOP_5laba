#pragma once

#include "stack.h"

#include <algorithm>
#include <memory>

template <typename T>
Stack<T>::Stack(std::size_t capacity, std::pmr::memory_resource* mr)
    : alloc(mr), data_(nullptr), size_(0), capacity_(capacity) {
    
    if (capacity_ > 0) {
        data_ = static_cast<T**>(std::malloc(sizeof(T*) * capacity_));
        if (!data_) {
            throw std::bad_alloc();
        }
        for (std::size_t i = 0; i < capacity_; ++i) {
            data_[i] = nullptr;
        }
    }
}

template <typename T>
Stack<T>::~Stack() noexcept {
    clear();
    if (data_) {
        std::free(data_);
    }
}

template <typename T>
template <typename... Args>
void Stack<T>::push(Args&&... args) {
    if (size_ >= capacity_) {
        throw std::runtime_error("Stack capacity exceeded");
    }
    T* element = alloc.allocate(1);
    new (element) T(std::forward<Args>(args)...);
    data_[size_] = element;
    ++size_;
}

template <typename T>
void Stack<T>::pop() {
    if (empty()) {
        throw std::runtime_error("Stack is empty");
    }
    
    --size_;
    data_[size_]->~T();
    alloc.deallocate(data_[size_], 1);
    data_[size_] = nullptr;
}

template <typename T>
T& Stack<T>::top() {
    if (empty()) {
        throw std::runtime_error("Stack is empty");
    }
    return *data_[size_ - 1];
}

template <typename T>
const T& Stack<T>::top() const {
    if (empty()) {
        throw std::runtime_error("Stack is empty");
    }
    return *data_[size_ - 1];
}

template <typename T>
bool Stack<T>::empty() const noexcept {
    return size_ == 0;
}

template <typename T>
std::size_t Stack<T>::size() const noexcept {
    return size_;
}

template <typename T>
std::size_t Stack<T>::capacity() const noexcept {
    return capacity_;
}

template <typename T>
void Stack<T>::clear() {
    while (!empty()) {
        pop();
    }
}