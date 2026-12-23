#include "storage.h"

#include <fstream>
#include <cstdio>

// Each record is ONE line in the file, with 8 fields separated by '|' :
// id|name|category|description|location|date|contact|photoPath
static const int FIELD_COUNT = 8;
static const char SEPARATOR = '|';

static std::string getFileName(ItemType type)
{
    switch (type)
    {
    case LostItems:
        return "lost_items.txt";
    case FoundItems:
        return "found_items.txt";
    }
    return "lost_items.txt";            // never reached, keeps the compiler happy
}

std::string getTypeName(ItemType type)
{
    switch (type)
    {
    case LostItems:
        return "lost";
    case FoundItems:
        return "found";
    }
    return "lost";
}

// Turns "12" into the number 12. Returns false if the text is not a valid ID.
static bool parseId(const std::string &text, int &id)
{
    if (text.empty() || text.size() > 9)
        return false;

    int value = 0;
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        value = value * 10 + (text[i] - '0');
    }

    if (value <= 0)
        return false;               // IDs start from 1

    id = value;
    return true;
}

// Turns one line of the file into an Item. Returns false if the line is broken.
static bool lineToItem(const std::string &line, Item &item)
{
    // Split the line at every '|'
    std::vector<std::string> parts;
    std::string part;
    for (size_t i = 0; i < line.size(); i++)
    {
        if (line[i] == SEPARATOR)
        {
            parts.push_back(part);
            part = "";
        }
        else
        {
            part += line[i];
        }
    }
    parts.push_back(part);          // the last field

    if (parts.size() != FIELD_COUNT)
        return false;

    int id = 0;
    if (!parseId(parts[0], id))
        return false;
    if (parts[1].empty())           // a record must have a name
        return false;

    item.id          = id;
    item.name        = parts[1];
    item.category    = parts[2];
    item.description = parts[3];
    item.location    = parts[4];
    item.date        = parts[5];
    item.contact     = parts[6];
    item.photoPath   = parts[7];
    return true;
}

// Turns an Item into one line of text for the file.
static std::string itemToLine(const Item &item)
{
    return std::to_string(item.id) + SEPARATOR
         + item.name        + SEPARATOR
         + item.category    + SEPARATOR
         + item.description + SEPARATOR
         + item.location    + SEPARATOR
         + item.date        + SEPARATOR
         + item.contact     + SEPARATOR
         + item.photoPath;
}

void createDataFilesIfMissing()
{
    ItemType types[2] = { LostItems, FoundItems };

    for (int i = 0; i < 2; i++)
    {
        std::string fileName = getFileName(types[i]);

        std::ifstream check(fileName);
        if (!check.is_open())
        {
            std::ofstream create(fileName);     // creates an empty file
        }
    }
}

std::vector<Item> loadItems(ItemType type)
{
    std::vector<Item> items;

    std::ifstream file(getFileName(type));
    if (!file.is_open())
        return items;                           // no file yet = no records

    std::string line;
    while (std::getline(file, line))
    {
        // Remove a '\r' left at the end of the line (Windows line endings)
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        if (line.empty())
            continue;                           // skip blank lines

        Item item;
        if (!lineToItem(line, item))
            continue;                           // skip broken lines

        // Skip the record if this ID was already used by an earlier record
        bool duplicate = false;
        for (size_t i = 0; i < items.size(); i++)
        {
            if (items[i].id == item.id)
            {
                duplicate = true;
                break;
            }
        }
        if (!duplicate)
            items.push_back(item);
    }

    return items;
}

int getNextId(const std::vector<Item> &items)
{
    int highest = 0;
    for (size_t i = 0; i < items.size(); i++)
    {
        if (items[i].id > highest)
            highest = items[i].id;
    }
    return highest + 1;
}

bool addItem(ItemType type, Item &item)
{
    std::vector<Item> existing = loadItems(type);
    item.id = getNextId(existing);

    std::ofstream file(getFileName(type), std::ios::app);   // app = add at the end
    if (!file.is_open())
        return false;

    file << itemToLine(item) << "\n";
    file.close();

    return !file.fail();
}

bool saveItems(ItemType type, const std::vector<Item> &items)
{
    std::string fileName = getFileName(type);
    std::string tempName = fileName + ".tmp";

    // Step 1: write everything to a temporary file first.
    // If something goes wrong here, the real file is still untouched.
    std::ofstream file(tempName);
    if (!file.is_open())
        return false;

    for (size_t i = 0; i < items.size(); i++)
        file << itemToLine(items[i]) << "\n";

    file.close();
    if (file.fail())
    {
        std::remove(tempName.c_str());
        return false;
    }

    // Step 2: replace the real file with the finished temporary file
    std::remove(fileName.c_str());              // (does nothing harmful if it does not exist)
    if (std::rename(tempName.c_str(), fileName.c_str()) != 0)
        return false;

    return true;
}

bool updateItem(ItemType type, const Item &updated)
{
    std::vector<Item> items = loadItems(type);

    bool found = false;
    for (size_t i = 0; i < items.size(); i++)
    {
        if (items[i].id == updated.id)
        {
            items[i] = updated;        // replace the old record
            found = true;
            break;
        }
    }

    if (!found)
        return false;

    return saveItems(type, items);     // write the whole list back to the file
}
