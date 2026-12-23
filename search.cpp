#include "search.h"
#include "validation.h"

#include <cctype>

std::string toLowerText(const std::string &text)
{
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++)
        result[i] = (char)std::tolower((unsigned char)result[i]);
    return result;
}

bool itemMatches(const Item &item, const std::string &searchText)
{
    std::string search = toLowerText(cleanText(searchText));
    if (search.empty())
        return true;                         // nothing typed = show everything

    // The text we search inside: "name category"
    std::string where = toLowerText(item.name) + " " + toLowerText(item.category);

    // Check every word of the search text, one by one
    size_t i = 0;
    while (i < search.size())
    {
        if (search[i] == ' ')
        {
            i++;
            continue;
        }

        std::string word;
        while (i < search.size() && search[i] != ' ')
        {
            word += search[i];
            i++;
        }

        if (where.find(word) == std::string::npos)
            return false;                    // this word was not found
    }

    return true;                             // all words were found
}

std::vector<Item> searchItems(const std::vector<Item> &items, const std::string &searchText)
{
    std::vector<Item> result;
    for (size_t i = 0; i < items.size(); i++)
    {
        if (itemMatches(items[i], searchText))
            result.push_back(items[i]);
    }
    return result;
}
