/*
ImprovedDictionary.h
Written by: Abinayan Krishnamoorthy
Created on: 16/05/2025

Header file for the ImprovedDictinary class

This class extends the base Dictionary with enhanced features, 
including the use of a NotGPT model to generate pseudo-English text based on character probabilities.

Provides an overridden interactive menu with extra functionality.
*/

#ifndef IMPROVED_DICTIONARY_H
#define IMPROVED_DICTIONARY_H

#include "Dictionary.h"
#include "NotGPT.h"

using namespace std;

/*
ImprovedDictionary  - Extended version of Dictionary with NotGPT integration.

Inherits from the base Dictionary class and adds:
 - A NotGPT instance for pseudo-text generation
 - A flag to track whether the dictionary has been loaded
 - An overridden showMenu() to support new features 
*/

class ImprovedDictionary : public Dictionary {
private:
	NotGPT notGPT;
	bool dictionaryLoaded;

public:
	ImprovedDictionary();
	void showMenu() override;
};

#endif