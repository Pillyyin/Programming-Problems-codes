//  Robot-Assembly-Sequence
//  題意：source 的字母依序送進 stack，可以隨時 push（i）或 pop（o），pop 出來的順序要等於 target。
//        依字典序列出所有可行的 i / o 序列。
//  想法（回溯 DFS）：狀態是「推了幾個、彈了幾個、stack 長什麼樣」。
//        每一層先試 i 再試 o，輸出自然就是字典序；只有頂端正好等於 target[pop_times] 才 pop（剪枝）。
//        遞迴回來後要把 stack 和 record 都還原，下一個分支才會看到正確的狀態。
//  規定：stack 一定要用 linked list（Node / Stack），用陣列或 STL stack 會 0 分。
//  輸入：多筆測資讀到 EOF，每筆兩行 source、target。輸出：[ 每組答案一行 ]
#include <bits/stdc++.h>
using namespace std ;

string source, target ;     //  題目給的兩個字串

//  stack 的節點（題目規定的結構，加了 val 欄位存字母）
struct Node{
    char val ;
    Node *next ;    //  指向下面那一個節點
};


//  stack（題目規定的結構），top 指向最上面的節點，空的時候是 nullptr
struct Stack{
    Node *top ;
};

//  建Stack功能(push跟pop)
//  push：新節點接在 top 前面，變成新的 top
void push_Stack(Stack* st, char c){
    Node *p = new Node ;
    p->val = c ;
    p->next = st->top ;
    st->top = p ;
}


//  pop：拿掉 top，回傳它的字母（呼叫前要先確定 stack 不是空的）
char pop_Stack(Stack *st){
    char val ;
    Node *tmp = st->top ;
    val = tmp->val ;
    st->top = st->top->next ;
    delete(tmp) ;
    return val ;
}

//  判斷source跟target字母是不是一樣(用字母表為0判斷)
//  source 的字母 +1、target 的字母 -1，最後全部是 0 才代表字母種類和數量都一樣
bool same_letter(const string& a, const string& b){
    int alphabet[26] = {0} ;
    for(int i=0;i<a.size();i++) alphabet[a[i] - 'a'] ++ ;
    for(int i=0;i<b.size();i++) alphabet[b[i] - 'a'] -- ;
    for(int i=0;i<26;i++){
        if(alphabet[i] != 0) return false ;
    }

    return true ;
}


//  push_times：source 已經推了幾個；pop_times：已經彈出幾個（也就是 target 對到第幾個）
//  record：目前走過的 i / o 序列
void DFS(int push_times, int pop_times, Stack* st, string& record ){
    //  輸出（target 全部組好了：每個字母中間空一格印出 record）
    if(pop_times == (int)source.size()){
        for(int i=0;i<(int)record.size();i++){
            if(i > 0) cout << " " ;
            cout << record[i] ;
        }
        cout << "\n" ;
        return ;
    }

    //  選擇 1：i（先試，確保字典序）
    if(push_times < (int)source.size()){
        push_Stack(st, source[push_times]) ;
        record.push_back('i') ;
        DFS(push_times + 1, pop_times, st, record) ;
        pop_Stack(st) ;     //  還原（把剛剛推進去的拿出來）
        record.pop_back() ; //  還原
    }


    //  選擇 2：o（stack 不空，而且頂端要等於下一個目標字母）
    if(st->top != nullptr && st->top->val == target[pop_times]){
        char tmp = st->top->val ;   //  先記住要彈出的字母，回來時才能推回去
        pop_Stack(st) ;
        record.push_back('o') ;
        DFS(push_times, pop_times + 1, st, record) ;
        push_Stack(st, tmp) ;   //  還原（把彈出的字母推回去）
        record.pop_back() ;     //  還原
    }
}

int main(){
    Stack st ;
    string record = "" ;
    while(cin >> source){       //  讀到 EOF 結束
        cin >> target ;

        int push_times = 0 ;
        int pop_times = 0 ;
        st.top = nullptr ;      //  每筆測資的 stack 從空的開始

        cout << "[" << "\n" ;
        if((int)source.size() != (int)target.size()){   //  大小不同（不可能組出來）
            cout << "]" << "\n" ;
        }else if(!same_letter(source, target)){         //  字母不同（不可能組出來）
            cout << "]" << "\n" ;
        }else{
            DFS(push_times, pop_times, &st, record) ;   //  列出所有可行的序列
            cout << "]" << "\n" ;
        }

    }
}
