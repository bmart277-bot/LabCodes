#ifndef NODE_H
#define NODE_H
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Node{
    std::string value;
    int count;
    Node* right;
    Node* left;
    Node* parent;
    Node(string val) : value(val), count(1), right(nullptr), left(nullptr), parent(nullptr) {};
};

#endif