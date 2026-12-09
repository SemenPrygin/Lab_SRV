#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

#ifndef WITHOUT_MUTEX//режим без мьютекса
#include <mutex>
std::mutex m;
#endif

void Func(std::string name) {
    long double i = 0;
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);//предел работы потока

    while (std::chrono::steady_clock::now() < end) {//считаем одну секунду
        i += 1e-9L;//шаг накопления
    }

#ifndef WITHOUT_MUTEX
    m.lock();//защищаем только вывод
#endif
    std::cout << name << ": " << i << std::endl;
#ifndef WITHOUT_MUTEX
    m.unlock();
#endif
}

int main() {
    std::cout << std::fixed << std::setprecision(12);//12 знаков после точки

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");

    thread1.join();//ждём завершения потока
    thread2.join();
    thread3.join();
}
