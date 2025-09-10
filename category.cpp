// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include <sstream>
#include <stdexcept>

#include "category.h"

Category::Category() : ident("Default identifier"), items({}) {}

/// @brief Constructor that initializes a Category object with an identifier
/// @param ident A std::string identifier for a category
Category::Category(const std::string &ident) : ident(ident), items({}) {}

/// @brief Returns the number of items in the category
/// @return An unsigned integer representing the number of items in the category
unsigned int Category::size()
{
    return this->items.size();
}

/// @brief Retrieves the identifier for the category
/// @return A std::string representing the identifier of the category
std::string Category::getIdent()
{
    return this->ident;
}

/// @brief Updates the identifier of the category
/// @param ident A std::string representing the new identifier
void Category::setIdent(const std::string &ident)
{
    this->ident = ident;
}

/// @brief Retrieves all items stored in this category
/// @return A reference to a std::map containing all items in the category
std::map<std::string, std::shared_ptr<Item>> &Category::getItems()
{
    return this->items;
}

/// @brief Creates and adds a new item to the category.
///        If an item with the same identifier exists, it is replaced.
/// @param ident The identifier for the new item.
/// @param description The description of the item.
/// @param amount The amount associated with the item.
/// @param date The date associated with the item.
/// @return A reference to the newly created Item object.
/// @throws std::runtime_error If the item cannot be inserted.
Item &Category::newItem(const std::string &ident, const std::string &description,
                        const double amount, const Date &date)
{
    try
    {
        std::shared_ptr<Item> newItem(new Item(ident, description, amount, date));
        items[ident] = newItem;
        return *newItem;
    }
    catch (const std::exception &ex)
    {
        throw std::runtime_error("Unable to insert new item");
    }
}

/// @brief Adds an item to the category. If an item with the same identifier exists,
///        it updates its properties and merges tags
/// @param item The item to be added
/// @return True if the item was successfully inserted, false if an existing item was updated
bool Category::addItem(Item &item)
{
    auto oldItem = items.find(item.getIdent());

    if (oldItem != items.end())
    {
        oldItem->second->setDescription(item.getDescription());
        oldItem->second->setAmount(item.getAmount());
        oldItem->second->setDate(item.getDate());

        for (auto it = item.getTags().begin(); it != item.getTags().end(); it++)
        {
            if (!oldItem->second->containsTag(*it))
            {
                oldItem->second->addTag(*it);
            }
        }

        return false;
    }
    else
    {
        items.insert({item.getIdent(), std::shared_ptr<Item>(new Item((item)))});
        return true;
    }
}

/// @brief Retrieves an item from the category
/// @param ident The identifier of the item
/// @return A reference to the requested item
/// @throws std::out_of_range If the item does not exist
Item &Category::getItem(const std::string &ident)
{
    auto it = items.find(ident);

    if (it != items.end() && it->second)
    {
        return *it->second;
    }

    throw std::out_of_range("item");
}

/// @brief Computes the sum of all item amounts in the category
/// @return The total sum of item amounts
double Category::getSum() const
{
    double sum = 0.0;

    for (auto it = items.begin(); it != items.end(); it++)
    {
        sum += it->second->getAmount();
    }

    return sum;
}

/// @brief Deletes an item from the category
/// @param ident The identifier of the item to delete
/// @return True if the item was successfully deleted
/// @throws std::out_of_range If the item does not exist
bool Category::deleteItem(const std::string &ident)
{
    auto it = items.find(ident);

    if (it != items.end())
    {
        items.erase(it);
        return true;
    }
    else
    {
        throw std::out_of_range("item");
    }
}

/// @brief Overloaded equality operator for Category objects
/// @param lhs The left-hand side Category object
/// @param rhs The right-hand side Category object
/// @return True if both categories have the same identifier and items
bool operator==(const Category &lhs, const Category &rhs)
{
    return lhs.ident == rhs.ident &&
           lhs.items == rhs.items;
}

/// @brief Converts the category into a JSON string representation
/// @return A JSON-formatted std::string of the category
std::string Category::str()
{
    json j = *this;
    return j.dump();
}

/// @brief Checks if an item exists in the category
/// @param ident The identifier of the item
/// @return True if the item exists, false otherwise
bool Category::containsItem(const std::string ident) const
{
    return items.find(ident) != items.end();
}

/// @brief Serializes the category object into JSON format
/// @param j The JSON object to store the serialized data
/// @param category The category to be serialized
void to_json(json &j, const Category &category)
{
    j = json::object();

    for (auto it = category.items.begin(); it != category.items.end(); it++)
    {
        if (it->second)
        {
            j[it->first] = *it->second;
        }
    }
}

/// @brief Deserializes a JSON object into a Category object
/// @param j The JSON object to parse
/// @param category The category object to populate
void from_json(const json &j, Category &category)
{
    for (const auto &it : j.items())
    {
        category.items.insert({it.key(), std::shared_ptr<Item>(new Item(it.value().get<Item>()))});
        category.items[it.key()]->setIdent(it.key());
    }
}
