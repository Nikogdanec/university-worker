#include "worker.h"
#include <iostream>
#include <list>
#include <sstream>
#include <ctime>
#include <climits>
#include <cfloat>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

std::string field(const char* prompt) {
    std::string s;
    for (;;) {
        std::cout << prompt;
        if (!std::getline(std::cin, s)) throw std::runtime_error("Ввод прерван.");
        if (s.find_first_not_of(" \t\r") != std::string::npos) return s;
        std::cout << "Заполните поле.\n";
    }
}

template<class T>
T number(const char* prompt, T low, T high) {
    for (;;) {
        std::istringstream input(field(prompt));
        T value;
        char extra;
        if (input >> value && !(input >> extra) && value >= low && value <= high)
            return value;
        std::cout << "Введите число от " << low << " до " << high << ".\n";
    }
}

int main() try {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    const auto now = std::time(nullptr);
    const auto date = std::localtime(&now);
    if (!date) throw std::runtime_error("Не удалось определить год.");
    const int year = date->tm_year + 1900;
    std::cout << "Сотрудники университета «Синергия». Расчёт на " << year << " год.\n";
    std::list<WORKER> staff;
    int count = number("Количество сотрудников: ", 0, INT_MAX);
    for (int i = 0; i < count; ++i) {
        std::cout << "\nСотрудник № " << i + 1 << '\n';
        auto name = field("Фамилия и инициалы: ");
        auto job = field("Должность: ");
        auto salary = number("Зарплата за месяц до вычета налогов, руб. (дробная часть через точку): ", 0.0, DBL_MAX);
        auto start = number("Год приёма: ", 1, year);
        staff.emplace_back(name, job, salary, start);
    }
    int threshold = number("Порог стажа в годах: ", 0, INT_MAX);
    bool found = false;
    std::cout << "\nСтаж более " << threshold << " лет:\n";
    for (const auto& worker : staff) {
        if (worker.experience(year) > threshold) {
            std::cout << worker.surname() << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "Таких сотрудников нет.\n";
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
