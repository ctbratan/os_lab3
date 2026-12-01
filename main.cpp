#include "marker.h"

#include <iostream>
#include <limits>
#include <thread>
#include <vector>

using namespace std;

void printArray(const vector<int>& array) {
    cout << "Массив: ";
    for (int value : array) cout << value << ' ';
    cout << '\n';
}

int readPositive(const char* prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) return value;
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите положительное целое число.\n";
    }
}

int main() {
    int size = readPositive("Размер массива: ");
    if (size == 0) return 0;
    int count = readPositive("Количество потоков marker: ");
    if (count == 0) return 0;

    SharedData data;
    data.array.resize(size, 0);
    data.command.resize(count + 1, 0);

    vector<thread> threads(count + 1);
    vector<bool> alive(count + 1, true);
    alive[0] = false;

    for (int i = 1; i <= count; ++i) {
        threads[i] = thread(marker, i, ref(data));
    }

    {
        lock_guard<mutex> lock(data.mutexArray);
        data.started = true;
    }
    data.startSignal.notify_all();

    int remaining = count;
    while (remaining > 0) {
        {
            unique_lock<mutex> lock(data.mutexArray);
            data.mainSignal.wait(lock, [&] {
                return data.waiting == remaining;
            });
            printArray(data.array);
        }

        int number;
        while (true) {
            cout << "Номер потока для завершения: ";
            if (cin >> number && number >= 1 && number <= count && alive[number]) {
                break;
            }
            if (cin.eof()) {
                {
                    lock_guard<mutex> lock(data.mutexArray);
                    for (int i = 1; i <= count; ++i) {
                        if (alive[i]) data.command[i] = 2;
                    }
                }
                data.markerSignal.notify_all();
                for (int i = 1; i <= count; ++i) {
                    if (alive[i]) threads[i].join();
                }
                return 0;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Такого активного потока нет.\n";
        }

        {
            lock_guard<mutex> lock(data.mutexArray);
            data.command[number] = 2;
        }
        data.markerSignal.notify_all();
        threads[number].join();
        alive[number] = false;
        --remaining;

        {
            lock_guard<mutex> lock(data.mutexArray);
            printArray(data.array);
            data.waiting = 0;
            for (int i = 1; i <= count; ++i) {
                if (alive[i]) data.command[i] = 1;
            }
        }
        data.markerSignal.notify_all();
    }
    return 0;
}
