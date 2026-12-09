#include <chrono>
#include <coroutine>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <thread>

class Task;

struct Promise {
    int current_value = 0;

    Task get_return_object();
    std::suspend_always initial_suspend() noexcept { return {}; }//ждём первого resume
    std::suspend_always final_suspend() noexcept { return {}; }//оставляем кадр до destroy
    void return_void() noexcept {}
    void unhandled_exception() noexcept { std::terminate(); }
    std::suspend_always yield_value(int step) noexcept {
        current_value = step;//запоминаем шаг для вывода
        return {};
    }
};

class Task {
public:
    explicit Task(std::coroutine_handle<Promise> handle) : handle_(handle) {}
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    ~Task() { handle_.destroy(); }//освобождаем кадр корутины

    bool resume() {
        if (handle_.done()) return false;//не возобновляем завершённую корутину
        handle_.resume();
        return !handle_.done();//проверяем, была ли пауза
    }
    int value() const { return handle_.promise().current_value; }
private:
    std::coroutine_handle<Promise> handle_;
};

Task Promise::get_return_object() {
    return Task{std::coroutine_handle<Promise>::from_promise(*this)};//получаем дескриптор корутины
}

namespace std {
template<class... Args>
struct coroutine_traits<::Task, Args...> {
    using promise_type = ::Promise;//назначаем Promise для Task
};
}

Task long_computation(int steps) {
    for (int step = 1; step <= steps; ++step) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield step;//передаём шаг и приостанавливаемся
    }
}

void print_progress(int step, int total) {
    constexpr std::string_view name = "SEMEN ";
    constexpr int width = 50;
    const int filled = width * step / total;//число заполненных позиций
    std::string result;
    for (int i = 0; i < filled; ++i)
        result += name[i % name.size()];//повторяем имя по кругу
    result.append(width - filled, ' ');//дополняем шкалу пробелами
    const double percent = 100.0 * step / total;
    std::cout << '\r' << '[' << result << ']' << ' '//перезаписываем ту же строку
              << std::fixed << std::setprecision(1) << percent << '%' << std::flush;//сразу отправляем вывод в терминал
}

int main() {
    auto number = [](int i) -> Task {
        std::cout << i << '\n';
        co_return;
    }(2606);
    number.resume();
    constexpr int total = 100;
    auto progress = long_computation(total);
    while (progress.resume())//обновляем шкалу после каждой паузы
        print_progress(progress.value(), total);
    std::cout << '\n';
}
