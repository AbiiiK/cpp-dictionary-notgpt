/*
Dictionary.cpp
Written by: Abinayan Krishnamoorthy
Created on: 14/05/2025

* This file defines the core behavior of the Dictionary class,
  including loading words from a file, searching for words, 
  displaying random entries, and interacting with users through a menu.
*/


#include "Dictionary.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

/*
* Constructor
* Seeds the random number generator using the current time.
* This ensures different results from rand() across runs. 
*/
Dictionary::Dictionary() {
    srand(time(0));
}

/**
* Loads dictionary entries from a text file.
* Reads word data in sets of three lines: word, type, and definition.
* Adds each entry as a Word object to the internal list.
* @param filename The name of the dictionary file (default provided).
* @return true if loading was successful, false if file not found.
*/
bool Dictionary::loadDictionary(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cout << "Error: Dictionary file not found!\n";
        return false;
    }

    string line;
    Word currentWord;
    int lineCount = 0;

    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t semicolonPos = line.find(';');
        string content = line.substr(0, semicolonPos);

        if (lineCount % 3 == 0) currentWord.setName(content);
        else if (lineCount % 3 == 1) currentWord.setType(content);
        else {
            currentWord.setDefinition(content);
            words.push_back(currentWord);
        }
        lineCount++;
    }
    cout << "Dictionary loaded successfully!\n";
    return true;
}
/*
* Prompts user to enter a word and searches for it in the dictionary.
The search is case-insensitive: 
 -If a matching word is found in the dictionary, it its full definition is displayed.
 -Otherwise, the user is notified that the word was not found.
*/
void Dictionary::searchWord() const {
    if (words.empty()) {
        cout << "Error: Dictionary empty!\n";
        return;
    }

    string userInput;
    cout << "Enter word: ";
    cin >> userInput;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    convertToLowercase(userInput);
    bool found = false;

    for (const Word& word : words) {
        string dictWord = word.getName();
        convertToLowercase(dictWord);
        if (dictWord == userInput) {
            word.printDefinition();
            found = true;
            break;
        }
    }

    if (!found) cout << "Word not found!\n";
}
/**
*Displays a random word from the dictionary:
 Selects and prints a random Word object from the internal list.
*/
void Dictionary::displayRandomWord() const {
    if (words.empty()) {
        cout << "Error: Dictionary empty!\n";
        return;
    }

    int randomIndex = rand() / (RAND_MAX / words.size() + 1);
    words[randomIndex].printDefinition();
}

/**
* Displays the interactive menu for dictionary operations.
* Allows the user to load the dictionary, search for a word, display a random word, or exit the application.
*/
void Dictionary::showMenu() {
    string choice;
    while (true) {
        cout << "\nDictionary Menu:\n"
            << "1. Load Dictionary\n"
            << "2. Search Word\n"
            << "3. Random Word\n"
            << "4. Exit\n"
            << "Choose option: ";
        getline(cin, choice);

        if (choice == "1") loadDictionary();
        else if (choice == "2") searchWord();
        else if (choice == "3") displayRandomWord();
        else if (choice == "4") break;
        else cout << "Invalid choice!\n";
    }
}

/**
* Returns a constant reference to the internal word list.
* This allows external classes to access the list of Word objects without modifying the original data.
* @return A const reference to the vector of Word entries.
*/
const vector<Word>& Dictionary::getWords() const { return words; }

/**
* Checks if the dictionary is currently empty.
* Useful before performing operations like search or random display.
* @return true if there are no words loaded, false otherwise.
*/
bool Dictionary::isEmpty() const { return words.empty(); }

/**
* @brief Converts the given string to lowercase in place.
* This is used to perform case-insensitive comparisons when searching for words in the dictionary.
* @param text The string to convert (modified directly).
*/
void Dictionary::convertToLowercase(string& text) const 
{   transform(text.begin(), text.end(), text.begin(), ::tolower);   }