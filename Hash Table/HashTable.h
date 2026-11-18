#pragma once

#include <string>
#include <vector>
#include "WordEntry.h"

using namespace std;

class HashTable {

 private:
	vector<vector<WordEntry>> hashTable; //vector of vectors;  hashTable<i> = bucket<i>
	int size;

 public:
    //Constructor creates hashTable with size buckets.
    //Each bucket is an empty vector and ready for pushing_back values
	HashTable(int size):size(size), hashTable(size) {}
	bool contains(const string &);
	double getAverage(const string &);
	void put(const string &, int);
    WordEntry & getWordEntry(const string &);
 
 private:
	unsigned int computeHash(const string &);
};
