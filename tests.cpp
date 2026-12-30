#include "worker.h"
#include <cassert>
#include <sstream>
#include <stdexcept>
#include <iostream>

template<class F> void rejects(F action) {
    try { action(); } catch (const std::invalid_argument&) { return; }
    assert(false);
}

int main() {
    WORKER a;
    rejects([&]{ a.experience(2026); });
    a.setName("  Орлов А. В. ");
    a.setPosition("Старший преподаватель");
    a.setSalary(110000);
    a.setYear(2021);
    assert(a.surname() == "Орлов");
    assert(a.experience(2026) == 5);
    std::ostringstream out;
    a.display(out);
    assert(out.str() == "Орлов А. В. | Старший преподаватель | 110000 руб. | 2021");
    WORKER b("Ли Д.", "Доцент", 2026);
    assert(b.experience(2026) == 0);
    WORKER c("Иванова П. А.", "Методист", 90000.5, 2019);
    assert(c.experience(2026) == 7);
    rejects([&]{ c.setSalary(-1); });
    rejects([&]{ c.setPosition(" "); });
    rejects([&]{ c.setName(""); });
    rejects([&]{ c.setYear(0); });
    rejects([&]{ c.experience(2018); });
    std::cout << "WORKER tests OK\n";
}
