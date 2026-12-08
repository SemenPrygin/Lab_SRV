#include <functional>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    const bool bob = name == "Bob";

    while (true) {
        m.lock();

        if (coins == 0 || (coins == 1 && Bob_coins == Tom_coins)) {
            m.unlock();
            break;
        }

        bool my_turn = bob ? thief_coins == companion_coins
                           : thief_coins < companion_coins;
        if (my_turn) {
            --coins;
            ++thief_coins;
            std::cout << name << ": Bob=" << Bob_coins
                      << " Tom=" << Tom_coins << " remaining=" << coins << '\n';
        }

        m.unlock();
        std::this_thread::yield();
    }
}

int main() {
    int examples[] = {0, 1, 2, 5, 100, 101};

    for (int initial : examples) {
        coins = initial;
        Bob_coins = 0;
        Tom_coins = 0;
        std::cout << "\nSTART " << initial << '\n';

        std::thread bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
        std::thread tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));
        bob.join();
        tom.join();

        int dead_coins = coins;
        coins = 0;
        std::cout << "RESULT initial=" << initial << " Bob=" << Bob_coins
                  << " Tom=" << Tom_coins << " dead=" << dead_coins
                  << " remaining=" << coins
                  << " total=" << Bob_coins + Tom_coins + dead_coins << '\n';
    }
}
