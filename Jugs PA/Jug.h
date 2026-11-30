#ifndef JUG_H
#define JUG_H

#include "Node.h"
#include "Heap.h"
#include <vector>
#include <iostream>
#include <stack>
using namespace std;

class Jug{
    public: 
    Jug(int, int, int, int, int, int, int, int, int);
    ~Jug() = default;
    void buildGraph();
    int solve(string& solution);
    //void printNodes();
    bool graphBFS();
    int DijkstraShortestPath();
    stack<std::string> pathWay();
    void printSolutionVertexes();
    
    private:
    int goal;
    int cost;
    int FA;
    int FB;
    int PBA;
    int PAB;
    int EA;
    int EB;
    int aCapacity;
    int bCapacity;
    vector<Node*> allNodes;
    Node* finalVertex;
};
#endif