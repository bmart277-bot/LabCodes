#ifndef NODE_H
#define NODE_H
#include <iostream>
#include <utility>
#include <vector>
#include <tuple>
using namespace std;

struct Node{
    pair<int, int> bucketVertex;
    vector<tuple<Node*, int, string>> existingEdges = {};
    int distance = 0;
    Node* predV = nullptr;

    void addEdge(Node*, int, string);
    void printAdjacentNodes();

    Node(pair<int, int> bucketVertex) : bucketVertex(bucketVertex) {};
};
#endif