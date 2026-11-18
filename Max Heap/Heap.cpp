#include <iostream>
#include "Heap.h"
#include <algorithm>
using namespace std;

Heap::Heap(){
    numItems = 0;
}

void Heap::enqueue(PrintJob* item){
    if(numItems == MAX_HEAP_SIZE){
        return;
    }
 
    numItems = numItems + 1;
    arr[numItems-1] = item;
    percolateUp(numItems-1);
    return;
}

void Heap::dequeue(){
    if(numItems == 0){
        return;
    }

    arr[0] = arr[numItems - 1];
    numItems = numItems-1;
    trickleDown(0);
}

void Heap::trickleDown(int index){ //percolateDown function
    int children = 2 * index + 1;
    int value = arr[index]->getPriority();

    while(children < numItems){
        int max = value;
        int maxIndex = index;
        for(int i = 0; i < 2 && i + children < numItems; ++i){
            if(arr[i + children]->getPriority() > max){
                max = arr[i + children]->getPriority();
                maxIndex = i + children;
            }
        }

        if(max == arr[index]->getPriority()){
        return;
        }
        else{
        swap(arr[index], arr[maxIndex]);
        index = maxIndex;
        children = 2 * index + 1;
        }
    }

}

void Heap::percolateUp(int index){
    while(index > 0){
        int parentIndex = (index - 1)/2;
        if(arr[index]->getPriority() <= arr[parentIndex]->getPriority()){
            return;
        }
        else{
            swap(arr[index], arr[parentIndex]);
            index = parentIndex;
        }
    }
}

PrintJob* Heap::highest(){
    if(numItems == 0){
        return nullptr;
    }
    return arr[0];
}

void Heap::print(){
    if(numItems == 0){
        return;
    }
        cout << "Priority: " << arr[0]->getPriority() << ", Job Number: " << arr[0]->getJobNumber() <<
        ", Number of Pages: " << arr[0]->getPages() << endl;
}


