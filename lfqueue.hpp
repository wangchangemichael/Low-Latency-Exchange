#pragma once

#include "macros.hpp" 
#include <vector>
#include <atomic>
#include <iostream>

namespace Common{

    template <typename T>
    class LFQueue final 
    {
        public:
            LFQueue(std::size_t num_elems) noexcept
            : store_(num_elems, T()), next_write_index_(0), next_read_index_(0),num_elements_(0){}

            auto getNextToWriteTo() noexcept -> T *
            {
                return &store_[next_write_index_];
            }

            auto updateWriteIndex() noexcept ->void
            {
                next_write_index_ = (next_write_index_ + 1) % store_.size();
                num_elements_++;
            }

            auto getNextToRead() const noexcept -> const T*
            {
                return (size() ? &store_[next_read_index_] : nullptr);
            }

            auto updateReadIndex() noexcept -> void
            {
                next_read_index_ = (next_read_index_ + 1) % store_.size();
                ASSERT(num_elements_ != 0, "Read an empty queue on thread: " + std::to_string(pthread_self())); 
                num_elements_--;
            }

            auto size() const noexcept -> std::size_t
            {
                return num_elements_.load();
            }

            LFQueue() = delete;
            LFQueue(const LFQueue&) = delete;
            LFQueue(LFQueue&&) = delete;
            LFQueue<T> & operator=(const LFQueue&) = delete;
            LFQueue<T> & operator=(LFQueue&&) = delete;
                    

        private:
            std::vector<T> store_;

            std::atomic<std::size_t> next_write_index_;
            std::atomic<std::size_t> next_read_index_;

            std::atomic<std::size_t> num_elements_;
    };

}










