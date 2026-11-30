#include <iostream>
#include "Node.h"
using namespace std;

void Node::addEdge(Node* next, int weight, string interactType){
    //tuple<Node*, int, string> newEdge = {next, weight, type};
    auto newEdge = make_tuple(next, weight, interactType);
    this->existingEdges.push_back(newEdge);
    return;
}

void Node::printAdjacentNodes(){
    if(existingEdges.size() == 0){
        cout << "No adjacent nodes!" << endl;
        return;
    }
    cout << bucketVertex.first << ", " << bucketVertex.second << " adjacent nodes: " << endl;
    for(int i = 0; i < existingEdges.size(); ++i){
        tuple<Node*, int, string> currEdge = existingEdges.at(i);
        Node* currNode = get<0>(currEdge);
        pair<int, int> currVertex = currNode->bucketVertex;
        int edgeWeight = get<1>(currEdge);
        cout << currVertex.first << "," << currVertex.second << " with weight " << edgeWeight << ". ";
    }
    cout << endl;
    return;
}