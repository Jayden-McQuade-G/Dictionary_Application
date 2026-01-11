
#include <iostream>
#include <vector>
#include <fstream>
#include <random>
#include <limits>
#include "words.h"
#include "dictionary.h"

//constructor
//constructs and sets value to defaultFile and vector
dictionaryClass::dictionaryClass()
{
    vector <word> dictionary;
    defaultFile = "dictionary_2024S1.txt";
};


//returns the dictionary when called
//output: the current dictionary instance
vector<word> dictionaryClass::getDictionary()
{
    return dictionary;
};

string dictionaryClass::getCurrentFile()
{
    return currentFileName;
};

//cleans a word, lowers the word and removes any whitespace
//input: word to be cleaned
//output: the cleaned word
string dictionaryClass::cleanString(string inputString)
{
    //Checks for white space at the start and end and removes it until there is none
    while (true)
    {
        if (isspace(inputString.front()))
            inputString.erase(0, 1);
        else if (isspace(inputString.back()))
            inputString.erase(inputString.length() - 1, -1);
        else
            break;
    }

    //lowers all chars in string
    for (int i = 0; i < inputString.size(); i++) //sets input into lowercase
        inputString[i] = tolower(inputString[i]);
    return(inputString);
};

//loop through formatted text file, saving each definitition into the system (dictionary vector)
//loads up a file, if that doesnt exist opens the alternative
//input: file name to be opened
//output: sets dictionary
void dictionaryClass::loadFile(string fileName)
{
    //open file
    ifstream myFile;
    myFile.open(fileName);


    //check if file is open, if not open default dictionary
    if (myFile.fail())
    {
        myFile.open(defaultFile);
        cout << "No Load***\n" << "Loading default default " << defaultFile << "\n";
        currentFileName = defaultFile;
    }
    else
        currentFileName = fileName;

    //clears the current loaded dictionary so it can be over written
    dictionary.clear();

    //loop through each work in the dictionary  text file and add it to the class word then append that class to the dictionary vector
    string line;
    if (myFile.is_open())
    {
        word theWord;
        while (!myFile.eof())
        {
            getline(myFile, line);
            if (line.find("Type:") != string::npos) // checks if line starts with "Type: ", saves the term afterwards into that part of struct.
                theWord.setType(line.substr(6));

            else if (line.find("Definition:") != string::npos) // checks if line starts with "Definition: ", saves the term afterwards into that part of struct.
                theWord.setDefinition(line.substr(12));

            else if (line.find("Word:") != string::npos) // checks if line starts with "Word: ", saves the term afterwards into that part of struct.
                theWord.setName(line.substr(6));

            else if (line.empty()) //when reaches end of definition saves definition into vector
                dictionary.push_back(theWord);
        }
    }
    cout << "file loaded " << currentFileName << "\n\n";
    myFile.close();

};

//loops through the dictionary looking for the word, if found returns the definition
//input the word to be searched
void dictionaryClass::searchDefinition(string lookup)
{

    lookup = cleanString(lookup);
    //Requests input of the word to be searched through list

    int result = 0;
    for (word theWord : dictionary)
    {
        if (lookup == theWord.getName())
        {
            theWord.printDefinition();
            result = 1;
        }
    }
    if (result == 0)
        cout << "Word not found!\n";
    //Loops through list checking if the word matches, displays the definition if found, displays word not found if not found.

};

void dictionaryClass::menu()
{
    cout << "\nMain Menu\nInput '1' or '2'\n"
        << "(1) Load File"
        << "(2) Search for definition\n";

    string selection;
    cin >> selection;

    if (selection == "2")
    {
        cout << "\nEnter a word to search in the dictionary\n\n";
        string lookup;
        cin >> lookup;
        searchDefinition(lookup);
    }

    else if (selection == "1")
    {
        cout << "Input dictionary file name to open\n";
        string fileName;
        cin >> fileName;
        loadFile(fileName);
    }

    else cout << "\nIncorrect input\n\n";
};

improvedDictionaryClass::improvedDictionaryClass()
{
    highScore = 0;
};

int improvedDictionaryClass::palidromes()
{
    int count = 0;
    for (word theWord : getDictionary())
    {
        string name = theWord.getName();
        string reverseName = name;
        reverse(reverseName.begin(), reverseName.end());
        
        if (name == reverseName)
        {
            cout << name <<"\n";
            count++;
        }
    }
    return count;
};

bool improvedDictionaryClass::rhymingCheck(string wordOne, string wordTwo)
{
    size_t wordOneLength = wordOne.length();
    size_t wordTwoLength = wordTwo.length();

    if (wordOneLength < 3 or wordTwoLength < 3)
        return false;
    else if (wordOne.substr(wordOneLength - 3, 3) == wordTwo.substr(wordTwoLength - 3, 3))
        return true;
    else
         return false;
};

