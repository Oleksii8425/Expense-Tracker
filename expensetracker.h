// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// The root object that holds all data for 371expenses. This
// class contains Categories, which in turn hold Expense Items,
// which have a description, amount, and date
// -----------------------------------------------------

#ifndef EXPENSETRACKER_H
#define EXPENSETRACKER_H

#include <map>
#include <string>

#include "category.h"
#include "lib_json.hpp"

using json = nlohmann::json;

class ExpenseTracker
{
private:
    std::map<std::string, std::shared_ptr<Category>> categories;

public:
    ExpenseTracker();

    unsigned int size() const;
    Category &newCategory(const std::string &ident);
    bool addCategory(Category &category);
    Category &getCategory(const std::string &ident);
    bool deleteCategory(const std::string &ident);
    double getSum() const;
    void load(const std::string &filename);
    void save(const std::string &filename) const;
    friend bool operator==(const ExpenseTracker &lhs, const ExpenseTracker &rhs);
    std::string str() const;

    void updateCategory(const std::string &oldIdent, const std::string &newIdent);
    bool containsCategory(const std::string &ident);
    friend void to_json(json &j, const ExpenseTracker &et);
    friend void from_json(const json &j, ExpenseTracker &et);
};

#endif // EXPENSETRACKER_H
