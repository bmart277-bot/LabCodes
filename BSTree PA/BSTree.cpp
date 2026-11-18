#include "BSTree.h"
#include <iostream>
using namespace std;

BSTree::BSTree(){
    root = nullptr;
}

string BSTree::largest() const{
    if(root == nullptr){
        return "";
    }

        Node* curr = root;
        while(curr->right != nullptr){
            curr = curr->right;
        }
    return curr->value;
}

string BSTree::smallest() const{
    if(root == nullptr){
        return "";
    }
    Node* curr = root;
    while(curr->left != nullptr){
        curr = curr->left;
    }
    return curr->value;
}

bool BSTree::search(const std::string& a) const{
    if(root == nullptr){
        return false;
    }
    if(root->value == a){
        return true;
    }
    else{
        Node* curr = root;
        while(curr != nullptr){
            if(a == curr->value){
                return true;
            }
            else{
                if(a < curr->value){
                curr = curr->left;
                }
                else if(a > curr->value){
                curr = curr->right;
                }    
            }
        }
        return false;
    }
}

void BSTree::preOrder(Node* n) const{
    if(n == nullptr){
        return;
    }
    cout << n->value << "(" << n->count << "), ";
    preOrder(n->left);
    preOrder(n->right);

}

void BSTree::postOrder(Node* n) const{
    if(n == nullptr){
        return;
    }
    postOrder(n->left);
    postOrder(n->right);
    cout << n->value << "(" << n->count << "), ";
}

void BSTree::inOrder(Node* n) const{
       if(n == nullptr){
        return;
    }
    inOrder(n->left);
    cout << n->value << "(" << n->count << "), " ;
    inOrder(n->right);
}


void BSTree::insert(const std::string & a){
    if(search(a) == true){
        Node* exists = getNode(a);
        exists->count = exists->count + 1;
        return;
    }
    Node* newNode = new Node(a);
    if(root == nullptr){
        root = newNode;
    }
    else{
        Node* curr = root;
        while(curr != nullptr){
            if(a > curr->value){
                if(curr->right == nullptr){
                    curr->right = newNode;
                    newNode->parent = curr;
                    curr = nullptr;
                }
                else{
                    curr = curr->right;
                }
            }
            else if(a < curr->value){
                if(curr->left == nullptr){
                    curr->left = newNode;
                    newNode->parent = curr;
                    curr = nullptr;
                }
                else{
                    curr = curr->left;
                }
            }
        }
    }
}

void BSTree::preOrder() const{
    preOrder(root);
}

void BSTree::postOrder() const{
   postOrder(root);
}

void BSTree::inOrder() const{
    inOrder(root);
}

int BSTree::height(const std::string& a) const{
   if(search(a) == false){
    return -1;
   }
    Node* curr = getNode(a);
    int setHeight = 0;
    setHeight = getHeight(curr);

   return setHeight;
}

void BSTree::remove(std::string a){
    if(search(a) == false){
        return;
    }
    Node* curr = getNode(a);

    //remove node with count over 1 
    if(curr->count > 1){
        curr->count = curr->count - 1;
        return;
    }
    
    //remove leaf node
    if(curr->left == nullptr && curr->right == nullptr){
        if(curr == root){
            delete root;
            root = nullptr;
            return;
        }
        if(curr->parent->right == curr){
            curr->parent->right = nullptr;
        }
        else{
            curr->parent->left = nullptr;
        }
        delete curr;
        return;
    }

    //remove root
    if(curr == root){
        if(curr->left != nullptr && curr->right == nullptr){
            root = curr->left; //only left child
            return;
        }
        else if(curr->left == nullptr && curr->right != nullptr){
            root = curr->right; //only right child
            return;
        }
        //delete curr;
        //both kids should continue through the function
    }

    //remove with only a right child
    if(curr->right != nullptr && curr->left == nullptr){
       if(curr->parent->left == curr){
        curr->parent->left = curr->right;
       }
       else{
        curr->parent->right = curr->right;
       }
       //delete curr;
       return;
    }

    //remove with only left child
    if(curr->left != nullptr && curr->right == nullptr){
        if(curr->parent->left == curr){
            curr->parent->left = curr->left;
        }
        else{
            curr->parent->right = curr->left;
        }
        //delete curr;
        return;
    }

    //remove with two children
    if(curr->left != nullptr && curr->right != nullptr){
        Node* successor = curr->right;
        while(successor->left != nullptr){
            successor = successor->left;
        }

        curr->value = successor->value;
        curr->count = successor->count;
     
        if(successor->parent->left == successor){
            successor->parent->left = successor->left;
        }
        else if(successor->parent->right == successor){
            successor->parent->right = successor->right;
        }
        delete successor;
        return;
    } 

}

//self add functions
Node* BSTree::getNode(const std::string& a) const{
        Node* curr = root;
        while(curr != nullptr){
            if(a == curr->value){
                return curr;
            }
            else{
                if(a < curr->value){
                curr = curr->left;
                }
                else if(a > curr->value){
                curr = curr->right;
                }  
                
            }
        }
        return curr; 
    }

int BSTree::getHeight(Node* n) const{
    if(n  == nullptr){
        return -1;
    }
    int leftHeight = getHeight(n->left);
    int rightHeight = getHeight(n->right);

    return max(rightHeight, leftHeight)+1;
}

void BSTree::getParent(const std::string& a) const{
    Node* curr = getNode(a);
    if(curr->parent != nullptr){
        cout << curr->value << "'s parent is " << curr->parent->value << "." << endl;
    }
    else{
        cout << "curr's parent is nullptr" << endl;
    }
}