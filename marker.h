#pragma once

#include <condition_variable>
#include <mutex>
#include <vector>

struct SharedData {
    std::vector<int> array;
    std::vector<int> command;
    std::mutex mutexArray;
    std::mutex mutexRandom;
    std::condition_variable startSignal;
    std::condition_variable mainSignal;
    std::condition_variable markerSignal;
    bool started = false;
    int waiting = 0;
};

bool markElement(std::vector<int>& array, int index, int number);
void clearMarks(std::vector<int>& array, int number);
void marker(int number, SharedData& data);
