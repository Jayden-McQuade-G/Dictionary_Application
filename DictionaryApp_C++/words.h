#pragma once
#include <iostream>
#include <string>
using namespace std;

class word
{
private:
    string name;
    string type;
    string definition;
public:

    string getName()
    {
        return(name);
    }
    string getType()
    {
        return(type);
    }
    string getDefinition()
    {
        return(definition);
    }

    void setName(string n)
    {
        name = n;
    }
    void setType(string t)
    {
        type = t;
    }
    void setDefinition(string d)
    {
        definition = d;
    }
    void printDefinition()
    {
        cout << "\nWord: " << name << "\n"
            << "Type: " << type << "\n"
            << "Definition: " << definition << "\n\n";
    }
};