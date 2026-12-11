#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

void Func(const string& name)
{
    long double i = 0;
    const long double step = 1e-9L;
    auto start = chrono::steady_clock::now();

    while (chrono::steady_clock::now() - start < chrono::seconds(1))
    {
        i += step;
    }

    // Здесь mutex специально убран по условию задания.
    cout << name << ": " << setprecision(18) << i << endl;
}

int main()
{
    cout << "Lab 2: What's going on? (without mutex)" << endl;

    thread thread1(Func, "t1");
    thread thread2(Func, "t2");
    thread thread3(Func, "t3");

    thread1.join();
    thread2.join();
    thread3.join();

    return 0;
}
