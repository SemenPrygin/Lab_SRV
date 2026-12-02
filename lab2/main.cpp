#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#ifndef WITHOUT_MUTEX
#include <mutex>
std::mutex m;
#endif
#include <string>
#include <thread>

void Func(std::string name) {
    long double i = 0;
    std::uint64_t iterations = 0;
    const auto start = std::chrono::steady_clock::now();
    const auto deadline = start + std::chrono::seconds(1);
    while (std::chrono::steady_clock::now() < deadline) {
        i += 1e-9L;
        ++iterations;
    }
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
#ifndef WITHOUT_MUTEX
    std::lock_guard<std::mutex> lock(m);
#endif
    std::cout << name << ": " << i << "; iterations=" << iterations
              << "; wall=" << elapsed << " s" << std::endl;
}
int main() {
    std::cout << std::fixed << std::setprecision(12);
#ifdef WITHOUT_MUTEX
    std::cout << "Three threads, no output mutex\n";
#else
    std::cout << "Three threads, output protected by mutex\n";
#endif
    std::cout << "sizeof(long double)=" << sizeof(long double) << '\n';
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");
    thread1.join(); thread2.join(); thread3.join();
}
