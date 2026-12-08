#include <cassert>
#include <cstdlib>
#include <new>
#include <type_traits>

// Считаем блоки, выделенные через обычные new/new[] в проверяемом коде.
long liveBlocks = 0;
void* operator new(std::size_t size) {
    void* p = std::malloc(size == 0 ? 1 : size);
    if (!p) { throw std::bad_alloc(); }
    liveBlocks++;
    return p;
}
void operator delete(void* p) noexcept {
    if (p) { liveBlocks--; std::free(p); }
}
void* operator new[](std::size_t size) { return ::operator new(size); }
void operator delete[](void* p) noexcept { ::operator delete(p); }

#define main demoMain
#include "lab4.cpp"
#undef main

class Tracked : public Person {
public:
    static int alive;
    Tracked() : Person("Проверка") { alive++; }
    ~Tracked() override { alive--; }
};
int Tracked::alive = 0;

int main() {
    static_assert(has_virtual_destructor<Person>::value, "Virtual destructor required");
    demoMain(); // Прогреваем потоки вывода и обработчики исключений.
    const long before = liveBlocks;
    assert(demoMain() == 0);
    assert(liveBlocks == before);

    {
        PointerArray<Person> people;
        for (int index : {-1, 0, 1}) {
            bool caught = false;
            try { people[index]; }
            catch (const out_of_range&) { caught = true; }
            assert(caught);
        }
        people.add(unique_ptr<Person>(new Tracked));
        assert(Tracked::alive == 1 && people.size() == 1);
        assert(dynamic_cast<Tracked*>(people[0]) != nullptr);
        for (int index : {-1, 1, 100}) {
            bool caught = false;
            try { people[index]; }
            catch (const out_of_range&) { caught = true; }
            assert(caught);
        }
        bool caught = false;
        try { people.add(unique_ptr<Person>()); }
        catch (const logic_error&) { caught = true; }
        assert(caught && people.size() == 1);
        PointerArray<Student> students;
        students.add(unique_ptr<Student>(new Student("Тест")));
        assert(students.size() == 1 && students[0] != nullptr);
    }
    assert(Tracked::alive == 0);
    assert(liveBlocks == before);
    cout << "\nВсе проверки пройдены.\n";
    cout << "Неосвобождённых блоков new/new[]: " << liveBlocks - before << '\n';
    return 0;
}
