#ifndef AVLTREE_H
#define AVLTREE_H
#include "Node.h"
#include <iostream>
using namespace std;

class AVLTree{
    private:
    void rotate(Node*);
    void rotateLeft(Node*);
    void rotateRight(Node*);
    void printBalanceFactors(Node*);
    void postOrder(Node*);
    Node* root;

    public:
    AVLTree();
    void insert(const string&);
    int balanceFactor(Node*);
    int getLeftHeight(Node*);
    int getRightHeight(Node*);
    void printBalanceFactors();
    void postOrder();
    int getBalanceFactor(Node*);
    int getHeight(Node*);
};

#endif