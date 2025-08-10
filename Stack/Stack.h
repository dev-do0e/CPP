//int 형 Stack

class Stack {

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