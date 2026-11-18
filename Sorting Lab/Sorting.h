#ifndef SORTING_H
#define SORTING_H
#include<iostream>
using namespace std;

class Sorting{
    public:
    void Quicksort_midpointCL(int numbers[], int i, int k);

    void Quicksort_medianOfThreeCL(int numbers[], int i, int k);

    void InsertionSortCL(int numbers[], int numbersSize);

    int Partition(int numbers[], int i, int k);

    int PartitionMOT(int numbers[], int i, int k);

    int getMedian(int numbers[]);
};


#endif