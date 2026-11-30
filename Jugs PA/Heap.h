#ifndef HEAP_H
#define HEAP_H
#include "Node.h"
#include <iostream>
using namespace std;

const int MAX_HEAP_SIZE = 25;

class Heap{
    private:
    Node* arr[MAX_HEAP_SIZE]; 
    int numItems;

    public:
    Heap();
    void enqueue (Node*);
    void dequeue();
    void trickleDown(int);
    void percolateUp(int);
    Node* dequeueNode();
    bool contains(Node*);
    bool isEmpty();
    void printArr();
    int findNodeIndex(Node*);

};
#endif