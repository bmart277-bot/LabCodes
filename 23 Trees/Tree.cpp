#include "Tree.h"
#include <iostream>
using namespace std;

Tree::Tree(){
    root = nullptr;
}

//destructor
Tree::~Tree(){
    removeDestruct(this->root->left);
    removeDestruct(this->root->right);
    removeDestruct(this->root);
    return;
}
void Tree::removeDestruct(Node* del){
    delete del;
}


void Tree::insert(/*const*/ string& name){
    Node* curr = root;
    if(curr == nullptr){
        Node* newNode = new Node(name);
        root = newNode;
        return;
    }
    else{
        while(curr != nullptr){

        if(curr->isFull()){
            if(name > curr->small && name < curr->large && curr->left == nullptr){ //in between value
                split(curr, name);
                return;
            }
            else if(name > curr->small && curr->middle != nullptr && name < curr->large){
                curr = curr->middle;
                if(name > curr->small){
                    curr->large = name;
                    return;
                }
            }
            else if(name < curr->small){
                curr = curr->left;
                if(name > curr->small){
                    curr->large = name;
                    return;
                }
            }
        }

         if(!curr->isFull()){
            if(curr->left != nullptr){ //node has kids
                if(name > curr->small && name < curr->right->small){
                    curr->right->large = curr->right->small;
                    curr->right->small = name;
                    return;
                }
                if(name > curr->right->large){
                    split(curr->right, name);
                    return;
                }
            }
            if(curr->left == nullptr){ //node had no kids
                if(name > curr->small){
                    curr->large = name;
                    return;
                }
            }
         }
    }
}
}

void Tree::split(Node* curr, string name){
    if(!curr->isFull()){
        return;
    }
    Node* splitLeft = new Node(curr->small);
    Node* splitRight = new Node(curr->large);
    if(curr == root){
        Node* add = new Node(name);
        add->left = splitLeft;
        add->right = splitRight;
        splitLeft->parent = splitRight->parent = add;
        root = add;
        delete curr;
        return;
    }
    else{
        if(!curr->parent->isFull()){ //&& name >curr->large)
            curr->parent->large = curr->large;
            splitRight->small = name;
            splitRight->parent = splitLeft->parent = curr->parent;
            curr->parent->middle = splitLeft;
            curr->parent->right = splitRight;
            return;
        }
    }
}


bool Tree::search(const string& name) const{
    Node* curr = root;
    while(curr != nullptr){
    if(name == curr->small || name == curr->large){
        return true;
    }
    else{
    if(name < curr->small){
        if(name < curr->large){
            curr = curr->middle;
        }
        else{
        curr = curr->left;
        }
    }
    if(name > curr->small){
        if(name < curr->large){
            curr = curr->middle;
        }
        else{
            curr = curr->right;
        }
    }
    }
    }
    return false;
}

void Tree::remove(const string& name){
    if(search(name) == false){
        return;
    }
    Node* removing = getNode(name);
    Node* parent = removing->parent;

   // while(curr != nullptr){
    if(removing->isFull()){
            if(removing->left == nullptr){
            if(name == removing->small){
                removing->small = "";
                removing->small = removing->large;
                return;
            }
            else if(name == removing->large){
                removing->large = "";
                return;
            }
            }
    }
    
    else if(!removing->isFull()){
            if(removing == root){
                    if(removing->left == nullptr){
                    delete root;
                    root = nullptr;
                    return;
                    }
                }
            if(parent->right == removing){
                if(parent->middle == nullptr){
                    if(parent->left != nullptr){
                        if(!parent->left->isFull()){
                        if(parent->small > parent->left->small){
                            parent->large = parent->small;
                            parent->small = parent->left->small;
                        }
                        else if(parent->small < parent->left->small){
                            parent->large = parent->left->small;
                        }
                        parent->left = nullptr;
                        parent->right = nullptr;
                        return;
                    }
                }
                }
            }
            if(parent->left == removing){
                if(parent->middle == nullptr){
                    if(parent->right != nullptr){
                        if(!parent->right->isFull()){
                        if(parent->small < parent->right->small){
                            parent->large = parent->right->small;
                        }
                        else if(parent->small > parent->right->small){
                            parent->large = parent->small;
                            parent->small = parent->right->small;
                        }
                        parent->left = nullptr;
                        parent->right = nullptr;
                        return;
                    }
                }
                }
            }
    }
    //}
}

Node* Tree::getNode(const string& name){
    Node* curr = root;
    while(curr != nullptr){
    if(name == curr->small || name == curr->large){
        return curr;
    }
    if(name < curr->small){
        if(name < curr->large){
            curr = curr->middle;
            }
            else{
            curr = curr->left;
            }
    }
        else if(name > curr->small){
            if(name > curr->large){
            curr = curr->right;
            }
            else{
                curr = curr->middle;
            }
        }
    }
    return nullptr;
}

void Tree::preOrder() const{
    preOrder(root);
}
void Tree::preOrder(Node* root) const{
    if(root == nullptr){
        return;
    }
    if(root->small != ""){
    cout << root->small << ", ";
    }
    preOrder(root->left);
    if(root->large != ""){
    cout << root->large << ", ";
    }
    preOrder(root->middle);
    preOrder(root->right);
}

void Tree::postOrder() const{
    postOrder(root);
}
void Tree::postOrder(Node* root) const{
    if(root == nullptr){
        return;
    }
    if(!root->isFull()){
    postOrder(root->left);
    postOrder(root->middle);
    postOrder(root->right);
    if(root->small != ""){
    cout << root->small << ", ";
    }
    if(root->large != ""){
    cout << root->large << ", ";
    }
    }
    else if(root->isFull()){
    postOrder(root->left);
    postOrder(root->middle);
    if(root->small != ""){
    cout << root->small << ", ";
    }
    postOrder(root->right);
    if(root->large != ""){
    cout << root->large << ", ";
    }

    }
}

void Tree::inOrder() const{
    inOrder(root);
}
void Tree::inOrder(Node* root) const{
    if(root == nullptr){
        return;
    }
    inOrder(root->left);
    if(root->small != ""){
    cout << root->small << ", ";
    }
    inOrder(root->middle);
    if(root->large != ""){
    cout << root->large << ", ";
    }
    inOrder(root->right);
}
