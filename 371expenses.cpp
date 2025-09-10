// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: 2250628
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include <iostream>
#include <sstream>

#include "371expenses.h"
#include "lib_cxxopts.hpp"

/// @brief Runs the application, handling user input and executing actions accordingly
/// @param argc Argument count
/// @param argv Argument array
/// @return Status code (0 for success, 1 for errors)
int App::run(int argc, char *argv[])
{
    auto options = App::cxxoptsSetup();

    auto args = options.parse(argc, argv);

    // Print the help usage if requested
    if (args.count("help"))
    {
        std::cout << options.help() << '\n';
        return 0;
    }

    // Open the database and construct the ExpenseTracker
    const std::string db = args["db"].as<std::string>();

    ExpenseTracker etObj{};
    etObj.load(db);

    // try parsing arguments and exit if there is an exception
    const Action a = parseActionArgument(args);
    int result = 0;
    switch (a)
    {
    case Action::CREATE:
        result = handleCreate(args, etObj);
        break;
    case Action::JSON:
        result = handleJSON(args, etObj);
        break;
    case Action::UPDATE:
        result = handleUpdate(args, etObj);
        break;
    case Action::DELETE:
        result = handleDelete(args, etObj);
        break;
    case Action::SUM:
        result = handleSum(args, etObj);
        break;
    default:
        throw std::runtime_error("unknown action");
    }

    if (result != 1)
        etObj.save(db);

    return result;
}

/// @brief Handles the creation of a new category or item in the expense tracker
/// @param args Parsed command-line arguments
/// @param etObj Reference to the ExpenseTracker object
/// @return int Status code (0 for success, 1 for errors)
int App::handleCreate(cxxopts::ParseResult &args, ExpenseTracker &etObj)
{
    if (!args.count("category") && !args.count("item") &&
        !args.count("amount") && !args.count("description"))
    {
        std::cerr << "Error: missing category, item, amount, description argument(s).\n";
        return 1;
    }

    if (!args.count("category"))
    {
        std::cerr << "Error: missing category argument(s).\n";
        return 1;
    }

    std::string category = args["category"].as<std::string>();

    if (!args.count("item"))
    {
        etObj.newCategory(category);
        return 0;
    }

    std::string item = args["item"].as<std::string>();

    try
    {
        Category &cObj = etObj.getCategory(category);

        if (args.count("amount") && args.count("description"))
        {
            double amount;
            try
            {
                amount = std::stod(args["amount"].as<std::string>());
            }
            catch (const std::invalid_argument &e)
            {
                std::cerr << "Error: invalid amount argument(s).\n";
                return 1;
            }

            std::string description = args["description"].as<std::string>();

            Item iObj(item, description, amount, Date{});

            if (args.count("date"))
            {
                iObj.setDate(Date(args["date"].as<std::string>()));
            }

            cObj.addItem(iObj);
        }

        if (args.count("tag"))
        {
            Item &iObj = cObj.getItem(item);
            std::stringstream ss(args["tag"].as<std::string>());
            std::string tag;
            while (std::getline(ss, tag, ','))
            {
                iObj.addTag(tag);
            }
        }
    }
    catch (const std::out_of_range &e)
    {
        std::cerr << "Error: invalid " << e.what() << " argument(s).\n";
        return 1;
    }

    return 0;
}

/// @brief Handles JSON output for the expense tracker, categories, or items
/// @param args Parsed command-line arguments
/// @param etObj Reference to the ExpenseTracker object
/// @return int Status code (0 for success, 1 for errors)
int App::handleJSON(cxxopts::ParseResult &args, ExpenseTracker &etObj)
{
    if (args.count("category"))
    {
        try
        {
            std::string category = args["category"].as<std::string>();

            if (args.count("item"))
            {
                std::cout << getJSON(etObj, category, args["item"].as<std::string>())
                << '\n';
            }
            else
            {
                std::cout << getJSON(etObj, category) << '\n';
            }
        }
        catch (const std::out_of_range &e)
        {
            std::cerr << "Error: invalid " << e.what() << " argument(s).\n";
            return 1;
        }
    }
    else
    {
        if (args.count("item"))
        {
            std::cerr << "Error: missing category argument(s).\n";;
            return 1;
        }
        else
        {
            std::cout << getJSON(etObj) << '\n';
        }
    }
    return 0;
}

