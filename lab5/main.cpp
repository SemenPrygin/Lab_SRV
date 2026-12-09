#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include "atomic_mutex.hpp"
#include <thread>

using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

enum Result { running, fired, unpaid, resigned };

AtomicMutex m;//самодельный мьютекс
int dishes[3];
int eaten[3];
bool waiting_to_eat[3];
int gluttony;
int efficiency_factor;
Result result;
double seconds;

void serve() {
    for (int i = 0; i < 3; ++i) {
        dishes[i] += efficiency_factor / 3;//делим добавку на троих
        waiting_to_eat[i] = eaten[i] <= 10000;//отмечаем активных участников
    }
}

void cook() {
    Clock::time_point start;
    {
        std::lock_guard<AtomicMutex> lock(m);//блокировка на время раздачи
        start = Clock::now();
        serve();
    }

    while (true) {
        std::this_thread::sleep_for(1ms);//пауза между проверками
        std::lock_guard<AtomicMutex> lock(m);
        if (result != running) {
            break;
        }
        if (waiting_to_eat[0] || waiting_to_eat[1] || waiting_to_eat[2]) {//ждём окончания текущего раунда
            continue;
        }

        const auto elapsed = Clock::now() - start;
        if (elapsed >= 5s) {//проверяем время после раунда
            seconds = std::chrono::duration<double>(elapsed).count();
            result = resigned;
            break;
        }
        serve();
    }
}

void eat(int id) {
    while (true) {
        m.lock();

        if (result != running || eaten[id] > 10000) {//выход по исходу или лимиту
            m.unlock();
            break;
        }

        if (waiting_to_eat[id]) {
            int amount = std::min(gluttony, dishes[id]);//не берём больше остатка
            dishes[id] -= amount;
            eaten[id] += amount;
            waiting_to_eat[id] = false;//ход участника завершён

            if (dishes[id] == 0) {
                result = fired;
            } else if (eaten[0] > 10000 && eaten[1] > 10000 && eaten[2] > 10000) {//все трое превысили лимит
                result = unpaid;
            }
        }

        m.unlock();
        std::this_thread::yield();//даём ход другим потокам
    }
}

void run(int portion, int production) {
    gluttony = portion;
    efficiency_factor = production;
    seconds = 0;
    result = running;

    for (int i = 0; i < 3; ++i) {
        dishes[i] = 3000;
        eaten[i] = 0;
        waiting_to_eat[i] = false;
    }

    std::thread first(eat, 0);
    std::thread second(eat, 1);
    std::thread third(eat, 2);
    std::thread worker(cook);
    first.join();
    second.join();
    third.join();
    worker.join();

    std::cout << "gluttony=" << gluttony << ", efficiency_factor=" << efficiency_factor << '\n';
    if (result == fired) {
        std::cout << "Кука уволили\n";
    } else if (result == unpaid) {
        std::cout << "Кук не получил зарплату.\n";
    } else {
        std::cout << "Кук уволился сам!\n";
        std::cout << "Время: " << seconds << " с\n";
    }

    std::cout << '\n';
}

int main() {
    std::cout << std::fixed << std::setprecision(3);
    run(3001, 3);
    run(10001, 30003);
    run(1, 3);
}
