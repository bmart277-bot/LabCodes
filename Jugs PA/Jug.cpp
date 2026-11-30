#include "Jug.h"
#include <iostream>
using namespace std;

Jug::Jug(int Ca, int Cab, int N, int cfA, int cfB, int ceA, int ceB, int cpAB, int cpBA){
    for(int i = 0; i < Ca+1; ++i){
        for(int j = 0; j < Cab+1; ++j){
            pair<int, int> currPair = {i, j};
            Node* newNode = new Node(currPair);
            this->allNodes.push_back(newNode);
        }
    }
    goal = N;
    aCapacity = Ca;
    bCapacity = Cab;
    FA = cfA;
    FB = cfB;
    EA = ceA;
    EB = ceB;
    PAB = cpAB;
    PBA = cpBA;
}


void Jug::buildGraph(){
    //fil A edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = aCapacity;
        int newY = Y;
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newX != X){
                    currNode->addEdge(searchNode, FA, "FA");
                    }
                }
            }
    }
    //fill B edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = X;
        int newY = bCapacity;
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newY != Y){
                    currNode->addEdge(searchNode, FB, "FB");
                    }
                }
            }
        }

    //empty A edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = 0;
        int newY = Y;
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newX != X){
                    currNode->addEdge(searchNode, EA, "EA");
                }
            }
        }
    }

    //empty B edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = X;
        int newY = 0;
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newY != Y){
                    currNode->addEdge(searchNode, EB, "EB");
                }
            }
        }
    }

    
    //pour A into B edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = 0;
        int newY = Y + X;
            if(newY > bCapacity){
                newX = newY - bCapacity;
                newY = bCapacity;
            }
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newY != Y){
                    currNode->addEdge(searchNode, PAB, "PAB");
                    }
                }
            }
        }

    //pour B into A edge
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        int X = currNode->bucketVertex.first;
        int Y = currNode->bucketVertex.second;
        int newX = X + Y;
        int newY = 0;
            if(newX > aCapacity){
                newY = newX - aCapacity;
                newX = aCapacity;
            }
        for(int j = 0; j < allNodes.size(); ++j){
            Node* searchNode = allNodes.at(j);
                if(searchNode->bucketVertex.first == newX && searchNode->bucketVertex.second == newY){
                    if(newX != X){
                    currNode->addEdge(searchNode, PBA, "PBA");
                    }
                }
            }
        }
}

/*
void Jug::printNodes(){
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currNode = allNodes.at(i);
        currNode->printAdjacentNodes();
        cout << endl;
    }
}
*/

bool Jug::graphBFS(){
    Node* startVertex = allNodes.at(0);
    Node* endVertex;
    pair<int, int> endGoal = {0, goal};
    for(int i = 0; i < allNodes.size(); ++i){
        Node* currVertex = allNodes.at(i);
        if(currVertex->bucketVertex == endGoal){
            endVertex = currVertex;
        }
    }

    vector<Node*> frontierQueue = {};
    vector<Node*> discoveredSet = {};
    tuple<Node*, int, string> currTuple;

    frontierQueue.push_back(startVertex);
    discoveredSet.push_back(startVertex);

    while(frontierQueue.size() > 0){
        Node* currVertex = frontierQueue.at(0);
        frontierQueue.erase(frontierQueue.begin());

        for(int i = 0; i < currVertex->existingEdges.size(); ++i){
            currTuple = currVertex->existingEdges.at(i);
            Node* adjVertex = get<0>(currTuple);
            bool contains = false;
            for(int j = 0; j < discoveredSet.size(); ++j){
                if(discoveredSet.at(j)->bucketVertex == adjVertex->bucketVertex){
                    contains = true;
                }
            }
            if(contains != true){
                frontierQueue.push_back(adjVertex);
                discoveredSet.push_back(adjVertex);
            }
        }
    }

    for(int i = 0; i < discoveredSet.size(); ++i){
        if(discoveredSet.at(i) == endVertex){
            return true;
        }
    }
    return false;
}

