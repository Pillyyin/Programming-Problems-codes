//  linked queue

struct Node{
    int val ;
    Node* next ;
};


void push_queue(Node* front, Node* rear, int val){
    Node* temp = new Node ;
    temp->val = val ;
    if(*front){ //  非空
        rear->next = temp ;
        rear = temp 
    }

}
