#pragma once
#include <atomic>
#include <thread>

class AtomicMutex {
    std::atomic<bool> locked_{false};
public:
    AtomicMutex() noexcept = default;
    AtomicMutex(const AtomicMutex&) = delete;
    AtomicMutex& operator=(const AtomicMutex&) = delete;
    void lock() noexcept {
        bool expected=false;
        while(!locked_.compare_exchange_weak(expected,true,
                std::memory_order_acquire,std::memory_order_relaxed)) {
            // После неудачного обмена expected может стать true.
            expected=false;
            std::this_thread::yield();
        }
    }
    void unlock() noexcept {
        locked_.store(false,std::memory_order_release);
    }
};
