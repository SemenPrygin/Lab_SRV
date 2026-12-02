#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <thread>

std::uint64_t factorial(unsigned n);
constexpr std::uint64_t repetitions = 10'000'000;
constexpr std::uint64_t expected = 3'628'800ULL * repetitions;
void Func(std::string name, std::uint64_t& sum) {
    (void)name;
    std::uint64_t local_sum = 0;
    for (std::uint64_t k = 0; k < repetitions; ++k) local_sum += factorial(10);
    sum = local_sum;
}
template<class F> void measure(const char* label, F f) {
    const auto wall_start = std::chrono::steady_clock::now();
    const auto start = std::clock();
    f();
    const auto end = std::clock();
    const auto wall_end = std::chrono::steady_clock::now();
    std::cout << label << ": clock=" << double(end-start)/CLOCKS_PER_SEC
              << " s; wall=" << std::chrono::duration<double>(wall_end-wall_start).count() << " s\n";
}
int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "all";
    std::cout << std::fixed << std::setprecision(6);
    if (mode == "warmup" || mode == "all") {
        const std::string s = "01234";
        std::cout << "1.1 Safe reproduction before out-of-bounds:\n";
        unsigned i = static_cast<unsigned>(s.size()) - 1;
        for (unsigned step = 0; step < s.size(); ++step, --i) std::cout << s[i] << '\n';
        std::cout << "After unsigned decrement: i=" << i << "; i>=0 is always true\n";
        std::cout << "Original next access is undefined behavior; it is not executed.\n";
        std::cout << "Correct reverse loop: ";
        for (std::size_t k = s.size(); k > 0; --k) std::cout << s[k-1];
        std::cout << '\n';
    }
    if (mode == "benchmark" || mode == "all") {
        std::cout << "10! x " << repetitions << " per function; logical CPUs="
                  << std::thread::hardware_concurrency() << '\n';
        std::uint64_t a=0, b=0;
        measure("1.2 Single", [&] { Func("t1", a); });
        if (a != expected) return 1;
        measure("1.3 Sequential x2", [&] { Func("t1", a); Func("t2", b); });
        if (a != expected || b != expected) return 1;
        measure("1.3 Parallel x2", [&] {
            std::thread thread1(Func, "t1", std::ref(a));
            std::thread thread2(Func, "t2", std::ref(b));
            thread1.join(); thread2.join();
        });
        std::cout << "Checksums: " << a << " " << b << '\n';
        if (a != expected || b != expected) return 1;
    }
    if (mode != "all" && mode != "warmup" && mode != "benchmark") return 2;
}
