#ifndef ITEM_H
#define ITEM_H

#include <string>

// One lost or found item.
// The same structure is used for both lost and found records.
struct Item
{
    int id;                   // unique number (assigned when saving - Milestone 3)
    std::string name;         // e.g. "Black leather wallet"
    std::string category;     // e.g. "Wallet"
    std::string description;  // more details about the item
    std::string location;     // where it was lost / found
    std::string date;         // dd/MM/yyyy
    std::string contact;      // phone number or email of the person
    std::string photoPath;    // path of a photo (empty for now - reserved for later)
};

#endif // ITEM_H
