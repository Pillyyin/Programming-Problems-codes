//  Collectible Card Trading
//  題意：知道每天的卡片價格，最多交易 k 次（一次 = 買一張再賣掉，手上最多一張），求最大利潤。
//  想法（DP）：每一筆交易用兩個狀態
//        hold[i]    ：第 i 筆交易「已經買了、還沒賣」時，手上的最多錢
//        no_card[i] ：已經完成 i 筆交易（手上沒卡）時，手上的最多錢
//        每天價格 p 進來，對 i = 1..k 更新：
//        買：hold[i]    = max(hold[i],    no_card[i-1] - p)   從「完成 i-1 筆」花 p 買進
//        賣：no_card[i] = max(no_card[i], hold[i] + p)        從「持卡中」賣掉拿回 p
//  輸入：多筆測資讀到 EOF，每筆一行 k，下一行是個數不固定的價格。輸出：no_card[k]
//  複雜度：O(天數 × k)
#include <bits/stdc++.h>
using namespace std ;

int main(){
    int k ;             //  最多交易幾次
    string line ;       //  一整行的價格
    //  cin >> ws 先跳過 k 後面的換行，再用 getline 讀整行價格；讀不到（EOF）就結束
    while(cin >> k && getline(cin >> ws, line)){

        stringstream ss(line) ;     //  用 stringstream 把這一行一個一個拆出價格

        vector<int> hold(k + 1, -10001) ;   //  -10001：比任何可能的值都小，代表「還不可能持卡」（不能設 0）
        vector<int> no_card(k + 1, 0) ;     //  還沒交易，錢是 0
        int p ;             //  當天價格

        while(ss >> p){     //  邊讀價格邊做 DP，不用先存進陣列
            for(int i=1;i<=k;i++){
                hold[i] = max(hold[i], no_card[i-1] - p) ;     //  買：不動，或用完成 i-1 筆的錢買進
                no_card[i] = max(no_card[i], hold[i] + p) ;    //  賣：不動，或把手上的卡賣掉
            }
        }

        cout << no_card[k] << "\n" ;    //  完成最多 k 筆交易後的最大利潤
    }
}
