//Program to create the rainbow table

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

#define DES_SALT_ALPHABET "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"

//Function declarations
string hashWord(string);

//Main function
int main(){
    //Open dictionary of possible passwords
    ifstream inFile;
    inFile.open("possiblePasswords.txt");

    //Create output file for table
    ofstream outFile("rainbowTable.txt");

    //Read all passwords from dictionary
    string line;
    while(getline(inFile, line)){
        string hash = hashWord(line);
        outFile << hash << ":" << line << endl;
    }

    cout << "Finished creation of rainbow table. Results are stored in rainbowTable.txt" << endl;

    return 0;
}

//Function to return the hash of a word
string hashWord(string word){
    int seed = 153;
    int val = 0;
    int size = word.size();
    string hash = "";

    for(int i = 0; i < word.size(); i++){
        //Get value in range 0-93
        val = (val + int (word[i]) * seed) % 64;

        //Get proper ascii character
        hash += DES_SALT_ALPHABET[val];
    }

    return hash;
}