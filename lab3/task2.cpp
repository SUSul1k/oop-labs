#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>
#include <vector>

using namespace std;

class Base {
public:
    virtual void show() const {
        cout << "Base: поведение базового класса\n";
    }
    virtual unique_ptr<Base> clone() const {
        return unique_ptr<Base>(new Base(*this));
    }
    virtual ~Base() = default;
};

class Derived : public Base {
public:
    void show() const override {
        cout << "Derived: поведение производного класса\n";
    }
    unique_ptr<Base> clone() const override {
        return unique_ptr<Base>(new Derived(*this));
    }
};

void add(vector<unique_ptr<Base>>& storage, const Base& object) {
    storage.push_back(object.clone());
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    vector<unique_ptr<Base>> storage;

    for (int i = 0; i < 6; i++) {
        if (rand() % 2 == 0) {
            Base object;
            add(storage, object);
        } else {
            Derived object;
            add(storage, object);
        }
    }

    cout << "Объекты в хранилище:\n";
    for (const auto& object : storage) {
        object->show();
    }
    storage.clear();
    cout << "Хранилище очищено.\n";
    return 0;
}
