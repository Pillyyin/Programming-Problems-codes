//  Minimum Bus Transfers
//  想法：把「路線」當成圖的節點，兩條路線有共用站就連一條邊，
//        從起點站所在的路線開始做 BFS，第一次碰到經過終點站的路線就是最少轉乘
//  規定：queue 一定要用 linked list（Node / Queue）自己寫，用 STL queue 會 0 分。
//  輸入：T 筆測資，每筆 N R，接著 R 條路線（每條以 0 結尾），最後是起點站 A、終點站 B。
//  輸出：兩行，第一行最少轉乘次數，第二行依序搭的路線（字典序最小）；
//        A == B 輸出 0 和 0，到不了輸出 -1 和 -1。
#include <bits/stdc++.h>
using namespace std ;

int T, N, R, A, B ;     //  測資筆數、站數、路線數、起點站、終點站
//  count_route[s]      : 站 s 有幾條路線經過
//  route_list[s][1..k] : 經過站 s 的路線編號（從 1 開始存）
//  adj[r1][r2]         : 路線 r1、r2 有共用站（可互相轉乘）時為 1
//  trans[r]            : 搭到路線 r 時的轉乘次數，-1 代表還沒走過
//  last_route[r]       : BFS 中是從哪條路線轉到 r 的，0 代表 r 是起點路線
int count_route[10001], route_list[10001][101], adj[101][101], trans[101], last_route[101] ;

//  佇列節點（題目規定的結構，加了 route 欄位存路線編號）
struct Node{
    Node *next ;
    int route ;
};

//  佇列（題目規定的結構，front 取出、rear 放入）
struct Queue{
    int prev ;          //  題目給的欄位，這題沒有用到
    Node *front, *rear ;
};

//  把路線 x 放到佇列尾端
void enqueue(Queue *q, int x){
    Node *p = new Node ;
    p->route = x ;

    if(q->front == nullptr){    //  佇列原本是空的：front、rear 都指向新節點
        q->front = p ;
        q->rear = p ;
    }else{                      //  接在 rear 後面，再更新 rear
        q->rear->next = p ;
        q->rear = p ;
    }

    p->next = nullptr ;         //  新節點在最後面，後面沒有東西
}

//  從佇列前端取出一條路線，佇列是空的就回傳 -1
int dequeue(Queue *q){
    if(q->front == nullptr){
        return -1 ;
    }

    Node *tmp = q->front ;
    int route = tmp->route ;
    q->front = tmp->next ;
    delete(tmp) ;
    if(q->front ==nullptr) q->rear = nullptr ;  //  dequeue完變空（rear 也要清掉，否則指向被 delete 的節點）
    return route ;

}

//  回傳值：
//    0  -> A 和 B 是同一站
//    -1 -> 到不了
//    其他 -> 最後搭的那條路線編號（用 last_route 往回追就能得到整條序列）
int BFS(int A, int B, Queue *q){
    if(A == B) return 0 ;

    //  起點站的路線：依編號由小到大放進佇列，轉乘次數為 0
    for(int i=1;i<=count_route[A];i++){
        enqueue(q, route_list[A][i]) ;
        trans[route_list[A][i]] = 0 ;
        last_route[route_list[A][i]] = 0 ;
    }


    while(q->front != nullptr){
        int cur = dequeue(q) ;

        //  這條路線有經過終點站就找到了
        //  因為入佇列的順序就是字典序，最先取出的就是字典序最小的答案
        for(int i=1;i<=count_route[B];i++){
            if(cur == route_list[B][i]){    //  find
                return cur ;
            }
        }


        //  依編號由小到大檢查可以轉乘、而且還沒走過的路線
        for(int j=1;j<=R;j++){
            if(adj[cur][j] == 1 && trans[j] == -1){
                trans[j] = trans[cur] + 1 ;     //  多轉一次車
                last_route[j] = cur ;           //  記下是從 cur 轉過來的
                enqueue(q, j) ;
            }
        }
    }

    return -1 ;     //  queue為空(找不到)
}


//  釋放佇列裡剩下的節點
void clear(Queue *q){
    while(q->front != nullptr){
        Node *tmp = q->front ;
        q->front = q->front->next ;
        delete(tmp) ;
    }
    q->rear = nullptr ;
}

int main(){
    cin >> T ;

    while(T--){
        cin >> N >> R ;
        //  每組測資重設
        memset(count_route, 0, sizeof(count_route));
        memset(adj, 0, sizeof(adj)) ;
        memset(trans, -1, sizeof(trans)) ;  //  -1 代表還沒走過（memset 只能設 0 或 -1）


        //  讀入 R 條路線，每條以 0 結尾
        //  記錄每一站有哪些路線經過（路線依 i 遞增讀入，所以 route_list 內是由小到大）
        int id ;
        for(int i=1;i<R+1;i++){
            while(cin >> id){
                if(id == 0){
                    break ;
                }
                count_route[id]++ ;
                route_list[id][count_route[id]] = i ;
            }
        }

        cin >> A >> B ;


        //  建adj：經過同一站的任兩條路線可以互相轉乘
        for(int s=1;s<N+1;s++){     // s == stops number(id)
            for(int i=1;i<=count_route[s];i++){
                for(int j=i+1;j<=count_route[s];j++){
                    adj[route_list[s][i]][route_list[s][j]] = 1 ;
                    adj[route_list[s][j]][route_list[s][i]] = 1 ;
                }
            }
        }


        Queue q ;
        q.front = nullptr ;
        q.rear = nullptr ;

        int ans = BFS(A, B, &q) ;
        int ans_route[101] ;    //  存答案的路線序列（倒著存）
        clear(&q) ;     //  reset queue

        if(ans == 0){           //  A == B
            cout << 0 << "\n" ;
            cout << 0 << "\n" ;
        }else if(ans == -1){    //  到不了
            cout << -1 << "\n" ;
            cout << -1 << "\n" ;
        }else{
            cout << trans[ans] << "\n" ;    //  最少轉乘次數

            //  從最後一條路線沿著 last_route 往回追到起點路線（last_route 為 0 時停）
            int cur = ans ;
            int count = 0 ;
            while(cur != 0){
                ans_route[count] = cur ;
                cur = last_route[cur] ;
                count++ ;
            }

            //  倒著印出來，才會是從起點到終點的順序
            for(int i=count - 1;i>=0;i--){
                if(i == 0){
                    cout << ans_route[i] ;      //  最後一個後面不加空白
                }else{
                    cout << ans_route[i] << " " ;
                }
            }

            cout << "\n" ;
        }
    }
}
