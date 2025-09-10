// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include <iomanip>
#include <stdexcept>

#include "item.h"

/// @brief Default constructor that initializes an Item object with default values
Item::Item()
{
    this->tags = {};
    this->ident = "Default identifier";
    this->description = "Default description";
    this->amount = 0.0;
    this->date = {};
}

/// @brief Constructor that initializes an Item object with specified values
/// @param ident The identifier of the item
/// @param description The description of the item
/// @param amount The amount associated with the item
/// @param date The date associated with the item
Item::Item(std::string ident, std::string description, double amount, Date date)
    : ident(ident),
      description(description),
      amount(amount),
      date(date),
      tags({}) {}

/// @brief Returns the identifier of the item
/// @return The identifier as a string
std::string Item::getIdent()
{
    return this->ident;
}

/// @brief Updates the identifier of the item
/// @param ident The new identifier
void Item::setIdent(const std::string &ident)
{
    this->ident = ident;
}

/// @brief Returns the description of the item
/// @return The description as a string
std::string Item::getDescription() const
{
    return this->description;
}

/// @brief Updates the description of the item
/// @param description The new description
void Item::setDescription(const std::string &description)
{
    this->description = description;
}

/// @brief Adds a tag to the item if it does not already exist
/// @param tag The tag to be added
/// @return True if the tag was added, false if it already exists
bool Item::addTag(const std::string &tag)
{
    if (containsTag(tag))
        return false;

    this->tags.push_back(tag);
    return true;
}

/// @brief Removes a tag from the item
/// @param tag The tag to be removed
/// @return True if the tag was removed
/// @throws std::out_of_range if the tag does not exist
bool Item::deleteTag(const std::string &tag)
{
    for (auto it = tags.cbegin(); it != tags.cend(); it++)
    {
        if (*it == tag)
        {
            this->tags.remove(tag);
            return true;
        }
    }

    throw std::out_of_range("tag");
}

/// @brief Returns the number of tags associated with the item
/// @return The number of tags as an unsigned integer
unsigned int Item::numTags() const
{
    return tags.size();
}

/// @brief Returns the amount associated with the item
/// @return The amount as a double
double Item::getAmount() const
{
    return this->amount;
}

/// @brief Updates the amount associated with the item
/// @param amount The new amount
void Item::setAmount(double amount)
{
    this->amount = amount;
}

/// @brief Returns the date associated with the item
/// @return The date as a Date object
Date Item::getDate() const
{
    return this->date;
}

/// @brief Updates the date associated with the item
/// @param date The new date
void Item::setDate(const Date &date)
{
    this->date = date;
}

/// @brief Returns the list of tags associated with the item
/// @return A reference to the list of tags
std::list<std::string> &Item::getTags()
{
    return this->tags;
}

/// @brief Overloaded equality operator to compare two Item objects
/// @param lhs The left-hand side Item object
/// @param rhs The right-hand side Item object
/// @return True if both Item objects are equal, false otherwise
bool operator==(const Item &lhs, const Item &rhs)
{
    return lhs.ident == rhs.ident &&
           lhs.date == rhs.date &&
           lhs.amount == rhs.amount &&
           lhs.description == rhs.description &&
           lhs.tags == rhs.tags;
}

/// @brief Returns the JSON representation of the item
/// @return A string representing the item in JSON format
std::string Item::str() const
{
    json j = *this;
    return j.dump();
}

/// @brief Checks if a tag exists within the item's tags
/// @param tag The tag to check for
/// @return True if the tag exists, false otherwise
bool Item::containsTag(const std::string &tag) const
{
    for (auto it = tags.cbegin(); it != tags.cend(); it++)
    {
        if (*it == tag)
        {
            return true;
        }
    }

    return false;
}

/// @brief Converts an Item object to JSON
/// @param j The JSON object to store the serialized data
/// @param item The item to be serialized
void to_json(json &j, const Item &item)
{
    j = json{
        {"amount", item.amount},
        {"date", item.date},
        {"description", item.description},
        {"tags", item.tags}};
}

/// @brief Deserializes a JSON object into an Item object
/// @param j The JSON object to parse
/// @param category The item object to populate
void from_json(const json &j, Item &item)
{
    j.at("amount").get_to(item.amount);
    j.at("date").get_to(item.date);
    j.at("description").get_to(item.description);
    j.at("tags").get_to(item.tags);
}
