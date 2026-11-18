#include "AVLTree.h"
#include <iostream>
using namespace std;

AVLTree::AVLTree(){
    root = nullptr;
}

void AVLTree::insert(const string& value){
     Node* adding = new Node(value);
    if(root == nullptr){
        root = adding;
        return;
    }
    else{
        Node* curr = root;
        bool inserted = false;
        while(curr != nullptr && inserted == false){
            if(value < curr->data){
                if(curr->left == nullptr){
                    curr->left = adding;
                    adding->parent = curr;
                    inserted = true;
                }
                else{
                curr = curr->left;
                }
            }
            else if(value > curr->data){
                if(curr->right == nullptr){
                    curr->right = adding;
                    adding->parent = curr;
                    inserted = true;
                }
                else{
                    curr = curr->right;
                }
            }
            else if(value == curr->data){
                //cout << "repeated string" << endl;
                inserted = true;
                return;
            }
        }
    }

    Node* check = adding;
    while(check != nullptr){
      // cout << "checking " << check->data << endl;
        rotate(check);
        check = check->parent;
    }
}

void AVLTree::rotate(Node* node){
    if(balanceFactor(node) == -1 || balanceFactor(node) == 1 || balanceFactor(node) == 0){
      //  cout << "No rotation " << node->data << endl;
        return;
    }
    //LL
    else if(balanceFactor(node) == 2 && balanceFactor(node->left) == 1){
      //  cout << "LL at " << node->data << endl;
            rotateRight(node);
            return;
    }
    //LR
    else if(balanceFactor(node) == 2 && balanceFactor(node->left) == -1){
     //  cout << "LR at " << node->data << endl;
        rotateLeft(node->left);
        rotateRight(node);
        return;
    }
    //RR
    else if(balanceFactor(node) == -2 && balanceFactor(node->right) == -1){
       // cout << "RR at " << node->data << endl;
        rotateLeft(node);
        return;
    }
    //RL
    else if(balanceFactor(node) == -2 && balanceFactor(node->right) == 1){
      // cout << "RL at " << node->data << endl;
        rotateRight(node->right);
        rotateLeft(node);
        return;
    }
}   


void AVLTree::rotateLeft(Node* curr){
   Node* RLChild = curr->right->left;
   Node* CR = curr->right;
   Node* parent = curr->parent;

   CR->setLeft(curr);
   curr->setRight(RLChild);

   if(parent != nullptr){
    parent->replaceChild(curr, CR);
   }
   else{
    this->root = CR;
    this->root->parent = nullptr;
   }
    return;
}

void AVLTree::rotateRight(Node* curr){
    Node* LRChild = curr->left->right;
    Node* CL= curr->left;
    Node* parent = curr->parent;

    CL->setRight(curr);
    curr->setLeft(LRChild);

    if(parent != nullptr){
        parent->replaceChild(curr, CL);
    }
    else{
        this->root = CL;
        this->root->parent = nullptr;
    }
    return;
}


void AVLTree::printBalanceFactors(Node* root){
    if(root == nullptr){
        return;
    }

    printBalanceFactors(root->left);
    cout << root->data << "(" << balanceFactor(root) << "), ";
    printBalanceFactors(root->right);
}

void AVLTree::printBalanceFactors(){
    printBalanceFactors(root);
}

int AVLTree::balanceFactor(Node* current){
    int leftHeight = getHeight(current->left);
    int rightHeight = getHeight(current->right);
    return (leftHeight - rightHeight);
}

int AVLTree::getHeight(Node* n){
    if(n  == nullptr){
        return -1;
    }
    int leftHeight = getHeight(n->left);
    int rightHeight = getHeight(n->right);

    return max(rightHeight, leftHeight)+1;
}

void AVLTree::postOrder(Node* root){
    if(root == nullptr){
        return;
    }
    postOrder(root->left);
    postOrder(root->right);
    cout << root->data << ", ";
}

void AVLTree::postOrder(){
    postOrder(root);
}