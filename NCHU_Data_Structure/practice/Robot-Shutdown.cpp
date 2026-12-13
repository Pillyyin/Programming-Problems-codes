//  Robot Shutdown
//  題意：m 台機器人圍成一圈，順時針一台一台檢查。系統記得「上一台」的值，
//        若 gcd(上一台, 這一台) == 1 就把這一台關掉，並清空記憶，從下一台繼續。
//        一直繞到再也關不掉為止。輸出關掉的台數 k，以及依序被關掉的原始位置。
//  想法：用雙向環狀鏈結串列模擬，刪除只要改兩條指標。
//        memory      ：上一台的值，-1 代表記憶是空的（剛開始或剛刪過），這時不比較
//        count_loop  ：連續幾次檢查都沒刪；到 m + 1 次代表整圈都比過了，可以停
//  規定：一定要用 Node{order, num, next, prev} 和 LinkedList{head}，用陣列會 0 分。
//  輸入：T 筆測資，每筆先給 m，再給 m 個值。輸出：k 和位置（每個前面一個空白）
#include <bits/stdc++.h>
using namespace std ;

//  一台機器人
struct Node{
    int order, num ;        //  order：原始位置（從 1 開始，輸出用）；num：機器人的值（算 gcd 用）
    Node *next, *prev ;     //  順時針的下一台、上一台
};

//  雙向環狀串列，head 是起點；head == nullptr 代表全部刪光了
struct LinkedList{
    Node *head ;
};


//  接在尾巴（環狀串列的尾巴就是 head->prev，不用另外存 tail）
void insert_DBLL(LinkedList *DBLL, int num, int order){
    Node* p = new Node ;
    p->num = num ;
    p->order = order ;

    if(DBLL->head == nullptr){          //  插入第一個（自己接成一圈）
        DBLL->head = p ;
        p->next = p ;
        p->prev = p ;
    }else{                              //  插在「原本的尾巴」和 head 中間
        p->next = DBLL->head ;
        p->prev = DBLL->head->prev ;
        DBLL->head->prev->next = p ;    //  原本的尾巴改成指向新節點
        DBLL->head->prev = p ;          //  最後才改 head->prev（前面兩行還要用到原本的尾巴）
    }


}

//  刪掉 del 這個節點，回傳它的原始位置
int delete_DBLL(LinkedList* DBLL, Node* del){
    int order = del->order ;    //  先存起來，delete 之後就讀不到了

    if(del->next == del){   //  只剩一個（刪完串列就空了）
        DBLL->head = nullptr ;
        delete del ;
        return order ;
    }

    if(del == DBLL->head){    //  刪掉head（head 先往後移，否則會指向被刪掉的記憶體）
        DBLL->head = del->next ;
    }

    //  前後接回去
    del->prev->next = del->next ;
    del->next->prev = del->prev ;
    delete(del) ;
    return order ;
}

int main(){
    int T ;         //  測資筆數
    cin >> T ;

    LinkedList DBLL ;

    while(T--){
        int m, n ;  //  m：機器人台數（之後代表「圈中還剩幾台」）；n：讀入值的暫存變數
        cin >> m ;

        DBLL.head = nullptr ;   //  每筆測資把串列清空

        for(int i=1;i<m+1;i++){    //  i即為原始位置
            cin >> n ;
            insert_DBLL(&DBLL, n, i) ;
        }

        Node* p = DBLL.head ;   //  p：目前檢查到哪一台
        int memory = -1, count_loop = 0, k = 0 ;    //  memory:上一台num, count_loop:連續幾次沒刪, k:刪幾台
        string pos ;    //  計位置（被刪的原始位置，每個前面加一個空白）

        //  連續 m + 1 次沒刪（整圈都比過了），或全部刪光，就停
        while(count_loop < m + 1 && DBLL.head != nullptr){
            Node* tmp = p->next ;   //  先存下一台（p 可能被刪掉）
            //  有記憶，而且 gcd 是 1 → 關掉這一台（兩個條件要用 &&，不能用逗號）
            if(memory != -1 && gcd(p->num, memory) == 1){
                //  紀錄被刪的原位置
                pos += " " ;
                pos += to_string(p->order) ;

                delete_DBLL(&DBLL, p) ;
                k++ ;
                count_loop = 0 ;    //  有刪，重計次數
                m-- ;               //  圈中少一台
                memory = -1 ;       //  記憶體清空
            }else{                  //  沒刪：記住這一台的值
                memory = p->num ;
                count_loop++ ;
            }
            p = tmp ;               //  前進到下一台
        }

        cout << k << pos << "\n" ;  //  例如 "2" + " 2 3"
    }
}
