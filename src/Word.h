/*
Word.h 
Written by: Abinayan Krishnamoorthy
Created on: 14/05/2025

Defines the Word class structire and interface for dictionary entries.
*/

#ifndef WORD_H
#define WORD_H

#include <string>
#include <iostream>

using namespace std;


/*
class Word 
This Word class excapsulates the data for a dictionary word.
It stores: 
- the lexical nmae
- the grammatical type
- and the word's definiton
It provides methods to get and set these fields and ensure data encapsulation.
It also inclues a meathod to neatly display a word's full deatils in a readable format.
*/
class Word {
private:
	string name;
	string type;
	string definition;

public:
	Word(const string& name = "", const string& type = "", const string& definition = "");

	string getName() const;
	string getType() const;
	string getDefinition() const;

	void setName(const string& name);
	void setType(const string& type);
	void setDefinition(const string& definition);

	void printDefinition() const;
	static string getTypeAbbreviation(const string& type);
};

#endif