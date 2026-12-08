#include <ctime>
#include <functional>
#include <iomanip>
#include <iostream>
#include <thread>

int factorial(int n);

void Func(long long& sum) {
    long long total = 0;
    for (int i = 0; i < 10'000'000; ++i) {
        total += factorial(10);
    }
    sum = total;
}

int main() {
    const long long expected = 3'628'800LL * 10'000'000;
    long long first = 0;
    long long second = 0;

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "10! = " << factorial(10) << ", 10000000 calls per run\n";

    std::clock_t start = std::clock();
    Func(first);
    std::clock_t end = std::clock();
    std::cout << "1.2 One call: " << double(end - start) / CLOCKS_PER_SEC << " s\n";
    if (first != expected) {
        return 1;
    }

    start = std::clock();
    Func(first);
    Func(second);
    end = std::clock();
    std::cout << "1.3 Sequential: " << double(end - start) / CLOCKS_PER_SEC << " s\n";
    if (first != expected || second != expected) {
        return 1;
    }

    first = 0;
    second = 0;
    start = std::clock();
    std::thread t1(Func, std::ref(first));
    std::thread t2(Func, std::ref(second));
    t1.join();
    t2.join();
    end = std::clock();
    std::cout << "1.3 Two threads: " << double(end - start) / CLOCKS_PER_SEC << " s\n";
    std::cout << "Checksums: " << first << ' ' << second << '\n';
    if (first != expected || second != expected) {
        return 1;
    }
}
