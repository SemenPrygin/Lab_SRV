#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
int dead_coins = 0;
bool bob_turn = true;
bool verbose = true;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    const bool is_bob = name == "Bob";
    for (;;) {
        {
            std::lock_guard<std::mutex> guard(m);
            // End only after a complete pair. Tom must still take his coin
            // when one remains in an even initial pile.
            if (coins == 0 || (coins == 1 && Bob_coins == Tom_coins)) {
                dead_coins += coins;
                coins = 0;
                return;
            }
            if (bob_turn == is_bob) {
                --coins;
                ++thief_coins;
                bob_turn = !bob_turn;
                if (verbose) std::cout << name << ": own=" << thief_coins
                    << " companion=" << companion_coins << "; Bob=" << Bob_coins
                    << " Tom=" << Tom_coins << " remaining=" << coins << '\n';
            }
        }
        // Scheduling hint, not a synchronization primitive; mutex guards all shared state.
        std::this_thread::yield();
    }
}
bool run(int initial, bool show_steps) {
    coins=initial; Bob_coins=0; Tom_coins=0; dead_coins=0; bob_turn=true; verbose=show_steps;
    std::thread bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));
    bob.join(); tom.join();
    const bool ok = Bob_coins == initial/2 && Tom_coins == initial/2 &&
                    dead_coins == initial%2 && coins == 0 &&
                    Bob_coins + Tom_coins + dead_coins == initial;
    if (show_steps) std::cout << "RESULT initial=" << initial << " Bob=" << Bob_coins
        << " Tom=" << Tom_coins << " dead=" << dead_coins << " remaining=" << coins
        << " total=" << Bob_coins+Tom_coins+dead_coins << " " << (ok?"PASS":"FAIL") << '\n';
    return ok;
}
int main(int argc, char** argv) {
    const std::string arg = argc > 1 ? argv[1] : "101";
    if (arg == "--test") {
        for (int repeat=0; repeat<20; ++repeat)
            for (int n : {0,1,2,5,100,101,3,4,99,102,1000})
                if (!run(n, false)) return 1;
        std::cout << "PASS: 220 runs; equal shares, parity, empty bag, total conserved\n";
        return 0;
    }
    if (arg == "--examples") {
        for (int n : {0,1,2,5,100,101}) if (!run(n, true)) return 1;
        return 0;
    }
    try {
        std::size_t used=0;
        const int n=std::stoi(arg, &used);
        if (n<0 || used!=arg.size() || argc>2) throw std::invalid_argument("coins");
        return run(n,true)?0:1;
    } catch (const std::exception&) {
        std::cerr << "Usage: lab3 [nonnegative int | --examples | --test]\n";
        return 2;
    }
}
