#include "validation.h"

std::string cleanText(const std::string &text)
{
    std::string result = text;

    // Replace new lines and the '|' character
    for (size_t i = 0; i < result.size(); i++)
    {
        if (result[i] == '\n' || result[i] == '\r')
            result[i] = ' ';
        else if (result[i] == '|')
            result[i] = '/';
    }

    // Remove spaces from the start and the end
    size_t first = result.find_first_not_of(" \t");
    if (first == std::string::npos)
        return "";                       // the text was empty or only spaces
    size_t last = result.find_last_not_of(" \t");

    return result.substr(first, last - first + 1);
}

// Returns true if every character from position 'start' onwards is 0-9
static bool allDigits(const std::string &text, size_t start)
{
    for (size_t i = start; i < text.size(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
    }
    return true;
}

bool isValidPhone(const std::string &text)
{
    // Remove spaces and dashes first
    std::string digits;
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] != ' ' && text[i] != '-')
            digits += text[i];
    }

    // Format 1: 03001234567 (11 digits starting with 03)
    if (digits.size() == 11 && digits.substr(0, 2) == "03")
        return allDigits(digits, 0);

    // Format 2: +923001234567 (+92 then 10 digits starting with 3)
    if (digits.size() == 13 && digits.substr(0, 4) == "+923")
        return allDigits(digits, 1);

    return false;
}

bool isValidEmail(const std::string &text)
{
    // No spaces allowed
    if (text.find(' ') != std::string::npos)
        return false;

    size_t at = text.find('@');
    if (at == std::string::npos || at == 0)
        return false;                    // no '@', or nothing before it
    if (text.find('@', at + 1) != std::string::npos)
        return false;                    // more than one '@'

    // There must be a dot after the '@', with text before and after it
    size_t dot = text.find('.', at + 1);
    if (dot == std::string::npos || dot == at + 1 || dot == text.size() - 1)
        return false;

    return true;
}

bool isValidContact(const std::string &text)
{
    return isValidPhone(text) || isValidEmail(text);
}

std::vector<std::string> getCategories()
{
    std::vector<std::string> categories;
    categories.push_back("Wallet");
    categories.push_back("Phone");
    categories.push_back("ID Card");
    categories.push_back("Keys");
    categories.push_back("Books / Notes");
    categories.push_back("Bag");
    categories.push_back("Electronics");
    categories.push_back("Clothing");
    categories.push_back("Other");
    return categories;
}

std::vector<std::string> findItemProblems(const std::string &name,
                                          bool categoryChosen,
                                          const std::string &description,
                                          const std::string &location,
                                          const std::string &contact)
{
    std::vector<std::string> problems;

    if (name.empty())
        problems.push_back("Item name is required.");
    else if (name.size() < 2)
        problems.push_back("Item name must be at least 2 characters.");

    if (!categoryChosen)
        problems.push_back("Please select a category.");

    if (description.empty())
        problems.push_back("Description is required.");
    else if (description.size() < 10)
        problems.push_back("Description must be at least 10 characters.");
    else if (description.size() > 300)
        problems.push_back("Description must be 300 characters or fewer.");

    if (location.empty())
        problems.push_back("Location is required.");
    else if (location.size() < 3)
        problems.push_back("Location must be at least 3 characters.");

    if (contact.empty())
        problems.push_back("Contact is required.");
    else if (!isValidContact(contact))
        problems.push_back("Contact must be a valid phone number (e.g. 0300-1234567) or email address.");

    return problems;
}
