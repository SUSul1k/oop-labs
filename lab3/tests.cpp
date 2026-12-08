#include <cassert>
#include <sstream>
#include <type_traits>

#define main task1Main
#include "task1.cpp"
#undef main
#define main task2Main
#include "task2.cpp"
#undef main

class Tracked : public Derived {
public:
    static int alive;
    Tracked() { alive++; }
    Tracked(const Tracked& other) : Derived(other) { alive++; }
    ~Tracked() override { alive--; }
    unique_ptr<Base> clone() const override {
        return unique_ptr<Base>(new Tracked(*this));
    }
};
int Tracked::alive = 0;

int main() {
    static_assert(!is_constructible<Detail, const string&>::value, "Protected constructor");
    static_assert(!is_constructible<Assembly, const string&>::value, "Protected constructor");
    static_assert(!is_copy_constructible<Detail>::value, "Protected copy constructor");
    static_assert(!is_copy_constructible<Assembly>::value, "Protected copy constructor");
    static_assert(has_virtual_destructor<Detail>::value, "Virtual destructor required");
    static_assert(has_virtual_destructor<Base>::value, "Virtual destructor required");

    vector<unique_ptr<Detail>> parts;
    add<Detail>(parts, "Болт");
    add<Assembly>(parts, "Двигатель");
    assert(parts.size() == 2);
    assert(dynamic_cast<Assembly*>(parts[0].get()) == nullptr);
    assert(dynamic_cast<Assembly*>(parts[1].get()) != nullptr);
    ostringstream output;
    auto* old = cout.rdbuf(output.rdbuf());
    for (const auto& part : parts) { part->show(); }
    cout.rdbuf(old);
    assert(output.str() == "Деталь: Болт\nСборка: Двигатель\n");
    parts.clear();
    assert(parts.empty());

    vector<unique_ptr<Base>> objects;
    {
        Base base;
        Derived derived;
        add(objects, base);
        add(objects, derived);
        assert(objects[0].get() != &base);
        assert(objects[1].get() != &derived);
    }
    assert(dynamic_cast<Derived*>(objects[0].get()) == nullptr);
    assert(dynamic_cast<Derived*>(objects[1].get()) != nullptr);
    output.str("");
    old = cout.rdbuf(output.rdbuf());
    for (const auto& object : objects) { object->show(); }
    cout.rdbuf(old);
    assert(output.str() == "Base: поведение базового класса\nDerived: поведение производного класса\n");
    objects.clear();
    {
        Tracked original;
        add(objects, original);
        assert(Tracked::alive == 2);
    }
    assert(Tracked::alive == 1);
    objects.clear();
    assert(Tracked::alive == 0);
    cout << "Все проверки пройдены.\n";
}
