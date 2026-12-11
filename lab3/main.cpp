#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std;

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
int current_total = 101;
mutex m;

void coin_sharing(const string& name, int& thief_coins, int& companion_coins)
{
    while (true)
    {
        m.lock();

        // Последнюю нечётную монету оставляем покойнику.
        if (coins <= 0 || (coins == 1 && current_total % 2 == 1))
        {
            m.unlock();
            break;
        }

        if (thief_coins > companion_coins)
        {
            m.unlock();
            this_thread::yield();
            continue;
        }

        --coins;
        ++thief_coins;

        cout << name << ": " << thief_coins
             << " " << companion_coins
             << " (осталось: " << coins << ")" << endl;

        m.unlock();
    }
}

void share_case(int total_coins)
{
    coins = total_coins;
    current_total = total_coins;
    Bob_coins = 0;
    Tom_coins = 0;

    thread bob(coin_sharing, "Bob", ref(Bob_coins), ref(Tom_coins));
    thread tom(coin_sharing, "Tom", ref(Tom_coins), ref(Bob_coins));

    bob.join();
    tom.join();

    cout << "Итог для " << total_coins << ": Bob = " << Bob_coins
         << ", Tom = " << Tom_coins
         << ", покойнику = " << coins
         << ", всего = " << Bob_coins + Tom_coins + coins << "\n\n";
}

int main()
{
    cout << "Лабораторная работа №3: 100 и 1 монета\n\n";

    vector<int> examples = {0, 1, 2, 5, 100, 101};

    for (int total : examples)
    {
        share_case(total);
    }

    return 0;
}
