// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// An Date class that contains the following member variables
// - year
// - month
// - day
// -----------------------------------------------------

#ifndef DATE_H
#define DATE_H

#include <string>

#include "lib_json.hpp"

using json = nlohmann::json;

class Date
{
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;

public:
    Date();
    Date(unsigned int year, unsigned int month, unsigned int day);
    Date(std::string date);

    std::string str();
    void setDate(unsigned int year, unsigned int month, unsigned int day);

    unsigned int getYear();
    unsigned int getMonth();
    unsigned int getDay();

    friend bool operator==(const Date &lhs, const Date &rhs);
    friend bool operator<(const Date &lhs, const Date &rhs);

    bool isLeap(unsigned int year);
    bool isValidDate(unsigned int year, unsigned int month, unsigned int day);

    friend void to_json(json& j, const Date& date);
    friend void from_json(const json& j, Date& date);
};

#endif // DATE_H
