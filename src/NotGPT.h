/*
NotGPT.h
Written by : Abinayan Krishnamoorthy
Created on: 16/05/2025
* This header defines the NotGPT class, a simplified language generator.
* It uses character level trigram models built from the dictionary's words to generate pseudo-English words, sentences, and paragraphs.
* The class is used in the ImprovedDictionary system to provide an extra feature beyond standard dictionary lookups.
*/
#ifndef NOT_GPT_H
#define NOT_GPT_H

#include "Word.h"
#include <map>
#include <vector>
#include <utility>

using namespace std;
/*
NotGPT Class  - A lightweight text generator based on trigram probabilities
* This class analyzes a collection of words and constructs a trigram model(based on character sequences). 
* Using this model, it can predict the next likely character and construct words and sentences that resemble real English-like content.
*/
class NotGPT {
private:
	map<pair<char, char>, map<char, int>> trigramCounts;
	map < pair<char, char >, int > totalCounts;

	void processWord(const string& word);
	char getNextChar(char c1, char c2) const;

public:
	NotGPT();
	void analyzeText(const vector<Word>& words);
	void generateWord()const;
	void generateSentence(int wordCount) const;
	void generateParagraph() const;
	vector<char> getTopNextChars(char c1, char c2, int k = 3) const;


}; 

#endif