#include <iostream>
#include "Heap.h"
#include <algorithm>
using namespace std;

Heap::Heap(){
    numItems = 0;
}

void Heap::enqueue(Node* vertex){
    if(numItems == MAX_HEAP_SIZE){
        return;
    }
 
    numItems = numItems + 1;
    arr[numItems-1] = vertex;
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

bool Heap::contains(Node* searchNode){
    for(int i = 0; i < numItems; ++i){
        if(arr[i] == searchNode){
            return true;
        }
    }
    return false;
}

Node* Heap::dequeueNode(){
    return arr[0];
}

bool Heap::isEmpty(){
    return (numItems == 0);
}

void Heap::trickleDown(int index){
    int children = 2 * index + 1;
    int value = arr[index]->distance;

    while(children < numItems){
        int min = value;
        int minIndex = index;
        for(int i = 0; i < 2 && i + children < numItems; ++i){
            if(arr[i + children]->distance < min){
                min = arr[i + children]->distance;
                minIndex = i + children;
            }
        }

        if(min == arr[index]->distance){
        return;
        }
        else{
        swap(arr[index], arr[minIndex]);
        index = minIndex;
        children = 2 * index + 1;
        }
    }

}

void Heap::percolateUp(int index){
    if(index < 0){
        return;
    }
    while(index > 0){
        int parentIndex = (index - 1)/2;
        if(arr[index]->distance >= arr[parentIndex]->distance){
            return;
        }
        else{
            swap(arr[index], arr[parentIndex]);
            index = parentIndex;
        }
    }
}


void Heap::printArr(){
    for(int i = 0; i < numItems; ++i){
        Node* currVertex = arr[i];
        cout << currVertex->bucketVertex.first << "," << currVertex->bucketVertex.second << endl;
    }
}

int Heap::findNodeIndex(Node* findNode){
    for(int i = 0; i < numItems; ++i){
        Node* currNode = arr[i];
        if(currNode == findNode){
            return i;
        }
    }
    return -1;
}