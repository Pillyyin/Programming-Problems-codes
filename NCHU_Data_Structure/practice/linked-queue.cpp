//  linked queue

struct Node{
    int val ;
    Node* next ;
};


void push_queue(Node* &front, Node* &rear, int val){
    Node* temp = new Node ;
    temp->val = val ;
    temp->next = nullptr ;
    if(front){ //  非空
        rear->next = temp ;
        rear = temp ;
    }else{      //  空
        front = temp ;
        rear = temp ;
    }

}

int pop_queue(Node* &front, Node* &rear){
    if(front == nullptr) return -1 ;
    Node* temp = front ;
    int val = front->val ;
    front = front->next ;
    if(front == nullptr) rear = nullptr ;
    delete(temp) ;
    return val ;
}
