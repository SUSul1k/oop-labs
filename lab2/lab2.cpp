#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Publication {
private:
    string title;
    float price = 0;

public:
    void getdata() {
        cout << "Название: ";
        if (!getline(cin >> ws, title)) {
            throw runtime_error("Не удалось прочитать название.");
        }
        cout << "Цена: ";
        if (!(cin >> price) || price < 0) {
            throw runtime_error("Цена должна быть неотрицательным числом.");
        }
    }

    void putdata() const {
        cout << "Название: " << title << '\n';
        cout << "Цена: " << price << " руб.\n";
    }
};

class sales {
private:
    float amounts[3] = {};

public:
    void getdata() {
        for (int i = 0; i < 3; i++) {
            cout << "Продажи за месяц " << i + 1 << ": ";
            if (!(cin >> amounts[i]) || amounts[i] < 0) {
                throw runtime_error("Продажи должны быть неотрицательными.");
            }
        }
    }

    void putdata() const {
        for (int i = 0; i < 3; i++) {
            cout << "Продажи за месяц " << i + 1 << ": "
                 << amounts[i] << " руб.\n";
        }
    }
};

class book : public Publication, public sales {
private:
    int pages = 0;

public:
    void getdata() {
        Publication::getdata();
        cout << "Количество страниц: ";
        if (!(cin >> pages) || pages <= 0) {
            throw runtime_error("Количество страниц должно быть положительным.");
        }
        sales::getdata();
    }

    void putdata() const {
        Publication::putdata();
        cout << "Количество страниц: " << pages << '\n';
        sales::putdata();
    }
};

class type : public Publication, public sales {
private:
    float minutes = 0;

public:
    void getdata() {
        Publication::getdata();
        cout << "Время записи в минутах: ";
        if (!(cin >> minutes) || minutes <= 0) {
            throw runtime_error("Время записи должно быть положительным.");
        }
        sales::getdata();
    }

    void putdata() const {
        Publication::putdata();
        cout << "Время записи: " << minutes << " мин.\n";
        sales::putdata();
    }
};

int main() {
    try {
        book paperBook;
        type audioBook;

        cout << "Введите данные книги\n";
        paperBook.getdata();
        cout << "\nВведите данные аудиокниги\n";
        audioBook.getdata();

        cout << "\nДанные книги\n";
        paperBook.putdata();
        cout << "\nДанные аудиокниги\n";
        audioBook.putdata();
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
