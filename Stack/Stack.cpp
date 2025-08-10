#include "Stack.h"
#include <iostream>

void Stack::push(int value) {
    
    count++;

    Node* newNodePtr = new Node;
    newNodePtr->value = value;

    newNodePtr->nextNodePtr = topNodePtr;
    topNodePtr = newNodePtr;

}

int Stack::pop() {

    count--;

    int value = topNodePtr->value;
    Node* delNodePtr = topNodePtr;
    topNodePtr = topNodePtr->nextNodePtr;
    
    delete(delNodePtr);
    
    return value;
}

bool Stack::empty(){
    
    if(count == 0){
        return true;
    }

    return false;

}