void improvedDictionaryClass::guessWordGame()
{
    int targetIndex, spaceCount, definitionLength, length, pos = 0, endPos, points = 0;
    vector <word> dictionary = getDictionary();
    int dictionaryLength = dictionary.size(); //get length of dictionary vector
    string definition, name, guess;
    word randomWord;
    cout << "Welcome to the guess the 4th word game\n"
        << "High Score:" << highScore
        << "\n\ninstructions: the program chooses a word from the definition at random and prints its definition...\n"
        << "but wait there something missing its up to you to guess and input the 4th word.\n\n";
    while (true)
    {
        //check dictionary is loaded
        if (dictionary.empty())
        {
            cout << "No dictionary loaded, load dictionary first**\n";
            break;
        }
        //maingame loop
        while (true)
        {
            //generate random num between 0, and dictionaryLength
            random_device rd;  //create random
            mt19937 gen(rd());     //seed the generator
            uniform_int_distribution <int> distr(0, dictionaryLength); //set the range for num to be returned
            targetIndex = distr(gen); // set random num to distr(gen)
            randomWord = dictionary.at(targetIndex);
            definition = randomWord.getDefinition();


            //Select 4th word
            spaceCount = 0;
            pos = 0;
            definitionLength = definition.length();
            while (spaceCount < 3 and pos < definitionLength)
            {
                if (definition[pos] == ' ')
                    spaceCount++;
                pos++;
            }

            //check if there is 4 words
            endPos = pos;
            while (spaceCount < 4 and endPos < definitionLength)
            {
                if (definition[endPos] == ' ')
                    spaceCount += 1;

                if (spaceCount < 4)
                    endPos++;
            }

            if (spaceCount == 4)
                break;
        }


        //find end of word
        length = endPos - pos; // word length
        string targetWord = definition.substr(pos, length); // set targetWord to the substring
        definition.replace(pos, length, length, '_');
        cout << randomWord.getName() << "\nDefinition: " << definition << "\nWhats the missing word?\n";
        cin >> guess;

        if (guess == targetWord)
        {
            cout << "\nCongratulations\n";
            points += 10;
        }
        else
        {
            cout << "\nincorrect guess! The correct word was: " << targetWord;
            cout << "\nplayer score: " << points;
            if (points > highScore)
            {
                cout << "\nYou beat the highscore!\nHighScore: " << highScore;
                highScore = points;
            }

            break;
        }
    }
};

void improvedDictionaryClass::addWord()
{
    //var declarations
    string name, type, definition, select, fileName;
    int result = 0;
    vector<word> tmpDictionary;

    //input new word
    //input name + clean
    cout << "To add a word name, type and definition\nadd Name: ";
    cin >> name;
    name = cleanString(name);

    //input type +  clean
    cout << "\nadd Type; ";
    cin >> type;
    type = cleanString(type);
    //empty Buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    //input name + clean
    cout << "\nadd Definition; ";
    getline(cin, definition);

    //search if wrd exists in dicionary already
    for (word theWord : getDictionary())
    {
        if (name == theWord.getName())
        {
            cout << "error: word exists, elevated privileges required to edit existing words\n";
            result = 1;
        }
    }
    if (result == 0)
    {
        //Save new word choice
        cout << "do you want to either\n(1) overwrite the original file\n(2) choose a new file name\n";
        cin >> select;

        //overwrite current file
        if (select == "1")
        {
            cout << "You chose to overwrite\n";
            fileName = getCurrentFile();
        }

        // create new file
        else if (select == "2")
        {
            cout << "you chose to create new file\nInput new file name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, fileName);
        }

        //Create new instance of word
        word newWord;
        newWord.setName(name);
        newWord.setType(type);
        newWord.setDefinition(definition);


        //save new File
        ofstream updateFile(fileName);
        for (word theWord : getDictionary())
        {
            updateFile << "Type: " << theWord.getType() << endl;
            updateFile << "Definition: " << theWord.getDefinition() << endl;
            updateFile << "Word: " << theWord.getName() << endl << endl;
        }
        updateFile << "Type: " << newWord.getType() << endl;
        updateFile << "Definition: " << newWord.getDefinition() << endl;
        updateFile << "Word: " << newWord.getName() << endl << endl;

        updateFile.close();
    }

};

//updated menu version
void improvedDictionaryClass::menu()
{
    //Var Declartions
    string selection;
    
    cout << "\nMain Menu\n"
        << "(1) Load dictionary file\n"
        << "(2) Search for definition\n"
        << "(3) list all palidromes\n"
        << "(4) Search for a rhyme\n"
        << "(5) Guess the fourth word (Game)\n"
        << "(6) add word to dictionary\n";

    cin >> selection;

    if (selection == "1")
    {
        cout << "Input dictionary file name to open\n";
        string fileName;
        cin >> fileName;
        loadFile(fileName);
    }

    else if (selection == "2")
    {
        cout << "\nEnter a word to search in the dictionary\n\n";
        string lookup;
        cin >> lookup;
        searchDefinition(lookup);
    }

    else if (selection == "3")
    {
        cout << "\nlisting all palidromes\nA palidrome is a word/phrase that reads the same backwards and forwards\n\n";
        palidromes();
    }

    else if (selection == "4")
    {
        string lookup;

        cout << "\nRhyming words\n\n";
        cout << "input a word greater than 3 chracters long.\nThe system will check the dictionary for words that rhyme with....\n";
        cout << "------------------------------------------\n";
        cin >> lookup;
        cout << "------------------------------------------\n";
        if (lookup.length() >= 3) //checks input not less then 3
        {
            lookup = cleanString(lookup);
            for (word theWord : getDictionary()) //searches through dictionary running rhymingCheck on each
            {
                if (rhymingCheck(theWord.getName(), lookup) == true)
                    cout << theWord.getName() << "\n";
            }
        }
        else
            cout << ("invalid input, search less then 3 chars long :(\n");
    }

    else if (selection == "5")
    {
        cout << "\nGuess the fourth word\n\n";
        guessWordGame();
    }

    else if (selection == "6")
    {
        cout << "\nadd word to dictionary\n\n";
        addWord();
    }

    else cout << "\nIncorrect input\n\n";

};



