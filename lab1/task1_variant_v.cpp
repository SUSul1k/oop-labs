#include <iostream>

using namespace std;

int main() {
    short values[10];
    cout << "Введите 10 целых чисел типа short:\n";
    for (int i = 0; i < 10; i++) {
        if (!(cin >> values[i])) {
            cerr << "Ошибка: требуется целое число в диапазоне short.\n";
            return 1;
        }
    }

    cout << "Адрес начала массива: " << values << '\n';
    cout << "Размер short: " << sizeof(short) << " байт\n";

    for (int i = 0; i < 10; i++) {
        cout << "values[" << i << "] = " << values[i]
             << "; адрес: " << &values[i]
             << "; смещение: " << i << " элементов, "
             << i * sizeof(short) << " байт\n";
    }

    cout << "Вывод: элементы расположены подряд. Смещение элемента i "
            "от начала массива равно i * sizeof(short) байт.\n";
    return 0;
}
