
/*
Author: Sarah Page
Date Completed: 12/20/2026
*/
#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H

#include <map>
#include <string>

class GroceryTracker {
private:
    std::map<std::string, int> itemFrequencies;
    bool loadItems(const std::string& filename);
    bool createBackup(const std::string& filename) const;
    std::string formatItemName(const std::string& item) const;

public:
    GroceryTracker();
    int searchItem(const std::string& item) const;
    void displayFrequencies() const;
    void displayHistogram() const;
    bool saveBackup() const;
};

#endif
