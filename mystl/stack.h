#pragma once
#include "vector.h"

namespace mystl {

    template<typename T>
    class Stack {
    private:
        Vector<T> vec_;
    public:
        void push(const T& v) { vec_.push_back(v); }
        void pop() { vec_.pop_back(); }
        T& top() { return vec_.back(); }
        const T& top() const { return vec_.back(); }
        bool empty() const noexcept { return vec_.empty(); }
        size_t size() const noexcept { return vec_.size(); }
        void clear() { vec_.clear(); }
    };

}
