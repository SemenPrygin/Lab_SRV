#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <thread>

using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

enum Result { running, fired, unpaid, resigned };

std::mutex m;
int dishes[3];
int eaten[3];
bool waiting_to_eat[3];
int gluttony;
int efficiency_factor;
int rounds;
Result result;

void cook() {
    const auto end = Clock::now() + 5s;
    while (true) {
        m.lock();

        if (result == running && Clock::now() >= end) {
            result = resigned;
        }
        if (result != running) {
            m.unlock();
            break;
        }

        if (!waiting_to_eat[0] && !waiting_to_eat[1] && !waiting_to_eat[2]) {
            for (int i = 0; i < 3; ++i) {
                dishes[i] += efficiency_factor / 3;
                waiting_to_eat[i] = eaten[i] <= 10000;
            }
            ++rounds;
        }

        m.unlock();
        std::this_thread::sleep_for(1ms);
    }
}

void eat(int id) {
    while (true) {
        m.lock();

        if (result != running || eaten[id] > 10000) {
            m.unlock();
            break;
        }

        if (waiting_to_eat[id]) {
            int amount = std::min(gluttony, dishes[id]);
            dishes[id] -= amount;
            eaten[id] += amount;
            waiting_to_eat[id] = false;

            if (dishes[id] == 0) {
                result = fired;
            } else if (eaten[0] > 10000 && eaten[1] > 10000 && eaten[2] > 10000) {
                result = unpaid;
            }
        }

        m.unlock();
        std::this_thread::yield();
    }
}

void run(int portion, int production) {
    gluttony = portion;
    efficiency_factor = production;
    rounds = 0;
    result = running;

    for (int i = 0; i < 3; ++i) {
        dishes[i] = 3000;
        eaten[i] = 0;
        waiting_to_eat[i] = false;
    }

    auto start = Clock::now();
    std::thread first(eat, 0);
    std::thread second(eat, 1);
    std::thread third(eat, 2);
    std::thread worker(cook);
    first.join();
    second.join();
    third.join();
    worker.join();
    double seconds = std::chrono::duration<double>(Clock::now() - start).count();

    std::cout << "gluttony=" << gluttony << ", efficiency_factor=" << efficiency_factor << '\n';
    if (result == fired) {
        std::cout << "Кука уволили\n";
    } else if (result == unpaid) {
        std::cout << "Кук не получил зарплату.\n";
    } else {
        std::cout << "Кук уволился сам!\n";
    }

    std::cout << "rounds=" << rounds << ", seconds=" << seconds << '\n';
    for (int i = 0; i < 3; ++i) {
        std::cout << "Diner " << i + 1 << ": dish=" << dishes[i]
                  << " eaten=" << eaten[i] << '\n';
    }
    std::cout << '\n';
}

int main() {
    std::cout << std::fixed << std::setprecision(3);
    run(3001, 3);
    run(10001, 30003);
    run(1, 3);
}
