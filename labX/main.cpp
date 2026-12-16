#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <iostream>
#include <latch>
#include <memory>
#include <optional>
#include <thread>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>

constexpr int reader_count = 4;

struct Node {
    int value;
    const Node* next;
};

struct Version {
    int number;
    const Node* head;
};

class VersionedStack {
    static constexpr unsigned slot_count = reader_count + 2;
    using Token = std::uint64_t;

public:
    class Snapshot {
    public:
        ~Snapshot() {
            registration.store(0);
        }

        Snapshot(const Snapshot&) = delete;
        Snapshot& operator=(const Snapshot&) = delete;

        const Version version;

    private:
        friend class VersionedStack;
        Snapshot(Version version, std::atomic<Token>& registration)
            : version(version), registration(registration) {}

        std::atomic<Token>& registration;
    };

    ~VersionedStack() {
        const Node* node = current().head;
        while (node != nullptr) {
            const Node* next = node->next;
            delete node;
            node = next;
        }
    }

    void push(int value) {
        auto node = std::make_unique<Node>(Node{value, current().head});
        publish(node.release());
    }

    std::optional<int> pop() {
        const Version old = current();
        if (old.head == nullptr) {
            return std::nullopt;
        }
        const int value = old.head->value;
        const Node* next = old.head->next;
        retired.emplace_back(old.number + 1, nullptr);
        retired.back().node.reset(old.head);
        publish(next);
        collect();
        return value;
    }

    // У каждого читателя свой id и не более одного живого снимка.
    Snapshot snapshot(int id) {
        auto& registration = readers[id];
        Token token;
        do {
            token = published.load();
            registration.store(token);
        } while (published.load() != token);
        return Snapshot({number(token), heads[slot(token)]}, registration);
    }

    Version current() const {
        const Token token = published.load();
        return {number(token), heads[slot(token)]};
    }

    bool publication_is_lock_free() const {
        return published.is_lock_free();
    }

    int reclaimed() const {
        return freed;
    }

private:
    struct Retired {
        int removed_in;
        std::unique_ptr<const Node> node;
    };

    static unsigned slot(Token token) {
        return static_cast<unsigned>(token % slot_count);
    }

    static int number(Token token) {
        return static_cast<int>(token / slot_count - 1);
    }

    void publish(const Node* head) {
        const Token old = published.load();
        std::array<bool, slot_count> occupied{};
        occupied[slot(old)] = true;
        for (const auto& reader : readers) {
            const Token token = reader.load();
            if (token != 0) {
                occupied[slot(token)] = true;
            }
        }
        unsigned index = 0;
        while (occupied[index]) {
            ++index;
        }
        // Номер и индекс головы публикуются одним атомарным словом.
        heads[index] = head;
        published.store((static_cast<Token>(number(old)) + 2) * slot_count + index);
    }

    void collect() {
        // После публикации поздняя подписка на старый номер не пройдёт перепроверку.
        int oldest = current().number;
        for (const auto& reader : readers) {
            const Token token = reader.load();
            if (token != 0 && number(token) < oldest) {
                oldest = number(token);
            }
        }
        while (!retired.empty() && retired.front().removed_in <= oldest) {
            retired.pop_front();
            ++freed;
        }
    }

    std::array<const Node*, slot_count> heads{};
    // Публикация, регистрация и перепроверка используют общий порядок seq_cst.
    std::atomic<Token> published{slot_count};
    std::array<std::atomic<Token>, reader_count> readers{};
    std::deque<Retired> retired;
    int freed = 0;
};

bool matches(Version version, int number, int top, int count) {
    if (version.number != number) {
        return false;
    }
    const Node* node = version.head;
    for (int i = 0; i < count; ++i) {
        if (node == nullptr || node->value != top - i) {
            return false;
        }
        node = node->next;
    }
    return node == nullptr;
}

bool check_small_cases() {
    VersionedStack stack;
    const bool empty = !stack.pop() && matches(stack.snapshot(0).version, 0, 0, 0);
    stack.push(-2);
    const bool one = matches(stack.snapshot(0).version, 1, -2, 1);
    stack.push(-1);
    stack.push(0);

    bool lifo;
    bool retained;
    {
        const auto saved = stack.snapshot(0);
        lifo = stack.pop() == 0 && stack.pop() == -1 && stack.pop() == -2
            && !stack.pop() && matches(stack.snapshot(1).version, 6, 0, 0);
        retained = stack.reclaimed() == 0 && matches(saved.version, 3, 0, 3);
    }

    stack.push(42);
    bool reclaimed_while_pinned;
    {
        const auto saved = stack.snapshot(0);
        reclaimed_while_pinned = stack.pop() == 42 && stack.reclaimed() == 3
            && matches(saved.version, 7, 42, 1);
    }
    stack.push(43);
    const bool final_cleanup = stack.pop() == 43 && stack.reclaimed() == 5;
    std::cout << "Checks: empty=" << empty << ", one=" << one << ", LIFO=" << lifo
              << ", retained=" << retained << ", reclaimed_while_pinned=" << reclaimed_while_pinned
              << ", cleanup_after_release=" << final_cleanup << '\n';
    return empty && one && lifo && retained && reclaimed_while_pinned && final_cleanup;
}

