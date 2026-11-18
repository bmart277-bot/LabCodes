#include "Node.h"
#include <iostream>


Node::Node(string title){
    small = title;
    large = "";
    left = nullptr;
    middle = nullptr;
    right = nullptr;
}
bool Node::isFull(){
    if(this->small == "" || this->large == ""){
        return false;
    }
    else{
        return true;
    }
}
