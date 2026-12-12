//  3. Campus Patrol Routes

#include <bits/stdc++.h>
using namespace std ;

const int MAXN = 200005 ;
const int LOG = 18 ;                 

vector<int> adj[MAXN] ;              //  main route
int up[LOG][MAXN] ;                  //  up[k][v] = v 往上走 2^k 層會到哪個點
int dep[MAXN] ;                      //  dep[v] = v 在第幾層 (1 號點是第 0 層)
int order_[MAXN] ;                   //  BFS order
bool visited[MAXN] ;

long long pass_cnt[MAXN] ;           //  pass_cnt[v] = number of paths using road (v, parent of v)
long long top_cnt[MAXN] ;            //  top_cnt[c] = number of paths that turn at parent of c and go into c

long long C2(long long x){           //  choose 2 from x
    return x * (x - 1) / 2 ;
}

//  v ~ d 
int jump(int v, int d){
    for(int k=0;k<LOG;k++){
        if(d & (1 << k)){
            v = up[k][v] ;
        }
    }
    return v ;
}


int meet_point(int a, int b){
    if(dep[a] < dep[b]) swap(a, b) ;
    a = jump(a, dep[a] - dep[b]) ;   
    if(a == b) return a ;

    for(int k=LOG-1;k>=0;k--){      
        if(up[k][a] != up[k][b]){
            a = up[k][a] ;
            b = up[k][b] ;
        }
    }
    return up[0][a] ;
}

int main(){

    freopen("testcase3.txt", "r", stdin) ;
    freopen("output3.txt", "w", stdout) ;

    ios::sync_with_stdio(false) ;
    cin.tie(nullptr) ;

    int T ;
    cin >> T ;

    while(T--){
        int N, M ;
        cin >> N >> M ;

        //  reset
        for(int i=1;i<=N;i++){
            adj[i].clear() ;
            visited[i] = false ;
            pass_cnt[i] = 0 ;
            top_cnt[i] = 0 ;
        }

        vector<pair<int,int>> shortcuts ;    //  secondary roads

        for(int i=0;i<M;i++){
            int u, v ;
            cin >> u >> v ;
            if(i < N - 1){
                adj[u].push_back(v) ;
                adj[v].push_back(u) ;
            }else{
                shortcuts.push_back({u, v}) ;
            }
        }

        // BFS
        int head = 0, tail = 0 ;
        order_[tail++] = 1 ;
        visited[1] = true ;
        up[0][1] = 1 ;               
        dep[1] = 0 ;

        while(head < tail){
            int u = order_[head++] ;
            for(int v : adj[u]){
                if(!visited[v]){
                    visited[v] = true ;
                    up[0][v] = u ;
                    dep[v] = dep[u] + 1 ;
                    order_[tail++] = v ;
                }
            }
        }

        
        for(int k=1;k<LOG;k++){
            for(int v=1;v<=N;v++){
                up[k][v] = up[k-1][ up[k-1][v] ] ;
            }
        }

        
        map<pair<int,int>, long long> corner_cnt ;

        for(auto &s : shortcuts){
            int a = s.first, b = s.second ;
            if(a == b) continue ;            

            int l = meet_point(a, b) ;

            
            pass_cnt[a] += 1 ;
            pass_cnt[b] += 1 ;
            pass_cnt[l] -= 2 ;

            
            int ca = 0, cb = 0 ;
            if(a != l){
                ca = jump(a, dep[a] - dep[l] - 1) ;
                top_cnt[ca]++ ;
            }
            if(b != l){
                cb = jump(b, dep[b] - dep[l] - 1) ;
                top_cnt[cb]++ ;
            }

            
            if(ca != 0 && cb != 0){
                corner_cnt[{min(ca, cb), max(ca, cb)}]++ ;
            }
        }


        for(int i=N-1;i>0;i--){
            int v = order_[i] ;
            pass_cnt[ up[0][v] ] += pass_cnt[v] ;
        }

        long long ans = 0 ;

        
        for(int v=2;v<=N;v++){
            ans += C2(pass_cnt[v]) ;
        }

        
        for(auto &p : corner_cnt){
            ans -= C2(p.second) ;
        }

        
        for(int c=2;c<=N;c++){
            int v = up[0][c] ;
            if(v == 1) continue ;          
            ans -= C2(pass_cnt[c] - top_cnt[c]) ;
        }

        cout << ans << "\n" ;
    }

}