constexpr int depth = 16;
constexpr int rounds = 10000;
constexpr int final_version = 2 * depth * rounds;

struct ReaderResult {
    int checked = 0;
    int errors = 0;
    int first_error = -1;
    int last_version = 0;
};

void read_versions(std::stop_token stop, VersionedStack& stack, int id,
                   const std::atomic_bool& done, std::latch& first_read,
                   ReaderResult& result) {
    while (!stop.stop_requested()) {
        const bool finished = done.load(std::memory_order_acquire);
        const auto snapshot = stack.snapshot(id);
        const Version& version = snapshot.version;
        if (version.number == result.last_version) {
            if (finished) {
                return;
            }
            continue;
        }

        const int step = version.number % (2 * depth);
        const int count = step <= depth ? step : 2 * depth - step;
        const int base = version.number / (2 * depth) * depth;
        const bool ok = version.number > result.last_version
            && version.number <= final_version
            && matches(version, version.number, base + count - 1, count);
        ++result.checked;
        if (!ok) {
            if (result.errors == 0) {
                result.first_error = version.number;
            }
            ++result.errors;
        }
        if (result.checked == 1) {
            first_read.count_down();
        }
        result.last_version = version.number;
        if (finished || version.number == final_version) {
            return;
        }
    }
}

int main() {
    std::cout << std::boolalpha;
    if (!check_small_cases()) {
        return 1;
    }

    VersionedStack stack;
    std::array<ReaderResult, reader_count> results{};
    std::latch first_read(reader_count);
    std::atomic_bool done{false};
    std::array<std::jthread, reader_count> readers;
    std::cout << "Parameters: writers=1, readers=" << reader_count
              << ", rounds=" << rounds << ", depth=" << depth << '\n';
    std::cout << "Publication atomic is_lock_free(): "
              << stack.publication_is_lock_free() << '\n';
    for (int i = 0; i < reader_count; ++i) {
        readers[i] = std::jthread([&, i](std::stop_token stop) {
            read_versions(stop, stack, i, done, first_read, results[i]);
        });
    }

    const auto start = std::chrono::steady_clock::now();
    stack.push(0);
    first_read.wait(); // Каждый читатель проверяет первую версию до продолжения опыта.

    int writer_errors = 0;
    for (int round = 0; round < rounds; ++round) {
        const int base = round * depth;
        for (int i = round == 0 ? 1 : 0; i < depth; ++i) {
            stack.push(base + i);
        }
        for (int i = depth - 1; i >= 0; --i) {
            if (stack.pop() != base + i) {
                ++writer_errors;
            }
        }
    }
    const Version last = stack.current();
    const int reclaimed_during_work = stack.reclaimed();
    done.store(true, std::memory_order_release);
    for (auto& reader : readers) {
        reader.join();
    }
    const std::chrono::duration<double, std::milli> elapsed =
        std::chrono::steady_clock::now() - start;

    std::cout << "Writer: versions=" << last.number << ", errors=" << writer_errors
              << ", final_empty=" << (last.head == nullptr) << '\n';
    std::cout << "Reclaimed during workload: " << reclaimed_during_work << " nodes\n";
    bool ok = writer_errors == 0 && matches(last, final_version, 0, 0)
        && reclaimed_during_work > 0;
    for (int i = 0; i < reader_count; ++i) {
        const auto& result = results[i];
        std::cout << "Reader " << i + 1 << ": checked=" << result.checked
                  << ", last_version=" << result.last_version << ", errors=" << result.errors;
        if (result.errors != 0) {
            std::cout << ", first_error=" << result.first_error;
        }
        std::cout << '\n';
        ok = ok && result.errors == 0 && result.checked >= 2
            && result.last_version == final_version;
    }
    PROCESS_MEMORY_COUNTERS memory{};
    memory.cb = sizeof(memory);
    if (GetProcessMemoryInfo(GetCurrentProcess(), &memory, sizeof(memory))) {
        std::cout << "Peak working set: " << memory.PeakWorkingSetSize << " bytes\n";
    } else {
        std::cerr << "GetProcessMemoryInfo failed: " << GetLastError() << '\n';
        ok = false;
    }
    std::cout << std::fixed << std::setprecision(3) << "Elapsed: "
              << elapsed.count() << " ms\nResult: " << (ok ? "PASS" : "FAIL") << '\n';
    return ok ? 0 : 1;
}
