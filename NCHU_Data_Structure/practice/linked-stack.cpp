//  linked-stack

struct Node{
    int val ;
    Node* next ;
};


void push_stack(Node* &top, int val){
    Node* temp = new Node ;
    temp->val = val ;
    temp->next = top ;
    top = temp ;
}

int pop_stack(Node* &top){
    if(top == nullptr) return -1 ;
    Node* temp = top;
    int val = temp->val ;
    top = temp->next ;
    delete(temp) ;
    return val ;
}