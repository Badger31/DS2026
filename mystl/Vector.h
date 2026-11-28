#pragma once
#include <cstddef>
#include <stdexcept>

namespace mystl {

    template<typename T>
    class Vector {
    private:
        T* data_;
        size_t size_;
        size_t cap_;
    public:
        Vector() : data_(nullptr), size_(0), cap_(0) {}
        ~Vector() { delete[] data_; }

        void push_back(const T& val) {
            if (size_ >= cap_) {
                size_t newcap = cap_ ? cap_ * 2 : 4;
                T* newd = new T[newcap];
                for (size_t i = 0; i < size_; ++i)
                    newd[i] = data_[i];
                delete[] data_;
                data_ = newd;
                cap_ = newcap;
            }
            data_[size_++] = val;
        }

        void pop_back() {
            if (size_ == 0)
                throw std::runtime_error("pop empty vector");
            size_--;
        }

        T& back() {
            if (size_ == 0)
                throw std::runtime_error("back empty vector");
            return data_[size_ - 1];
        }
        const T& back() const {
            if (size_ == 0)
                throw std::runtime_error("back empty vector");
            return data_[size_ - 1];
        }

        size_t size() const noexcept { return size_; }
        bool empty() const noexcept { return size_ == 0; }
        void clear() { size_ = 0; }
    };

}
