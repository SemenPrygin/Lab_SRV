#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

int factorial(int n);

void Func(std::string /*name*/) {
    for (int i = 0; i < 10'000'000; ++i) {
        factorial(10);
    }
}

int main() {
    std::cout << std::fixed << std::setprecision(3);

    std::clock_t start = std::clock();
    Func("t1");
    std::clock_t end = std::clock();
    std::cout << "1.2 One call: " << double(end - start) / CLOCKS_PER_SEC << " s\n";

    start = std::clock();
    Func("t1");
    Func("t2");
    end = std::clock();
    std::cout << "1.3 Sequential: " << double(end - start) / CLOCKS_PER_SEC << " s\n";

    start = std::clock();
    std::thread t1(Func, "t1");
    std::thread t2(Func, "t2");
    t1.join();
    t2.join();
    end = std::clock();
    std::cout << "1.3 Two threads: " << double(end - start) / CLOCKS_PER_SEC << " s\n";
}
