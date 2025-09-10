// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

#include "date.h"

/// @brief Default constructor that initializes the Date object to today's date
Date::Date()
{
    std::time_t t = std::time(nullptr);
    std::tm *now = std::localtime(&t);
    day = (unsigned int)now->tm_mday;
    month = (unsigned int)now->tm_mon + 0;
    year = (unsigned int)now->tm_year + 1900;
}

/// @brief Constructor that initializes the Date object with specified year, month, and day
/// @param year The year component of the date
/// @param month The month component of the date
/// @param day The day component of the date
/// @throws std::invalid_argument if the date is not valid.
Date::Date(unsigned int year, unsigned int month, unsigned int day)
{
    if (day > 31 || month > 12)
        throw std::invalid_argument("date");

    this->day = day;
    this->month = month;
    this->year = year;
}

/// @brief Constructor that initializes the Date object using a string in "YYYY-MM-DD" format
/// @param date A string representing the date
/// @throws std::invalid_argument if the date format is incorrect
Date::Date(std::string date)
{
    if (date.length() == 0)
        throw std::invalid_argument("date");

    int delimCount = count_if(date.begin(), date.end(), [](char c)
                              { return c == '-'; });

    if (delimCount < 2 || delimCount > 2)
        throw std::invalid_argument("date");

    std::stringstream ss(date);
    std::string year;
    std::string month;
    std::string day;

    std::getline(ss, year, '-');
    std::getline(ss, month, '-');
    std::getline(ss, day);

    setDate(std::stoi(year.c_str()), std::stoi(month.c_str()), std::stoi(day.c_str()));
}

/// @brief Returns a string representation of the Date object in "YYYY-MM-DD" format
/// @return A string representing the date
std::string Date::str()
{
    json j = *this;
    return j.dump();
}

/// @brief Sets the Date object using the given year, month, and day values
/// @param year The year component of the date
/// @param month The month component of the date
/// @param day The day component of the date
/// @throws std::invalid_argument if the date is not valid
void Date::setDate(unsigned int year, unsigned int month, unsigned int day)
{
    if (isValidDate(year, month, day))
    {
        this->year = year;
        this->month = month;
        this->day = day;
    }
    else
    {
        throw std::invalid_argument("date");
    }
}

/// @brief Returns the year component of the date
/// @return The year as an unsigned integer
unsigned int Date::getYear()
{
    return this->year;
}

/// @brief Returns the month component of the date
/// @return The month as an unsigned integer
unsigned int Date::getMonth()
{
    return this->month;
}

/// @brief Returns the day component of the date
/// @return The day as an unsigned integer
unsigned int Date::getDay()
{
    return this->day;
}

/// @brief Overloaded equality operator to compare two Date objects
/// @param lhs The left-hand side Date object
/// @param rhs The right-hand side Date object
/// @return True if both Date objects are equal, false otherwise
bool operator==(const Date &lhs, const Date &rhs)
{
    return lhs.year == rhs.year && lhs.month == rhs.month && lhs.day == rhs.day;
}

/// @brief Overloaded less-than operator to compare two Date objects chronologically
/// @param lhs The left-hand side Date object
/// @param rhs The right-hand side Date object
/// @return True if lhs is earlier than rhs, false otherwise
bool operator<(const Date &lhs, const Date &rhs)
{
    return lhs.year < rhs.year ||
           (lhs.year == rhs.year && lhs.month < rhs.month) ||
           (lhs.year == rhs.year && lhs.month == rhs.month && lhs.day < rhs.day);
}

/// @brief Checks if the given year is a leap year
/// @param year The year to check
/// @return True if the year is a leap year, false otherwise
bool Date::isLeap(unsigned int year)
{
    return (((year % 4 == 0) &&
             (year % 100 != 0)) ||
            (year % 400 == 0));
}

/// @brief Checks if the given date is valid
/// @param year The year component of the date
/// @param month The month component of the date
/// @param day The day component of the date
/// @return True if the date is valid, false otherwise
bool Date::isValidDate(unsigned int year, unsigned int month, unsigned int day)
{
    if (year < 0)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;

    if (month == 2)
    {
        if (isLeap(year))
            return (day <= 29);
        else
            return (day <= 28);
    }

    if (month == 4 || month == 6 ||
        month == 9 || month == 11)
        return (day <= 30);

    return true;
}

/// @brief Serializes the date object into JSON format
/// @param j The JSON object to store the serialized data
/// @param date The date to be serialized
void to_json(json &j, const Date &date)
{
    std::ostringstream oss;
    oss << date.year << "-"
        << (date.month < 10 ? "0" : "") << date.month << "-"
        << (date.day < 10 ? "0" : "") << date.day;
    j = oss.str();
}

/// @brief Deserializes a JSON object into a Date object
/// @param j The JSON object to parse
/// @param date The date object to populate
void from_json(const json &j, Date &date)
{
    std::string dateStr = j.template get<std::string>();
    std::sscanf(dateStr.c_str(), "%u-%u-%u", &date.year, &date.month, &date.day);
}
