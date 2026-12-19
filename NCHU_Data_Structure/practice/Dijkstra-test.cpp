//  pseudo code
void shortestpath(int v, int cost[][MAX_VERTICES], int distance[], int n, short int found[]){
    int i, u, w ;

    for(int i=0;i<n;i++){       //  initialize
        found[i] = false ;
        distance[i] = cost[v][i] ;
    }

    found[v] = true ;
    distance[v] = 0 ;


    for(i=0;i<n-2;i++){
        u = choose(distance, n, found) ;
        found[u] = true ;

        for(w=0;w<n;w++){
            if(!found[w]){
                if(distance[u] + cost[u][w] < distance[w]){
                    distance[w] = distance[u] + cost[u][w] ;
                }
            }
            
        }
    }
}

int choose(int distance[], int n, short int found){
    int i, min, minpos ;
    
    min = INT_MAX ;
    minpos = -1 ;

    for(int i=0;i<n;i++){
        if(distance[i] < min && !found[i]){
            min = distance[i] ;
            minpos = i ;
        }
    }

    return minpos ;

}