/// @brief Handles the updates of categories and items identifiers
///        and item's amount, date and description
/// @param args Parsed command-line arguments
/// @param etObj Reference to the ExpenseTracker object
/// @return int Status code (0 for success, 1 for errors)
int App::handleUpdate(cxxopts::ParseResult &args, ExpenseTracker &etObj)
{
    if (args.count("category"))
    {
        std::string category = args["category"].as<std::string>();

        if (args.count("item"))
        {
            try
            {
                std::string item = args["item"].as<std::string>();
                Item &iObj = etObj.getCategory(category).getItem(item);

                if (args.count("amount"))
                {
                    iObj.setAmount(std::stod(args["amount"].as<std::string>()));
                }

                if (args.count("date"))
                {
                    iObj.setDate(Date(args["date"].as<std::string>()));
                }

                if (args.count("description"))
                {
                    iObj.setDescription(args["description"].as<std::string>());
                }
            }
            catch (const std::out_of_range &e)
            {
                std::cerr << "Error: invalid " << e.what() << " argument(s).\n";
                return 1;
            }
        }
        // if item argument is absent, update category
        else
        {
            // check if the initial intention was to update the item, but
            // the item argument is missing
            if (args.count("amount") || args.count("date") || args.count("description"))
            {
                std::cerr << "Error: missing item argument(s).\n";
                return 1;
            }

            // check if the argument is passed in correct format
            int delimCount = count_if(category.begin(), category.end(), [](char c)
                                      { return c == ':'; });

            if (delimCount < 1 || delimCount > 1)
                std::cerr << "Error: invalid category argument(s).\n";

            std::stringstream ss(category);
            std::string oldCategory;
            std::string newCategory;

            std::getline(ss, oldCategory, ':');
            std::getline(ss, newCategory);

            try
            {
                if (oldCategory.empty() || newCategory.empty())
                {
                    throw std::invalid_argument("category");
                }

                etObj.updateCategory(oldCategory, newCategory);
            }
            catch (const std::invalid_argument &e)
            {
                std::cerr << "Error: invalid " << e.what() << " argument(s).\n";
                return 1;
            }
        }
    }
    else
    {
        std::cerr << "Error: missing category argument(s).\n";
        return 1;
    }

    return 0;
}

/// @brief Handles deletion of categories, items or tags
/// @param args Parsed command-line arguments
/// @param etObj Reference to the ExpenseTracker object
/// @return int Status code (0 for success, 1 for errors)
int App::handleDelete(cxxopts::ParseResult &args, ExpenseTracker &etObj)
{
    try
    {
        if (args.count("category"))
        {
            Category &cObj = etObj.getCategory(args["category"].as<std::string>());

            if (args.count("item"))
            {
                std::string item = args["item"].as<std::string>();

                if (args.count("tag"))
                {
                    cObj.getItem(item).deleteTag(args["tag"].as<std::string>());
                    return 0;
                }

                cObj.deleteItem(item);
                return 0;
            }

            etObj.deleteCategory(cObj.getIdent());
            return 0;
        }
        else
        {
            std::cerr << "Error: missing category argument(s).\n";;
            return 1;
        }
    }
    catch (const std::out_of_range &e)
    {
        std::cerr << "Error: specified " << e.what() << " does not exist.\n";;
        return 1;
    }
}

/// @brief Handles sum action for the expense tracker or category
/// @param args Parsed command-line arguments
/// @param etObj Reference to the ExpenseTracker object
/// @return int Status code (0 for success, 1 for errors)
int App::handleSum(cxxopts::ParseResult &args, ExpenseTracker &etObj)
{
    if (args.count("category"))
    {
        try
        {
            Category cObj = etObj.getCategory(args["category"].as<std::string>());
            std::cout << cObj.getSum() << '\n';
        }
        catch (const std::out_of_range &e)
        {
            std::cerr << "Error: invalid " << e.what() << " argument(s).\n";
            return 1;
        }
    }
    else
    {
        std::cout << etObj.getSum() << '\n';
    }

    return 0;
}

