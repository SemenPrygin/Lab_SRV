#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

#ifndef WITHOUT_MUTEX
#include <mutex>
std::mutex m;
#endif

void Func(std::string name) {
    long double i = 0;
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);

    while (std::chrono::steady_clock::now() < end) {
        i += 1e-9L;
    }

#ifndef WITHOUT_MUTEX
    m.lock();
#endif
    std::cout << name << ": " << i << std::endl;
#ifndef WITHOUT_MUTEX
    m.unlock();
#endif
}

int main() {
    std::cout << std::fixed << std::setprecision(12);

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");

    thread1.join();
    thread2.join();
    thread3.join();
}
