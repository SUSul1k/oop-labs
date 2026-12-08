#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Person {
protected:
    string name;
public:
    Person(const string& value) : name(value) {}
    virtual void show() const { cout << "Человек: " << name << '\n'; }
    virtual ~Person() = default;
};

class Preschooler : public Person {
public:
    Preschooler(const string& value) : Person(value) {}
    void show() const override { cout << "Дошкольник: " << name << '\n'; }
};

class Schoolchild : public Person {
public:
    Schoolchild(const string& value) : Person(value) {}
    void show() const override { cout << "Школьник: " << name << '\n'; }
};

class Student : public Person {
public:
    Student(const string& value) : Person(value) {}
    void show() const override { cout << "Студент: " << name << '\n'; }
};

class Worker : public Person {
public:
    Worker(const string& value) : Person(value) {}
    void show() const override { cout << "Работающий: " << name << '\n'; }
};

template<class T>
class PointerArray {
private:
    vector<unique_ptr<T>> objects;
public:
    void add(unique_ptr<T> object) {
        if (!object) {
            throw logic_error("Нельзя добавить пустой указатель.");
        }
        objects.push_back(move(object));
    }
    T* operator[](int index) const {
        if (index < 0 || static_cast<size_t>(index) >= objects.size()) {
            throw out_of_range("Индекс находится за границами массива.");
        }
        return objects[index].get();
    }
    size_t size() const { return objects.size(); }
};

int main() {
    PointerArray<Person> people;
    people.add(unique_ptr<Person>(new Preschooler("Миша")));
    people.add(unique_ptr<Person>(new Schoolchild("Анна")));
    people.add(unique_ptr<Person>(new Student("Даниил")));
    people.add(unique_ptr<Person>(new Worker("Иван")));

    cout << "Массив людей:\n";
    for (size_t i = 0; i < people.size(); i++) {
        people[static_cast<int>(i)]->show();
    }

    PointerArray<Student> students;
    students.add(unique_ptr<Student>(new Student("Ольга")));
    cout << "\nМассив студентов:\n";
    students[0]->show();

    try {
        people[4]->show();
    } catch (const out_of_range& error) {
        cout << "\nОшибка индекса: " << error.what() << '\n';
    }

    try {
        people.add(unique_ptr<Person>());
    } catch (const logic_error& error) {
        cout << "Логическая ошибка: " << error.what() << '\n';
    }
    return 0;
}
