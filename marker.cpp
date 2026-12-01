#include "marker.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

using namespace std;

bool markElement(vector<int>& array, int index, int number) {
    if (array[index] != 0) return false;
    this_thread::sleep_for(chrono::milliseconds(5));
    array[index] = number;
    this_thread::sleep_for(chrono::milliseconds(5));
    return true;
}

void clearMarks(vector<int>& array, int number) {
    for (int& value : array) {
        if (value == number) value = 0;
    }
}

void marker(int number, SharedData& data) {
    {
        unique_lock<mutex> lock(data.mutexArray);
        data.startSignal.wait(lock, [&] { return data.started; });
    }

    {
        lock_guard<mutex> lock(data.mutexRandom);
        srand(number);
    }

    int marked = 0;
    while (true) {
        int index;
        {
            lock_guard<mutex> lock(data.mutexRandom);
            index = rand() % data.array.size();
        }

        unique_lock<mutex> lock(data.mutexArray);
        if (markElement(data.array, index, number)) {
            ++marked;
            continue;
        }

        cout << "Поток " << number << ": помечено " << marked
             << ", занят индекс " << index << '\n';
        ++data.waiting;
        data.mainSignal.notify_one();

        data.markerSignal.wait(lock, [&] {
            return data.command[number] != 0;
        });

        if (data.command[number] == 2) {
            clearMarks(data.array, number);
            return;
        }
        data.command[number] = 0;
    }
}
