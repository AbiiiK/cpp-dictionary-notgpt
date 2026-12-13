/*
Dictionary.h 
Written by: Abinayan Krishnamoorthy
Created on: 14/05/2025

Header file for the Dictionary class

Defines the Dictionary class used for managing and interacing with a collecion of Word objects.
Provides functionality to :
- Load Dictionary entries from a file,
- Search for a specific word,
- Display a random word,
- Interact with the user through a simple menu.
*/


#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "Word.h"
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

/*
Dictionary Class - Manages a collection of Word objects.
- The Dictionary class provides basic functionality for a dictionaryapplication,
 including loading words from a file, searching for words, and displaying random entries. 
- It also includes a virtual menu method that can be extended by derived classes.
*/

class Dictionary {
protected:
    vector<Word> words;

    void convertToLowercase(string& text) const;

public:
    Dictionary();
    bool loadDictionary(const string& filename = "dictionary.txt");
    void searchWord() const;
    void displayRandomWord() const;
    virtual void showMenu();

    const vector<Word>& getWords() const;
    bool isEmpty() const;
};

#endif