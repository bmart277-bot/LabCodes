#include "WordEntry.h"
#include <iostream>
using namespace std;

WordEntry::WordEntry(const string & text, int score){
    this->word = text;
    this->totalScore = score;
    this->numAppearances = 1;
}

void WordEntry::addNewAppearance(int score){
    this->totalScore = totalScore + score;
    this->numAppearances = numAppearances + 1;
}

const string & WordEntry::getWord(){
    return this->word;
}

double WordEntry::getAverage(){
    double score = static_cast<double>(this->totalScore);
    double apperances = static_cast<double>(this->numAppearances);
    return (score / apperances);
}