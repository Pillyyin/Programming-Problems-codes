//  Guide The Fox Home

#include <bits/stdc++.h>
using namespace std ;

vector<vector<tuple<int, int, long long>>> adj ;  //  tuple<vertex, color, price>

int main(){
    int T, N, M ;
    cin >> T ;
    
    while(T--){
        cin >> N >> M ;

        adj.assign(N + 1, {}) ;
        int A, B, C, P ;

        while(M--){
            cin >> A >> B >> C >> P ;
            adj[A].push_back({B, C, P}) ;
            adj[B].push_back({A, C, P}) ;
        }


    }
}