/// @brief Creates a new cxxopts instance
/// @return Created cxxopts instance
cxxopts::Options App::cxxoptsSetup()
{
    cxxopts::Options cxxopts("371expenses", "Student ID: " + STUDENT_NUMBER + "\n");

    cxxopts.add_options()(
        "db", "Filename of the 371expenses database",
        cxxopts::value<std::string>()->default_value("database.json"))(

        "action",
        "Action to take, can be: 'create', 'json', 'update', 'delete', 'sum'.",
        cxxopts::value<std::string>())(

        "category",
        "Apply action (create, json, update, delete, sum) to a category. If you "
        "want to add a category, set the action argument to 'create' and the "
        "category argument to your chosen category identifier.",
        cxxopts::value<std::string>())(

        "description",
        "Apply action (create, update) to an expense description. If you want to "
        "add an expense item, set the action argument to 'create', the category "
        "argument to your chosen category identifier and the description "
        "argument to the expense description and the amount argument to the "
        "expense amount, and the id argument to the unique expense id.",
        cxxopts::value<std::string>())(

        "amount",
        "Apply action (create, update) to an expense amount. If you want to add "
        "an expense item, set the action argument to 'create', the category "
        "argument to your chosen category identifier and the description "
        "argument to the expense description and the amount argument to the "
        "expense amount, and the id argument to the unique expense id.",
        cxxopts::value<std::string>())(

        "item",
        "Apply action (create, update, json, delete) to an expense item "
        "identified by its id. If you want to update an expense item, set the "
        "action argument to 'update', the id argument to the expense identifier, "
        "the description argument to the updated expense description, and the "
        "amount argument to the updated expense amount.",
        cxxopts::value<std::string>())(

        "date",
        "When creating or updating an expense item, set the date flag to change "
        "the expense item's date to the one specified as an argument (e.g. "
        "'2024-11-23'). If the date argument is ommitted set the expense date "
        "to today's date when creating an expense item, and leave the date "
        "unchanged if omitted when updating an expense item.",
        cxxopts::value<std::string>())(

        "tag",
        "Apply action (create or delete) to a tag.  If you want to add a tag, "
        "set the action argument to 'create', the category argument to your "
        "chosen category identifier, the item argument to your chosen item "
        "identifier, and the tag argument to a single tag 'tag' or comma "
        "seperated list of tags: 'tag1,tag2'). The action update/sum/json are "
        "unsupported here.",
        cxxopts::value<std::string>())(

        "h,help", "Print usage.");

    return cxxopts;
}

/// @brief Parses the action argument and converts it into an Action enum
/// @param args Parsed command-line arguments
/// @return Action Enum value corresponding to the action string
/// @throws std::invalid_argument if the action is unrecognized
App::Action App::parseActionArgument(cxxopts::ParseResult &args)
{
    std::string input = args["action"].as<std::string>();

    // convert all string characters to a lower case
    std::transform(input.begin(), input.end(), input.begin(), ::tolower);

    if (input == "json")
    {
        return Action::JSON;
    }
    else if (input == "sum")
    {
        return Action::SUM;
    }
    else if (input == "update")
    {
        return Action::UPDATE;
    }
    else if (input == "create")
    {
        return Action::CREATE;
    }
    else if (input == "delete")
    {
        return Action::DELETE;
    }
    else
    {
        throw std::invalid_argument("action");
    }
}

/// @brief Retrieves the JSON representation of the entire ExpenseTracker object
/// @param etObj Reference to the ExpenseTracker object
/// @return std::string JSON representation of all expenses
std::string App::getJSON(ExpenseTracker &etObj)
{
    return etObj.str();
}

/// @brief Retrieves the JSON representation of the category
/// @param etObj Reference to the ExpenseTracker object
/// @param c Category identifier
/// @return std::string JSON representation of the category
std::string App::getJSON(ExpenseTracker &etObj, const std::string &c)
{
    Category cObj = etObj.getCategory(c);
    return cObj.str();
}

/// @brief Retrieves the JSON representation of the item
/// @param etObj Reference to the ExpenseTracker object
/// @param c Category identifier
/// @param id Item identifier
/// @return std::string JSON representation of the item
std::string App::getJSON(ExpenseTracker &etObj,
                         const std::string &c,
                         const std::string &id)
{
    Item iObj = etObj.getCategory(c).getItem(id);
    return iObj.str();
}
