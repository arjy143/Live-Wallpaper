#pragma once

#include <type_traits>
#include <atomic>
#include <optional>

//Fast lock free SPSC ring buffer class.
//NOTE: Capacity should ideally be a power of 2 for efficiency
template <typename T, size_t Capacity>
    requires std::is_trivially_copyable_v<T> && ((Capacity && (Capacity & (Capacity - 1))) == 0)
class RingBuffer
{
    public:
        //producer thread calls this
        void push(const T& obj)
        {
            //producer owns head, meaning it is the only thread modifying it, so reading can be relaxed.
            const size_t current_head = head_.load(std::memory_order_relaxed);

            //consumer may have written to tail, so to ensure we don't overwrite their work, acquire is used.
            //the head is incremented and release is used at the end, like releasing a lock.
            const size_t current_tail = tail_.load(std::memory_order_acquire);

            if (current_head - current_tail == Capacity)
            {
                return;
            }

            internal_buffer_[current_head & mask_] = obj;

            head_.store(current_head + 1, std::memory_order_release);
        }

        //consumer thread calls this
        std::optional<T> pop()
        {
            //opposite memory ordering to push, because the tail counter is needed to know where to read from.
            const size_t current_tail = tail_.load(std::memory_order_relaxed);

            const size_t current_head = head_.load(std::memory_order_acquire);
            
            if (current_tail == current_head)
            {
                return std::nullopt;
            }

            T obj = internal_buffer_[current_tail & mask_];

            tail_.store(current_tail + 1, std::memory_order_release);

            return obj;
        }

        
    private:
        //contiguous buffer underlying the ring buffer
        T internal_buffer_[Capacity];
        
        //atomic counters aligned to cache line size to prevent false sharing
        alignas(std::hardware_destructive_interference_size) std::atomic<size_t> head_{0};
        alignas(std::hardware_destructive_interference_size) std::atomic<size_t> tail_{0};

        //bitmask that lets counters be wrapped around
        std::size_t mask_ = Capacity - 1;
};
