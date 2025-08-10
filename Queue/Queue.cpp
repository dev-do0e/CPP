#include "Queue.h"
#include <iostream>

void Queue::push(int value) {

    count++;

    Node* newNodePtr = new Node;
    newNodePtr->value = value;

    newNodePtr->nextNodePtr = topNodePtr;
    topNodePtr = newNodePtr;
}

int Queue::pop() {

    //node가 하나일 때
    if(count == 1){
        count--;

        int value = topNodePtr->value;
    
        delete(topNodePtr);

        return value;
    }

    //노드가 2개 이상일 때
    count--;

    Node* nodePtr = topNodePtr;

    while(nodePtr->nextNodePtr->nextNodePtr != nullptr){
        nodePtr = nodePtr->nextNodePtr;
    }

    int value = nodePtr->nextNodePtr->value;
    
    Node* delNodePtr = nodePtr->nextNodePtr;
    delete(delNodePtr);

    nodePtr->nextNodePtr = nullptr;

    return value;
}

bool Queue::empty(){
    
    if(count == 0){
        return true;
    }

    return false;

}