#pragma once
#include <string>
#include <iosfwd>

class WORKER {
    std::string name_, position_;
    double salary_ = 0;
    int year_ = 0;
public:
    WORKER() = default;
    WORKER(std::string name, std::string position, int year);
    WORKER(std::string name, std::string position, double salary, int year);
    ~WORKER() = default;

    void setName(std::string name);
    void setPosition(std::string position);
    void setSalary(double salary);
    void setYear(int year);
    std::string surname() const;
    int experience(int currentYear) const;
    void display(std::ostream& out) const;
};
