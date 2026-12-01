#include "marker.h"

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> a(5, 0);
    assert(a == vector<int>({0, 0, 0, 0, 0}));
    cout << "Тест 1 пройден: начальные нули\n";

    assert(markElement(a, 2, 1));
    assert(a[2] == 1);
    assert(!markElement(a, 2, 2));
    assert(a[2] == 1);
    cout << "Тест 2 пройден: пометка и занятый элемент\n";

    vector<int> b = {1, 2, 1, 0, 2};
    clearMarks(b, 1);
    assert(b == vector<int>({0, 2, 0, 0, 2}));
    cout << "Тест 3 пройден: очистка меток потока\n";

    return 0;
}
