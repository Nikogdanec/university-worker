#include "worker.h"
#include <cmath>
#include <ostream>
#include <stdexcept>

namespace {
std::string trimmed(const std::string& value) {
    auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) throw std::invalid_argument("Пустое поле");
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}
}

WORKER::WORKER(std::string name, std::string position, int year)
    : WORKER(name, position, 0, year) {}

WORKER::WORKER(std::string name, std::string position, double salary, int year) {
    setName(name);
    setPosition(position);
    setSalary(salary);
    setYear(year);
}

void WORKER::setName(std::string name) { name_ = trimmed(name); }
void WORKER::setPosition(std::string position) { position_ = trimmed(position); }

void WORKER::setSalary(double salary) {
    if (!std::isfinite(salary) || salary < 0) throw std::invalid_argument("Ошибка зарплаты");
    salary_ = salary;
}

void WORKER::setYear(int year) {
    if (year < 1) throw std::invalid_argument("Ошибка года");
    year_ = year;
}

std::string WORKER::surname() const {
    return name_.substr(0, name_.find_first_of(" \t"));
}

int WORKER::experience(int currentYear) const {
    if (!year_ || currentYear < year_) throw std::invalid_argument("Проверьте год приёма");
    return currentYear - year_;
}

void WORKER::display(std::ostream& out) const {
    out << name_ << " | " << position_ << " | " << salary_ << " руб. | " << year_;
}
