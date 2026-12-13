/*
Improved Dictionary.cpp
Written by: Abinayan Krishnamoorthy
Created on: 16/05/2025

This file implements the ImprovedDictionary class, which extends the basic Dictionary with advanced features.
Iintegrates the NotGPT system to generate pseudo-English text based on character probabilities learned from the dictionary entries.
*/

#include "ImprovedDictionary.h"

//Constructor initalizes dictionaryLoaded to fasle
//This prevents NotGPT from running unless the dictionary is loaded
ImprovedDictionary::ImprovedDictionary() : dictionaryLoaded(false){}

/*
* Displays the enhanced dictionary menu and handles user choices
* Adds an extra notGPT option that generates pseudo-English text
*/
void ImprovedDictionary::showMenu() {
	string choice;
	while (true) {
		cout << "\nEnhanced Dictionary Menu:\n";
		cout << "1. Load Dictionary:\n";
		cout << "2. Search Word\n";
		cout << "3. Random Word\n";
		cout << "4. Predict Next Letters (Enter 2 Letters)\n";
		cout << "5. NotGPT Generate Text\n";
		cout << "6. Exit\n";
		cout << "Choose OPtion: ";

		getline(cin, choice);
		
		if (choice == "1") {
			if (loadDictionary()) {
				notGPT.analyzeText(getWords());
				dictionaryLoaded = true;
			}
		}
		else if (choice == "2") searchWord();
		else if (choice == "3") displayRandomWord();
		else if (choice == "4") {
			if (!dictionaryLoaded) {
				cout << "Dictionary Not Found! Load Dictionary First!\n";
			}
			else {
				cout << "Enter two letters (like 'th'): ";
				string input;
				getline(cin, input);

				if (input.length() >= 2) {
					vector<char> topChars = notGPT.getTopNextChars(input[0], input[1]);
					cout << "I think the next letter might be:\n";
					for (char c : topChars) {
						cout << "- " << c << "\n";
					}
				}
				else {
					cout << "I need TWO letters, like 'ca' or 'do'!\n";
				}
			}
		}
		else if (choice == "5") {
			if (!dictionaryLoaded) {
				cout << "Please load the dictionary first!\n";
			}
			else {
				notGPT.generateParagraph();
			}
		}
		else if (choice == "6")	break;
		else cout << "Invalid Choice!\n";
	}
}