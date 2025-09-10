// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// An Item class contains multiple 'tags' (e.g., a tag might be 'home' and
// another tag could be 'uni'). An Item also has a description (e.g. 'Costa
// Coffee'), a double amount (e.g. 2.55), and date associated with it.
// -----------------------------------------------------

#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <list>

#include "date.h"

#include "lib_json.hpp"

using json = nlohmann::json;

class Item
{
private:
    std::string ident;
    std::string description;
    double amount;
    Date date;
    std::list<std::string> tags;

public:
    Item();
    Item(std::string ident, std::string description, double amount, Date date);

    std::string getIdent();
    void setIdent(const std::string &ident);
    std::string getDescription() const;
    void setDescription(const std::string &description);
    bool addTag(const std::string &tag);
    bool deleteTag(const std::string &tag);
    unsigned int numTags() const;
    double getAmount() const;
    void setAmount(double amount);
    Date getDate() const;
    void setDate(const Date &date);
    std::list<std::string> &getTags();
    void setTags(std::list<std::string> &tags);

    friend bool operator==(const Item &lhs, const Item &rhs);
    std::string str() const;

    bool containsTag(const std::string &tag) const;
    friend void to_json(json &j, const Item &item);
    friend void from_json(const json &j, Item &item);
};

#endif // ITEM_H
