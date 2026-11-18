#ifndef __TREE_H
#define __TREE_H

#include "Node.h"

class Tree {
    private:
        Node *root;

    public:
        Tree( );
       ~Tree( );
       void removeDestruct(Node*);
        void insert(string&);
        void insertRecursion(/*const*/ string &);
        void preOrder() const;
        void preOrder(Node*) const;
        void inOrder( ) const;
        void inOrder(Node*) const;
        void postOrder( ) const;
        void postOrder(Node*) const;
        void remove(const string &);
        bool search (const string &) const;
        Node* getNode(const string&);
        void split(Node*, string);

    private:
        
        
};

#endif