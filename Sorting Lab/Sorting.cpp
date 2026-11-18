#include <iostream>
#include<vector>
#include<algorithm>
#include "Sorting.h"
using namespace std;

void Sorting::Quicksort_midpointCL(int numbers[], int i, int k){
    if(i >= k){
        return;
    }

    int j = Partition(numbers, i, k);

    Quicksort_midpointCL(numbers, i, j);
    Quicksort_midpointCL(numbers, j+1, k);
}

void Sorting::Quicksort_medianOfThreeCL(int numbers[], int i, int k){
     if(i >= k){
        return;
    }

    int j = PartitionMOT(numbers, i, k);

    Quicksort_medianOfThreeCL(numbers, i, j);
    Quicksort_medianOfThreeCL(numbers, j+1, k);
}

void Sorting::InsertionSortCL(int numbers[], int numbersSize){
    int i;
    int j;
    int temp;

    for(int i = 1; i < numbersSize; ++i){
        j = i;
        while(j > 0 && numbers[j] < numbers[j-1]){
            temp = numbers[j];
            numbers[j] = numbers[j-1];
            numbers[j-1] = temp;
            --j;
        }
    }
}

int Sorting::Partition(int numbers[], int i, int k){
    int l; //low
    int h; //high
    int midpoint;
    int pivot;
    int temp;
    bool done;

    midpoint = (i+k)/2;
    pivot = numbers[midpoint];

    done = false;
    l = i;
    h = k;

    while(done == false){
        while(numbers[l] < pivot){
            ++l;
        }
        while(pivot < numbers[h]){
            --h;
        }

        if(l >= h){
            done = true;
        }
        else{
            temp = numbers[l];
            numbers[l] = numbers[h];
            numbers[h] = temp;

            ++l;
            --h;
        }
    }

    return h;
}


int Sorting::PartitionMOT(int numbers[], int i, int k){
    int l; //low
    int h; //high

    int midpoint;
    int median;
    int pivot;
    int temp;
    bool done;

   int first = numbers[i];
   int mid = numbers[(i+k)/2];
   int last = numbers[k];


    int values[3] = {first, mid, last};
    Sorting three;
    median = three.getMedian(values);
    
    if(median == first){
        pivot = numbers[i];
    }
    else if(median == mid){
        pivot = numbers[(i+k)/2];
    }
    else if(median == last){
        pivot = numbers[k];
    }

    done = false;
    l = i;
    h = k;

    while(done == false){
        while(numbers[l] < pivot){
            ++l;
        }
        while(pivot < numbers[h]){
            --h;
        }

        if(l >= h){
            done = true;
        }
        else{
            temp = numbers[l];
            numbers[l] = numbers[h];
            numbers[h] = temp;

            ++l;
            --h;
        }
    }

    return h;
}


int Sorting::getMedian(int numbers[]){ //for quicksort_medianofthree
    int first = numbers[0];
    int mid = numbers[1];
    int last = numbers[2];
    int median = 0;

    if(last >= first && last >= mid){
        return max(first, mid);
    }
    else if(mid >= first && mid >= last){
        return max(last, first);
    }
    else if(first >= last && first>= mid){
        return max(last, mid);
    }

}
