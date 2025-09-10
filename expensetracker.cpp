// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "category.h"
#include "expensetracker.h"
#include "lib_json.hpp"

using json = nlohmann::json;

/// @brief Default constructor that initializes an empty ExpenseTracker
ExpenseTracker::ExpenseTracker() : categories({}) {}

/// @brief Gets the number of categories stored in the ExpenseTracker
/// @return The number of categories
unsigned int ExpenseTracker::size() const
{
    return categories.size();
}

/// @brief Creates a new category and adds it to others or retrieves
///        an existing one
/// @param ident The identifier of the category
/// @return Reference to the Category object
/// @throws std::runtime_error If the category cannot be inserte
Category &ExpenseTracker::newCategory(const std::string &ident)
{
    try
    {
        auto it = categories.find(ident);
        if (it != categories.end())
        {
            return *it->second;
        }

        std::shared_ptr<Category> newCategory(new Category(ident));
        categories.insert({newCategory->getIdent(), newCategory});
        return *newCategory;
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error("Unable to insert new category ");
    }
}

/// @brief Adds a new category to the tracker. Merges if a category
///        with the same identifier exists
/// @param category The category to be added
/// @return True if the category was inserted, false if merged
bool ExpenseTracker::addCategory(Category &category)
{
    auto oldCategory = categories.find(category.getIdent());

    if (oldCategory != categories.end())
    {
        for (auto it = category.getItems().begin(); it != category.getItems().end(); it++)
        {
            if (!oldCategory->second->containsItem(it->second->getIdent()))
            {
                oldCategory->second->addItem(*it->second);
            }
        }

        return false;
    }
    else
    {
        categories.insert({category.getIdent(),
                           std::shared_ptr<Category>(new Category(category))});
        return true;
    }
}

/// @brief Retrieves a category by its identifier
/// @param ident The category identifier
/// @return Reference to the Category object
/// @throws std::out_of_range If the category does not exist
Category &ExpenseTracker::getCategory(const std::string &ident)
{
    auto it = categories.find(ident);

    if (categories.size() == 0 || it == categories.end())
        throw std::out_of_range("category");
    else
        return *it->second;
}

/// @brief Deletes a category by its identifier
/// @param ident The category identifier
/// @return True if the category was deleted
/// @throws std::out_of_range If the category does not exist
bool ExpenseTracker::deleteCategory(const std::string &ident)
{
    int result = categories.erase(ident);

    if (result == 0)
        throw std::out_of_range("catgeory");
    else
        return true;
}

/// @brief Calculates the total sum of all category expenses
/// @return The total sum of all category expenses
double ExpenseTracker::getSum() const
{
    double sum = 0.0;

    for (auto it = categories.begin(); it != categories.end(); it++)
    {
        sum += it->second->getSum();
    }

    return sum;
}

/// @brief Loads expense tracker data from a JSON file
/// @param filename The file to load from
/// @throws std::runtime_error If the file cannot be opened
void ExpenseTracker::load(const std::string &filename)
{
    std::ifstream file(filename);

    if (!file)
    {
        throw std::runtime_error("Could not open the file!");
    }

    Item i{};
    json j = i;

    file >> j;
    file.close();

    from_json(j, *this);
}

/// @brief Saves expense tracker data to a JSON file
/// @param filename The file to save to
/// @throws std::runtime_error If the file cannot be created
void ExpenseTracker::save(const std::string &filename) const
{
    std::ofstream file(filename);

    if (!file)
    {
        throw std::runtime_error("Could not create the file!");
    }

    json j = *this;
    file << j.dump();

    file.close();
}

/// @brief Overloaded equality operator to compare two ExpenseTracker objects
/// @param lhs The left-hand side ExpenseTracker object
/// @param rhs The right-hand side ExpenseTracker object
/// @return True if both objects contain identical data, false otherwise
bool operator==(const ExpenseTracker &lhs, const ExpenseTracker &rhs)
{
    return lhs.categories.size() == rhs.categories.size() &&
           std::equal(lhs.categories.begin(), lhs.categories.end(),
                      rhs.categories.begin());
}

/// @brief Returns a JSON representation of the ExpenseTracker object as a string
/// @return JSON formatted string
std::string ExpenseTracker::str() const
{
    json j = *this;
    return j.dump();
}

/// @brief Updates the identifier of an existing category
/// @param oldIdent The current identifier
/// @param newIdent The new identifier
/// @throws std::invalid_argument if the category does not exist
void ExpenseTracker::updateCategory(const std::string &oldIdent, const std::string &newIdent)
{
    auto it = categories.find(oldIdent);

    if (it != categories.end())
    {
        std::shared_ptr<Category> newCategory = std::move(it->second);
        newCategory->setIdent(newIdent);
        categories.erase(it);
        categories[newIdent] = newCategory;
    }
    else
    {
        throw std::invalid_argument("category");
    }
}

/// @brief Checks whether a category exists
/// @param ident The category identifier
/// @return True if the category exists, false otherwise
bool ExpenseTracker::containsCategory(const std::string &ident)
{
    return categories.find(ident) != categories.end();
}

/// @brief Serializes the ExpenseTracker object into JSON format
/// @param j The JSON object to store the serialized data
/// @param et The expense tracker to be serialized
void to_json(json &j, const ExpenseTracker &et)
{
    j = json::object();

    for (auto it = et.categories.begin(); it != et.categories.end(); it++)
    {
        if (it->second)
        {
            j[it->first] = *it->second;
        }
    }
}

/// @brief Deserializes a JSON object into a ExpenseTracker object
/// @param j The JSON object to parse
/// @param et The ExpenseTracker object to populate
void from_json(const json &j, ExpenseTracker &et)
{
    for (const auto &it : j.items())
    {
        et.categories.insert({it.key(),
                              std::shared_ptr<Category>(new Category(it.value().get<Category>()))});
        et.categories[it.key()]->setIdent(it.key());
    }
}
