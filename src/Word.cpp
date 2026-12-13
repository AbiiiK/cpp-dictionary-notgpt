/*
Word.cpp 
Written by: Abinayan Krishnamoorthy
Created on: 14/05/2025

This file contians the function definitions for the Word class, which models a 
dictionary entry with a word name, grammatical type and a definitnio.
It includes methods for accesing and updating the data, as well as a formatted print function
*/

#include "Word.h"

Word::Word(const string& name, const string& type,const string& definition)
	: name(name), type(type), definition(definition) { }

/* 
- Getter for the Word name
@return The stored lexical term. 
*/
string Word::getName() const { return name; }

/*
- Getter for the Word type
@return The grammatical classification.
*/
string Word::getType() const { return type; }

/*
- Getter for the Word definitnion
@return The sematic explantion of the word
*/
string Word::getDefinition() const { return definition; }

/*
- Setter for the word name
@param name The new word to set.
*/
void Word::setName(const string& name) { this->name = name; }

/*
- Setter for the Word type
@param type The new grammertical classification.
*/
void Word::setType(const string& type) { this->type = type; }

/*
- Setter for the Word definition
@param definition The nwe meanign or description to assign.
*/
void Word::setDefinition(const string& definition) { this->definition = definition; }

/*
- Prints the word, its type and its definition.
* Outputs the word followed by its type abbreviation and then its full definition, each on a new line.
*/
void Word::printDefinition() const {
	cout << name << getTypeAbbreviation(type) << "\n" << definition << "\n";
}


/*
- Converts grammtical type to readable abbreviation.
@param type The full or coded type from inputdata.
@return The formatted abbreviation
*/
string Word::getTypeAbbreviation(const string& type) {
	if (type == "n") return "(n.)";
	if (type == "v") return "(v.)";
	if (type == "adv") return "(adv.)";
	if (type == "adj") return "(adj.)";
	if (type == "prep") return "(prep.)";
	if (type == "pn") return "(pn.)";
	if (type == "misc") return "(misc.)";
	if (type == "n_and_v") return "(n. v.)";
	return "";
}