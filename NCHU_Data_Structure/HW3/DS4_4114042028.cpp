//  Guide The Fox Home

#include <bits/stdc++.h>
using namespace std ;

vector<vector<tuple<int, int, long long>>> adj ;  //  tuple <vertex, color, price>
vector<int> dist(N+1, INT_MAX) ;
priority_queue<tuple<int, int, long long>, vector<tuple<int, int, long long>, greater<tuple<int, int, long long>>> ;    //  min-heap

int main(){
    int T, N, M ;
    cin >> T ;
    
    while(T--){
        cin >> N >> M ;

        //  initialize
        adj.assign(N + 1, {}) ;
        dist[1] = 0 ;
        int A, B, C, P ;

        while(M--){
            cin >> A >> B >> C >> P ;
            adj[A].push_back({B, C, P}) ;
            adj[B].push_back({A, C, P}) ;
        }

        
        //  Dijkstra
        for(auto [v, c, p] : adj[u]){
            
        }


    }
}