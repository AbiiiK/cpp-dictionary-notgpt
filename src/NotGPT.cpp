/*
NotGPT.cpp
Written by: Abinayan Krishnamoorthy
Created on: 16/05/2025
*This file implements the NotGPT class, a simple trigram-based text generator.
*It analyzes a set of dictionary words and uses character sequences to probabilistically generate fake but English-like words, sentences, and paragraphs.
*/
#include "NotGPT.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>  
//Constructor: Seeds the random number generator for text generation
NotGPT::NotGPT() {
	srand(time(0));
}

/**
processWord
Analyzes a single word by breaking it down into character trigrams.
Stores trigram frequency in a nested map for future generation.
@param word The input word to process (string)
*/
void NotGPT::processWord(const string& word) {
	if (word.length() < 2) return;

	char prev1 = ' ';
	char prev2 = word[0];
	char next = word[1];
	trigramCounts[{prev1, prev2}][next]++;
	totalCounts[{prev1, prev2}]++;

	for (size_t i = 0; i < word.length() - 2; i++) {
		prev1 = word[i];
		prev2 = word[i + 1];
		next = word[i + 2];
		trigramCounts[{prev1, prev2}][next]++;
		totalCounts[{prev1, prev2}]++;
	}

	prev1 = word[word.length() - 2];
	prev2 = word[word.length() - 1];
	trigramCounts[{prev1, prev2}][' ']++;
	totalCounts[{prev1, prev2}]++;

}

/*
* Processes all words in the dictionary to collect trigram statistics.
* @param words Vector of Word objects to analyze
*/
void NotGPT::analyzeText(const vector<Word>& words) {
	for (const Word& word : words) {
		processWord(word.getName());

	}
}

/*
* getNextChar
* Predicts the next character based on two previous characters using trigram statistics 
@param c1 First previous character 
@param c2 Second previous character 
@return The most likely next character (randomly chosen by frequency) 
*/
char NotGPT::getNextChar(char c1, char c2) const {
	auto it = trigramCounts.find({ c1, c2 });
	if (it == trigramCounts.end()) return 'a' + rand() % 26;

	int total = totalCounts.at({ c1, c2 });
	int random = rand() % total;
	int sum = 0;

	for (const auto& entry : it->second) {
		sum += entry.second;
		if (random < sum) return entry.first;
	}
	return 'a' + rand() % 26;
}

/*
* generateWord
* Generates a pseudo-random word using trigram prediciton
* Output : Printed word (to console)
*/
void NotGPT::generateWord()const {
	char c1 = ' ';
	char c2 = 'a' + rand() % 26;
	string word;
	int length = 0;

	while (length < 10) {
		char next = getNextChar(c1, c2);
		if (next == ' ') break;

		word += c2;
		c1 = c2;
		c2 = next;
		length++;
	}
	if (!word.empty()) cout << word + c2;
}

/*
* Generate Sentence
* Generates a setence consisting of a given number of words.
@param wordCount Number of words to nclude in the sentence
*/
void NotGPT::generateSentence(int wordCount) const {
	for (int i = 0; i < wordCount; i++) {
		generateWord();
		if (i < wordCount - 1) cout << " ";
	}
	cout << ". ";
}


/*
* generateParagraph
* Generates a pragrpah consisting of multiple sentences
* Each sentence has a random number of words between 5-10
* 
* Output: Printed Paragraph (to console)
*/
void NotGPT::generateParagraph() const {
	int sentences = 4 + rand() % 5;
	for (int i = 0; i < sentences; i++) {
		int words = 5 + rand() % 6;
		generateSentence(words);
	}
	cout << "\n";
}


/**
*Implementation of top probable character lookup
* Processes the trigram probability map to identify and sort the most frequently occurring characters following the given (c1,c2) pair.
* Handles unknown pairs gracefully by returning an empty list.
*/
vector<char> NotGPT::getTopNextChars(char c1, char c2, int k) const {
	auto it = trigramCounts.find({ c1, c2 });
	if (it == trigramCounts.end()) return {}; 

	vector<pair<char, int>> counts(it->second.begin(), it->second.end());
	sort(counts.begin(), counts.end(), [](const auto& a, const auto& b) {
		return a.second > b.second; 
		});

	vector<char> topChars;
	for (int i = 0; i < min(k, (int)counts.size()); i++) {
		topChars.push_back(counts[i].first);
	}
	return topChars;
}
