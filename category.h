// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// A Category contains one or more Expense Items, each with
// their own identifier ('ident').
// -----------------------------------------------------

#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>
#include <map>
#include <memory>

#include "date.h"
#include "item.h"
#include "lib_json.hpp"

using json = nlohmann::json;

class Category
{
private:
    std::string ident;
    std::map<std::string, std::shared_ptr<Item>> items;

public:
    Category();
    Category(const std::string &ident);

    unsigned int size();
    std::string getIdent();
    void setIdent(const std::string &ident);
    std::map<std::string, std::shared_ptr<Item>> &getItems();
    Item &newItem(const std::string &ident, const std::string &description,
                  const double amount, const Date &date);
    bool addItem(Item &item);
    Item &getItem(const std::string &ident);
    double getSum() const;
    bool deleteItem(const std::string &ident);

    friend bool operator==(const Category &lhs, const Category &rhs);
    std::string str();

    bool containsItem(const std::string ident) const;
    friend void to_json(json &j, const Category &category);
    friend void from_json(const json &j, Category &category);
};

#endif // CATEGORY_H
