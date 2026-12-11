#include <chrono>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

const int repeats = 10'000'000;

unsigned long long factorial(int number)
{
    unsigned long long result = 1;

    for (int i = 2; i <= number; ++i)
    {
        result *= i;
    }

    return result;
}

void doWork(const string& name)
{
    volatile unsigned long long result = 0;

    for (int i = 0; i < repeats; ++i)
    {
        result = factorial(10);
    }

    cout << name << " finished. Result = " << result << '\n';
}

int main()
{
    cout << "Laboratory work 1: Morning exercise\n\n";

    cout << "1.1 Unsigned loop\n";
    string text = "01234";

    // Ошибочный вариант из задания:
    // for (unsigned int i = text.size() - 1; i >= 0; --i)
    // Он не заканчивается, потому что unsigned не может стать отрицательным.

    // Исправленный вариант:
    for (int i = static_cast<int>(text.size()) - 1; i >= 0; --i)
    {
        cout << text[i] << '\n';
    }

    cout << "\n1.2 Factorial\n";
    volatile unsigned long long answer = 0;

    clock_t start = clock();
    for (int i = 0; i < repeats; ++i)
    {
        answer = factorial(10);
    }
    clock_t finish = clock();

    double seconds = static_cast<double>(finish - start) / CLOCKS_PER_SEC;
    cout << "10! = " << answer << '\n';
    cout << "Time for 10 million calculations: " << seconds << " seconds\n";

    cout << "\n1.3 Sequential calls\n";
    auto sequentialStart = chrono::steady_clock::now();
    doWork("First sequential call");
    doWork("Second sequential call");
    auto sequentialFinish = chrono::steady_clock::now();

    chrono::duration<double> sequentialTime = sequentialFinish - sequentialStart;
    cout << "Sequential time: " << sequentialTime.count() << " seconds\n";

    cout << "\nParallel calls\n";
    auto parallelStart = chrono::steady_clock::now();
    thread firstThread(doWork, "First thread");
    thread secondThread(doWork, "Second thread");

    firstThread.join();
    secondThread.join();

    auto parallelFinish = chrono::steady_clock::now();
    chrono::duration<double> parallelTime = parallelFinish - parallelStart;
    cout << "Parallel time: " << parallelTime.count() << " seconds\n";

    cout << "\nThe program has finished.\n";
    return 0;
}
