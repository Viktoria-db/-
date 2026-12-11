#include <chrono>
#include <coroutine>
#include <exception>
#include <iostream>
#include <string>
#include <thread>

struct Promise;
struct Task {
    using promise_type = Promise;
    std::coroutine_handle<Promise> handle;
    explicit Task(std::coroutine_handle<Promise> h) : handle(h) {}
    Task(const Task&) = delete;
    ~Task() { handle.destroy(); }
};

struct Promise {
    int value = 0;
    Task get_return_object() {
        return Task(std::coroutine_handle<Promise>::from_promise(*this));
    }
    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
    std::suspend_always yield_value(int step) {
        value = step;
        return {};
    }
};

Task progress() {
    for (int step = 1; step <= 100; ++step) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield step;
    }
}

int main(int argc, char** argv) {
    std::string name = argc > 1 ? argv[1] : "VIKTORIA";
    if (name.empty()) name = "VIKTORIA";

    auto number = [](int n) -> Task {
        std::cout << n << '\n';
        co_return;
    }(1704);
    number.handle.resume();

    auto bar = progress();
    while (!bar.handle.done()) {
        bar.handle.resume();
        if (bar.handle.done()) break;

        int percent = bar.handle.promise().value;
        std::cout << "\r[";
        for (int i = 0; i < 50; ++i) {
            std::cout << (i < percent / 2 ? name[i % name.size()] : ' ');
        }
        std::cout << "] " << percent << '%' << std::flush;
    }
    std::cout << '\n';
}
