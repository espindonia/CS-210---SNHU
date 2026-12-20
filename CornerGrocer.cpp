/*
Author: Sarah Page
Date Completed: 12/20/2026
*/

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <iomanip>
#include "CornerGrocer.h"

using namespace std;

// Load the records file and creates the backup automatically, throws an error if it can't create or load the files.
GroceryTracker::GroceryTracker() {
    if (loadItems("CS210_Project_Three_Input_File.txt")) {
        if (saveBackup()) {
            cout << "Backup file created successfully.\n";
        }
        else {
            cerr << "Error: Could not create file.\n";
        }
    }
    else {
        cerr << "Error: Grocery records could not be loaded.\n";
    }
}

// Reads the input file and counts each grocery item.
bool GroceryTracker::loadItems(const string& filename) {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cerr << "Error: Unable to open " << filename << ".\n";
        return false;
    }

    string item;

    while (inputFile >> item) {
        // Converts item names to lowercase to make counting case-insensitive.
        transform(item.begin(), item.end(), item.begin(),
            [](unsigned char character) {
                return static_cast<char>(tolower(character));
            });

        itemFrequencies[item]++;
    }

    if (inputFile.bad()) {
        cerr << "Error: Problem reading the input file.\n";
        return false;
    }

    inputFile.close();
    return true;
}

// Capitalizes the first letter of an item so the display looks nicer.
string GroceryTracker::formatItemName(const string& item) const {
    if (item.empty()) {
        return item;
    }

    string capitalisedItem = item;

    capitalisedItem[0] = static_cast<char>(
        toupper(static_cast<unsigned char>(capitalisedItem[0]))
        );

    return capitalisedItem;
}

// Searches for a grocery item and returns its frequency.
int GroceryTracker::searchItem(const string& item) const {
    string searchName = item;

    transform(searchName.begin(), searchName.end(),
        searchName.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });

    auto result = itemFrequencies.find(searchName);

    if (result != itemFrequencies.end()) {
        return result->second;
    }

    return 0;
}

// Displays all grocery items and their frequencies.
void GroceryTracker::displayFrequencies() const {
    cout << "\nGrocery Item Frequencies\n";
    cout << "------------------------\n";

    for (const auto& entry : itemFrequencies) {
        cout << left << setw(15)
            << formatItemName(entry.first)
            << entry.second << '\n';
    }
}

// Displays a histogram using asterisks.
void GroceryTracker::displayHistogram() const {
    cout << "\nGrocery Item Histogram\n";
    cout << "----------------------\n";

    for (const auto& entry : itemFrequencies) {
        cout << left << setw(15)
            << formatItemName(entry.first);

        for (int count = 0; count < entry.second; count++) {
            cout << '*';
        }

        cout << '\n';
    }
}

// Writes grocery frequencies to a new file (frequency.dat).
bool GroceryTracker::createBackup(const string& filename) const {
    ofstream outputFile(filename);

    if (!outputFile.is_open()) {
        return false;
    }

    for (const auto& entry : itemFrequencies) {
        outputFile << formatItemName(entry.first) << ' ' << entry.second << '\n';
    }

    outputFile.close();

    return !outputFile.fail();
}

// Saves/creates the backup file.
bool GroceryTracker::saveBackup() const {
    return createBackup("frequency.dat");
}
