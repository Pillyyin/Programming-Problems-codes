//  4. Guide The Fox Home

#include <bits/stdc++.h>
using namespace std ;

vector<vector<tuple<int, int, long long>>> adj ;  //  tuple <vertex, color, price>
vector<long long> dist ;
priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<tuple<long long, int, int>>> pq ;    //  <price, vertex, color> (min-heap)
vector<map<int, long long>> sum ;   //  <color, cost sums>
vector<map<int, long long>> dist2 ; //  dist2[v][c] = min cost of owing state (v, c)

int main(){

    freopen("testcase4.txt", "r", stdin) ;
    freopen("output4.txt", "w", stdout) ;

    ios::sync_with_stdio(false) ;   
    cin.tie(nullptr) ;

    int T, N, M ;
    cin >> T ;
    
    while(T--){
        cin >> N >> M ;
        
        //  initialize
        adj.assign(N + 1, {}) ;
        dist.assign(N + 1, LLONG_MAX) ;
        dist[1] = 0 ;
        dist2.assign(N + 1,{}) ;
        pq.push({0, 1, 0}) ;
        sum.assign(N + 1, {}) ;
        int A, B, C, P ;

        //  input
        while(M--){
            cin >> A >> B >> C >> P ;
            adj[A].push_back({B, C, P}) ;
            adj[B].push_back({A, C, P}) ;
            sum[A][C] += P ;
            sum[B][C] += P ;
        }

        
        //  Dijkstra
        while (!pq.empty()){

            auto [d, u, color] = pq.top() ;   //  <price, vertex, color(0 = normal)>
            pq.pop() ;

            if(color == 0){     //  normal
                
                if(d > dist[u]) continue ;

                for(auto [v, c, p] : adj[u]){
                    //  method A : change the color of next path, B : change the color of others
                    long long cost =  min(p, sum[u][c] - p) ;   //  delete the one to move or others
                    
                    if(d + cost < dist[v]){
                        dist[v] = d + cost ;
                        pq.push({dist[v], v, 0}) ;
                    }

                    //  method C : Two consecutive rides of the same color; take the rides first, then settle the payment.
                    if(dist2[v].count(c) == 0 || d < dist2[v][c]){
                        dist2[v][c] = d ;                   //  pay nothing now
                        pq.push({d, v, c}) ;                //  owing state (v, c)
                    }
                }
            }else{              //  came by a road of this color without paying

                if(d > dist2[u][color]) continue ;

                for(auto [v, c, p] : adj[u]){
                    if(c != color) continue ;       //  only roads of the same color

                    long long cost = sum[u][c] - p ;   //  only method B (also pays the road we came by)

                    if(d + cost < dist[v]){
                        dist[v] = d + cost ;
                        pq.push({dist[v], v, 0}) ;
                    }
                }
            }
            
        }




        if(dist[N] == LLONG_MAX) cout << -1 << "\n" ;
        else cout << dist[N] << "\n" ;
        
        

    }
}