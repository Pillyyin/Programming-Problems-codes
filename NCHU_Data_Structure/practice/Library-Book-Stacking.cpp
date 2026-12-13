//  Library Book Stacking
//  題意：書依序送來，要疊成好幾堆。之後書只能從每一堆的頂端、依字母順序拿走，
//        所以每一堆「由上往下」的字母必須遞增（同字母可以疊在一起）。求最少要幾堆。
//  想法（貪心）：新書 c 放到「第一個頂端 >= c」的那一堆；都放不下才開新的一堆。
//        每一堆只需要記「頂端字母」，存在 vector<char> st 裡。
//  輸入：每行一個大寫字串，讀到 "end" 結束。輸出：Case 編號: 最少堆數
//  複雜度：每本書最多掃過所有堆，O(n × 堆數)
#include <bits/stdc++.h>
using namespace std ;

int main(){
    string s ;          //  這一筆測資的書（一個字母一本）
    int count = 0 ;     //  Case 編號

    while(cin >> s){

        vector<char> st ;   //  st[i] = 第 i 堆最上面那本書的字母（每筆測資重新開）

        if(s == "end"){     //  先判斷結束，再 count++，Case 編號才不會多 1
            break ;
        }

        count++ ;

        for(char c : s){    //  一本一本放
            bool put = false ;  //  判斷放不進去（有沒有放進某一堆）
            for(int i=0;i<(int)st.size();i++){     //  從第 0 堆開始找
                if(c <= st[i]){     //  頂端 >= c 才能放（用 <=，同字母可以疊）
                    st[i] = c ;     //  放上去之後，這一堆的頂端變成 c
                    put = true ;
                    break ;         //  只放第一個放得下的堆
                }
            }

            if(!put){           //  放不進去st.push_back（每一堆的頂端都比 c 小，開新的一堆）
                st.push_back(c) ;
            }
        }


        //  堆數就是答案
        cout << "Case " << count << ": " << st.size() << "\n" ;

    }
}
