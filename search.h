#ifndef SEARCH_H
#define SEARCH_H

#include <string>
#include <vector>
#include "item.h"

// Converts text to lower case ("Black WALLET" -> "black wallet")
std::string toLowerText(const std::string &text);

// Checks one item against the search text.
// The search text is split into words, and EVERY word must appear
// in the item's name or category (capital letters do not matter).
// Empty search text matches everything.
bool itemMatches(const Item &item, const std::string &searchText);

// Returns only the items that match the search text.
std::vector<Item> searchItems(const std::vector<Item> &items, const std::string &searchText);

#endif // SEARCH_H