int Jug::DijkstraShortestPath(){
    Node* startVertex = allNodes.at(0);
    Node* adjVertex = nullptr;
    Node* currVertex = nullptr;
    Node* currTuple = nullptr;
    Heap unvisitedQueue;
    unsigned edgeWeight = 0;
    unsigned alternativePathDistance = 0;

    startVertex->distance = 0;
    unvisitedQueue.enqueue(startVertex);
    for(int i = 1; i < allNodes.size(); ++i){
        currVertex = allNodes.at(i);
        currVertex->distance = 9999;
        currVertex->predV = 0;
        unvisitedQueue.enqueue(currVertex);
    }


    while(unvisitedQueue.isEmpty() == false){
        currVertex = unvisitedQueue.dequeueNode();
        unvisitedQueue.dequeue();
        if(currVertex->bucketVertex.second == goal && currVertex->bucketVertex.first == 0){
            finalVertex = currVertex;
            return 1;
        }
        for(int i = 0; i < currVertex->existingEdges.size(); ++i){
            tuple<Node*, int, string> currTuple = currVertex->existingEdges.at(i);
            adjVertex = get<0>(currTuple);
            edgeWeight = get<1>(currTuple);
            alternativePathDistance = currVertex->distance + edgeWeight;

            if(alternativePathDistance < adjVertex->distance){
                adjVertex->distance = alternativePathDistance;
                adjVertex->predV = currVertex;
                int nodeIndex = unvisitedQueue.findNodeIndex(adjVertex);
                unvisitedQueue.percolateUp(nodeIndex);
            }
        }
    }
    return 0;
}

int Jug::solve(string& solution){
    if(aCapacity < 0 || bCapacity < 0){ //negative parameters
        solution = "";
        return -1;
    }
    else if(aCapacity > bCapacity){ //a holds more than b
        solution = "";
        return -1;
    }
    else if(goal > bCapacity || bCapacity > 1000){ //exceeding 1k gallons
        solution = "";
        return -1;
    }
    else{
        this->buildGraph();
        if(graphBFS() == true){
            if(DijkstraShortestPath() == 1){
            stack<string> buildString = pathWay();
                while(buildString.empty() == false){
                    solution = solution + buildString.top();
                    buildString.pop();
                }
                return 1;
            }
            else{
                solution = "";
                return 0;
            }
        }
        else{
            solution = "";
            return 0;
        }
    }
}

stack<string> Jug::pathWay(){
    stack<string> solutionString;
    std::string newString = "";
    Node* currVertex = finalVertex;
while(currVertex->predV != nullptr){
   if(currVertex == finalVertex){
        newString =  "success " + to_string(finalVertex->distance);
        solutionString.push(newString);
   }
        Node* obsVertex = currVertex->predV;
        for(int i = 0; i < obsVertex->existingEdges.size(); ++i){
            tuple<Node*, int, string> currTuple = obsVertex->existingEdges.at(i);
            Node* checkVertex = get<0>(currTuple);
            if(checkVertex == currVertex){
                std::string interaction = get<2>(currTuple);
                if(interaction == "FA"){
                    newString = "fill A\n";
                    solutionString.push(newString);
                }
                else if(interaction == "FB"){
                    newString = "fill B\n";
                    solutionString.push(newString);
                }
                else if(interaction == "EA"){
                    newString = "empty A\n";
                    solutionString.push(newString);
                }
                else if(interaction == "EB"){
                    newString = "empty B\n";
                    solutionString.push(newString);
                }
                else if(interaction == "PBA"){
                    newString = "pour B A\n";
                    solutionString.push(newString);
                }
                else if(interaction == "PAB"){
                    newString = "pour A B\n";
                    solutionString.push(newString);
                }
            }
        }
    currVertex = currVertex->predV;
}
    return solutionString;
}

/*
void Jug::printSolutionVertexes(){
    Node* currNode = finalVertex;
    while(currNode != nullptr){
        cout << currNode->bucketVertex.first << "," << currNode->bucketVertex.second << endl;
        currNode = currNode->predV;
    }
}
*/