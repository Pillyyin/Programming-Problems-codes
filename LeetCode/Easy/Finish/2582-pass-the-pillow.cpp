//  Runtime 0ms(100%), Memory 7.79MB(71.32%)
class Solution {
public:
    int passThePillow(int n, int time) {
        
        if(n > time) return time + 1 ;

        if(time  / (n - 1) % 2 == 0){
            return 1 + (time % (n - 1)) ;
        }else{
            return n - (time %  (n - 1)) ;
        }
    }
}; 