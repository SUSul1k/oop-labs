#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

class Detail;

template<class T>
void add(vector<unique_ptr<Detail>>& storage, const string& name);

class Detail {
protected:
    string name;
    Detail(const string& value) : name(value) {}
    Detail(const Detail&) = default;

    template<class T>
    friend void add(vector<unique_ptr<Detail>>&, const string&);

public:
    virtual void show() const {
        cout << "Деталь: " << name << '\n';
    }
    virtual ~Detail() = default;
};

class Assembly : public Detail {
protected:
    Assembly(const string& value) : Detail(value) {}
    Assembly(const Assembly&) = default;

    template<class T>
    friend void add(vector<unique_ptr<Detail>>&, const string&);

public:
    void show() const override {
        cout << "Сборка: " << name << '\n';
    }
};

template<class T>
void add(vector<unique_ptr<Detail>>& storage, const string& name) {
    storage.push_back(unique_ptr<Detail>(new T(name)));
}

int main() {
    vector<unique_ptr<Detail>> storage;
    add<Detail>(storage, "Болт");
    add<Assembly>(storage, "Двигатель");
    add<Detail>(storage, "Гайка");
    add<Assembly>(storage, "Редуктор");

    for (const auto& object : storage) {
        object->show();
    }
    storage.clear();
    cout << "Хранилище очищено.\n";
    return 0;
}
