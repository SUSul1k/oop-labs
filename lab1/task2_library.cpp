#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Book {
private:
    string author;
    string title;
    int type; // 1 — художественная, 2 — техническая.

public:
    Book(string a, string t, int bookType) {
        if (a.find_first_not_of(" \t\r\n\f\v") == string::npos ||
            t.find_first_not_of(" \t\r\n\f\v") == string::npos) {
            throw invalid_argument("Автор и название не должны быть пустыми.");
        }
        if (bookType != 1 && bookType != 2) {
            throw invalid_argument("Тип книги должен быть 1 или 2.");
        }
        author = a;
        title = t;
        type = bookType;
    }

    int getType() const {
        return type;
    }
};

void printCountsWithSwitch(const Book library[], int size) {
    int fiction = 0;
    int technical = 0;

    for (int i = 0; i < size; i++) {
        switch (library[i].getType()) {
            case 1:
                fiction++;
                break;
            case 2:
                technical++;
                break;
        }
    }

    cout << "Художественных книг: " << fiction << '\n';
    cout << "Технических книг: " << technical << '\n';
}

void printCountsWithoutSwitch(const Book library[], int size) {
    int fiction = 0;
    int technical = 0;

    for (int i = 0; i < size; i++) {
        if (library[i].getType() == 1) {
            fiction++;
        } else {
            technical++;
        }
    }

    cout << "Художественных книг: " << fiction << '\n';
    cout << "Технических книг: " << technical << '\n';
}

int main() {
    try {
        Book library[5] = {
            Book("Александр Пушкин", "Капитанская дочка", 1),
            Book("Лев Толстой", "Война и мир", 1),
            Book("Антон Чехов", "Рассказы", 1),
            Book("Бьёрн Страуструп", "Язык программирования C++", 2),
            Book("Роберт Мартин", "Чистый код", 2)
        };

        cout << "Подсчёт со switch:\n";
        printCountsWithSwitch(library, 5);
        cout << "\nПодсчёт без switch:\n";
        printCountsWithoutSwitch(library, 5);
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
