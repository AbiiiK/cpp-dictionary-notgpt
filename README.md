# Dictionary & NotGPT (C++)

An object-oriented C++ console application that loads a word dictionary and offers:

1. **Load dictionary**: parse `dictionary.txt` from the working directory
2. **Search word**: look up a word's type and definition
3. **Random word**: show a random entry
4. **Predict next letters**: enter two letters to see the most likely next characters
5. **NotGPT**: generate pseudo-English words and paragraphs from a character-trigram model built from the dictionary
6. **Exit**

## Design

| Class | Responsibility |
|-------|----------------|
| `Word` | A dictionary entry: name, type, definition |
| `Dictionary` | Loading, searching and random selection |
| `ImprovedDictionary` | Extends `Dictionary` with the interactive menu, letter prediction and NotGPT |
| `NotGPT` | Trigram counts (`map<pair<char,char>, map<char,int>>`) and weighted sampling of the next character |

## Build and run

With any C++17 compiler:

```bash
g++ -std=c++17 -O2 src/*.cpp -o dictionary-app
./dictionary-app
```

On Windows, open `CppDictionary.sln` in Visual Studio and run it. The working directory is the project folder.

Run the program from the repository root so it can find `dictionary.txt`.

## Dictionary file format

`dictionary.txt` holds a small sample written for this repository. You can swap in any larger file with the same layout.
More words give better predictions and more convincing NotGPT output.

```text
<header line, ignored>

word;
type;
definition;

word;
...
```

Each field ends with `;`, and blank lines between entries are ignored.

## Author

Abinayan Krishnamoorthy
