
#ifndef DICTIONARY_H
#define DICTIONARY_H


class dictionaryClass
{
private:
    vector <word> dictionary;
    string currentFileName;
    string defaultFile;
public:
    dictionaryClass();
    vector<word> getDictionary();
    string getCurrentFile();
    string cleanString(string term);
    void loadFile(string fileName);
    void searchDefinition(string lookup);
    virtual void menu();
};


class improvedDictionaryClass : public dictionaryClass
{
private:
    int highScore;
public:
    improvedDictionaryClass();
    int palidromes(); //may be edited to return whether a word is a paladrome or not or remove return of int??
    bool rhymingCheck(string wordOne, string wordTwo);
    void guessWordGame();
    void addWord();
    void menu() override;
};



#endif