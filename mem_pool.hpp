#pragma once
#include <vector>
#include "macros.hpp"
#include <cstdint>
#include <string>

namespace Common{
    template <typename T >
    class MemPool final
    {
        public:
            explicit MemPool(std::size_t num_elems)
            : store_(num_elems, ObjectBlock{T() , true})
            {
                ASSERT(&store_[0]== reinterpret_cast<ObjectBlock *>(&(store_[0].object_)), "T object should be first member of ObjectBlock.");
            }
            template <typename... Args>
            T* allocate(Args... args) noexcept 
            {
                ObjectBlock *ob = &store_[next_free_index];
                ASSERT(ob->is_free, "Expected free ObjectBlock at index: " + std::to_string(next_free_index));
                T* ret = &(ob->object_);
                store_[next_free_index].is_free = false;
                ret = new(ret) T(args...);
                update_next_free_index();
                return ret;
            }

            void deallocate(const T* T_ptr) noexcept
            {
                const auto index = reinterpret_cast<const ObjectBlock *>(T_ptr) - &store_[0];
                ASSERT( index >= 0 && static_cast<std::size_t>(index) < store_.size() , "The element is not stored in the memory pool!" );
                ASSERT(!store_[index].is_free, "Expected occupied ObjectBlock at index: " + std::to_string(index));
                store_[index].is_free = true;
            }

            MemPool() = delete;
            MemPool(const MemPool<T>&) = delete;
            MemPool(MemPool<T>&& ) = delete;
            MemPool<T> &operator=(const MemPool<T>&) = delete; 
            MemPool<T> &operator=(MemPool<T>&&) = delete; 


        private:
            void update_next_free_index() noexcept
            {
                std::size_t initial_free_index = next_free_index;
                while(!store_[next_free_index].is_free )
                {
                    ++next_free_index;
                    if (UNLIKELY(next_free_index == store_.size()))
                        next_free_index = 0;
                    if (UNLIKELY(next_free_index == initial_free_index)) 
                    {
                        ASSERT(next_free_index != initial_free_index, "Run out of memory pool!");
                    }
                }
            }

            struct ObjectBlock
            {
                T object_;
                bool is_free;
            };

            std::vector<ObjectBlock> store_;

            std::size_t next_free_index = 0;
    };



}