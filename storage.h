#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>
#include "item.h"

// Which file we are working with
enum ItemType { LostItems, FoundItems };

// Gives the word "lost" or "found" for a type (used in messages).
std::string getTypeName(ItemType type);

// Creates lost_items.txt and found_items.txt if they do not exist yet.
void createDataFilesIfMissing();

// Reads all valid records from the file.
// A missing or empty file simply gives an empty list.
// Broken lines and lines with a bad or duplicate ID are skipped.
std::vector<Item> loadItems(ItemType type);

// Gives the next free ID (highest existing ID + 1, or 1 for an empty list).
int getNextId(const std::vector<Item> &items);

// Gives the item a new unique ID and adds it to the end of the file.
// Returns false if the file could not be written.
bool addItem(ItemType type, Item &item);

// Finds the record with the same ID as 'updated' and replaces it with the new values.
// Returns false if no record has that ID, or if the file could not be written.
bool updateItem(ItemType type, const Item &updated);

// Replaces the whole file with the given list (will be used for updating records).
// Returns false if the file could not be written.
bool saveItems(ItemType type, const std::vector<Item> &items);

#endif // STORAGE_H
