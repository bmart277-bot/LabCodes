#include "HashTable.h"
#include "WordEntry.h"
#include <iostream>
using namespace std;

bool HashTable::contains(const string & word){
    unsigned int bucketIndex = computeHash(word);
    
    vector<WordEntry> corrBucket = hashTable.at(bucketIndex);
        for(unsigned int i = 0; i < corrBucket.size(); ++i){
            WordEntry checking = corrBucket.at(i);
            if(checking.getWord() == word){
                return true;
            }
        }

    return false;
}

WordEntry & HashTable::getWordEntry(const string & word){
    //this function is only called if existence confirmed
    unsigned int bucketIndex = computeHash(word);
    vector<WordEntry> & corrBucket = hashTable.at(bucketIndex);

    for(unsigned int i = 0; i < corrBucket.size(); ++i){
        WordEntry & checking = corrBucket.at(i);
        if(checking.getWord() == word){
            return checking;
        }
    }
}

double HashTable::getAverage(const string & word){
    if(contains(word) == false){
        return 2.0;
    }

    WordEntry actWord = getWordEntry(word);
    return (actWord.getAverage());
}

void HashTable::put(const string & word , int score){
    if(contains(word) == true){
        WordEntry & actWord = getWordEntry(word);
        actWord.addNewAppearance(score);
        return;
    }

    WordEntry addEntry = WordEntry(word, score);
    unsigned int putBucket = computeHash(word);
    vector<WordEntry> & appendBucket = hashTable.at(putBucket);
    appendBucket.push_back(addEntry);

    return;
}

unsigned int HashTable::computeHash(const string & word){
    int initialValue = 5381;
    int hashMultiplier = 33;
    unsigned int stringHash = initialValue;
    
    for(unsigned int i = 0; i < word.length(); ++i){
        char strChar = word.at(i);
        stringHash = (stringHash * hashMultiplier) + strChar;
    }

    return stringHash % size;
}

