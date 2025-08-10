//int 형 Queue

class Queue {

    public :
        void push(int value);
        int pop();
        bool empty();

    private : 
        struct Node {
            int value;
            Node* nextNodePtr = nullptr;
        };

        int count = 0;

        Node* topNodePtr = nullptr;
        
};