#ifndef BSTREE_H
#define BSTREE_H 
#include "Node.h"
#include <iostream>
using namespace std;

class BSTree {

private:
  Node* root;

private:
  void preOrder(Node *) const;
  void inOrder(Node *) const;
  void postOrder(Node *) const;

public:
  BSTree(); //works fine
  void insert(const std::string &);  //works fine
  bool search(const std::string &) const; //works fine
  void inOrder( ) const;
  void postOrder( ) const;
  void preOrder( ) const;
  std::string largest( ) const; //works fine
  std::string smallest( ) const; //works fine
  int height(const std::string &) const;
  void remove(std::string);

  //self added
  Node* getNode(const std::string&) const;
  int getHeight(Node*) const;
  void getParent(const std::string&) const;
  Node* getSuccessor(Node*);
};

#endif