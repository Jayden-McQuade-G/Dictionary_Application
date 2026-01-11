#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "words.h"
#include "dictionary.h"

using namespace std;


//Declares a struct that defines how the dictionary terms will be stored before inputed into the vector list


/* prologue: The Main Function (Dictionary System)

The purpose of this function is run a simple dictionary system this includes the following
- opening a text file of dictionary terms (either user defined or default) and load these into the system.
- Allowing the user to search a word for its definition.
Inputs 
- The systems requests for a file name to load.
- The system will load the files default or defined as input.
- The system will request input for words to be searched.
Outputs
- The system will display the words, word types and definition as requested+loaded

Created by Jayden McQuade-Garth
Student Number: 10583312
Created on 27th March 2024

*/
int main()
{
    //instantiate each class
    dictionaryClass  baseDictionary;
    improvedDictionaryClass improvedDictionary;

    //Heading
    cout << "Welcome to the dictionary system!\n" << "________________________________________\n";

    //depict main menu
    while (true)
    {
        improvedDictionary.menu();
    }
};

