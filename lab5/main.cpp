#include <chrono>
#include <iostream>
#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

class MyMutex
{
private:
    atomic<bool> busy{false};

public:
    void lock()
    {
        bool expected = false;
        while (!busy.compare_exchange_weak(expected, true,
                                            memory_order_acquire))
        {
            expected = false;
            this_thread::yield();
        }
    }

    void unlock()
    {
        busy.store(false, memory_order_release);
    }
};

struct Scenario
{
    string name;
    int efficiency_factor;
    int gluttony;
    int eating_delay_ms;
    int cooking_delay_ms;
};

struct Kitchen
{
    int dish1 = 3000;
    int dish2 = 3000;
    int dish3 = 3000;
    int eaten[3] = {0, 0, 0};
    bool exploded[3] = {false, false, false};
    bool running = true;
    bool fired = false;
    bool salary = true;
    bool cook_quit = false;
    MyMutex m;
};

void cook(Kitchen& kitchen, const Scenario& scenario)
{
    auto start = Clock::now();

    while (true)
    {
        {
            lock_guard<MyMutex> lock(kitchen.m);
            auto seconds = chrono::duration_cast<chrono::seconds>(Clock::now() - start).count();

            if (!kitchen.running)
            {
                return;
            }

            if (seconds >= 5)
            {
                kitchen.cook_quit = true;
                kitchen.running = false;
                cout << "Кук устал и уволился сам после 5 дней." << endl;
                return;
            }

            kitchen.dish1 += scenario.efficiency_factor;
            kitchen.dish2 += scenario.efficiency_factor;
            kitchen.dish3 += scenario.efficiency_factor;
        }

        this_thread::sleep_for(chrono::milliseconds(scenario.cooking_delay_ms));
    }
}

void fat_man(Kitchen& kitchen, const Scenario& scenario, int number)
{
    while (true)
    {
        unique_lock<MyMutex> lock(kitchen.m);

        if (!kitchen.running)
        {
            return;
        }

        int* dish = number == 0 ? &kitchen.dish1 : (number == 1 ? &kitchen.dish2 : &kitchen.dish3);
        int amount = min(scenario.gluttony, *dish);

        if (amount == 0)
        {
            kitchen.fired = true;
            kitchen.running = false;
            cout << "Кука уволили: у толстяка " << number + 1 << " закончились наггетсы." << endl;
            return;
        }

        *dish -= amount;
        kitchen.eaten[number] += amount;

        if (kitchen.eaten[number] > 10000)
        {
            kitchen.exploded[number] = true;
            cout << "Толстяк " << number + 1 << " самоуничтожился." << endl;

            if (kitchen.exploded[0] && kitchen.exploded[1] && kitchen.exploded[2])
            {
                kitchen.salary = false;
                kitchen.running = false;
                cout << "Все три толстяка лопнули. Кук не получает зарплату." << endl;
            }

            return;
        }

        lock.unlock();
        this_thread::sleep_for(chrono::milliseconds(scenario.eating_delay_ms));
    }
}

void run_scenario(const Scenario& scenario)
{
    Kitchen kitchen;
    cout << "\n=== " << scenario.name << " ===" << endl;
    cout << "efficiency_factor = " << scenario.efficiency_factor
         << ", gluttony = " << scenario.gluttony << endl;

    thread cook_thread(cook, ref(kitchen), ref(scenario));
    thread fat1(fat_man, ref(kitchen), ref(scenario), 0);
    thread fat2(fat_man, ref(kitchen), ref(scenario), 1);
    thread fat3(fat_man, ref(kitchen), ref(scenario), 2);

    cook_thread.join();
    fat1.join();
    fat2.join();
    fat3.join();

    lock_guard<MyMutex> lock(kitchen.m);
    int total_left = kitchen.dish1 + kitchen.dish2 + kitchen.dish3;
    cout << "Съедено: " << kitchen.eaten[0] << ", " << kitchen.eaten[1]
         << ", " << kitchen.eaten[2] << endl;
    cout << "Осталось на тарелках: " << kitchen.dish1 << ", " << kitchen.dish2
         << ", " << kitchen.dish3 << " (всего " << total_left << ")" << endl;

    if (kitchen.fired) cout << "Результат: Кука уволили." << endl;
    else if (!kitchen.salary) cout << "Результат: Кук не получил зарплату." << endl;
    else if (kitchen.cook_quit) cout << "Результат: Кук уволился сам." << endl;
}

int main()
{
    cout << "Лабораторная работа №4: Три толстяка" << endl;

    // 1. Едят быстрее, чем Кук готовит: тарелка заканчивается.
    run_scenario({"1. Кука уволили", 1, 20, 1, 1});

    // 2. Кук готовит быстро, толстяки едят большими порциями: все лопаются.
    run_scenario({"2. Кук не получил зарплату", 1000, 100, 0, 0});

    // 3. Кук успевает готовить, поэтому через 5 секунд увольняется сам.
    run_scenario({"3. Кук уволился сам", 1000, 1, 5, 1});

    return 0;
}
