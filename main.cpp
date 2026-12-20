/*
Author: Sarah Page
Date Completed: 12/20/2026
Purpose: To create a program that can analyze the text records given and track items based off those records
*/

#include <iostream>
#include <string>
#include "CornerGrocer.h"

using namespace std;

int main() {
    GroceryTracker groceryTracker;

    string menuChoice;
    string searchItem;

    cout << "=================================\n";
    cout << "   Corner Grocer Item Tracking\n";
    cout << "=================================\n";

    // Displays the menu until the user exits the program.
    while (true) {
        cout << "\nPlease select an option:\n";
        cout << "1. Search for an item\n";
        cout << "2. Display item frequencies\n";
        cout << "3. Display item histogram\n";
        cout << "4. Exit program\n";
        cout << "\nEnter your choice: ";

        getline(cin, menuChoice);

        if (menuChoice == "1") {
            cout << "\nEnter the grocery item to search for: ";
            getline(cin, searchItem);

            if (searchItem.empty()) {
                cout << "Please enter a valid item name.\n";
                continue;
            }

            int frequency = groceryTracker.searchItem(searchItem);

            cout << "\n" << searchItem << " were purchased " << frequency << " time(s).\n";
        }
        else if (menuChoice == "2") {
            groceryTracker.displayFrequencies();
        }
        else if (menuChoice == "3") {
            groceryTracker.displayHistogram();
        }
        else if (menuChoice == "4") {
            cout << "\nExiting, thank you for using the Corner Grocer Tracking Program!\n";

            break;
        }
        else {
            // Error for invalid menu selections.
            cout << "\nInvalid selection. Please enter either 1, 2, 3, or 4:\n";
        }
    }

    return 0;
}
