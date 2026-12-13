//  Connected Islands
//  題意：m × n 的地圖，'1' 是陸地、'0' 是海。上下左右和斜角（共 8 個方向）相連的陸地算同一座島，
//        求島的數量。
//  想法（DFS 淹水法）：掃過每一格，遇到 '1' 就讓島數 +1，再用 DFS 把整座島改成 '0'，
//        這樣同一座島之後不會再被算一次，也不需要另外開 visited 陣列。
//  輸入：多筆測資，每筆先給 m n，再給 m 行字串；m == 0 時結束。輸出：每筆的島數
//  複雜度：O(m × n)，每一格最多被淹一次
#include <bits/stdc++.h>
using namespace std;

int m, n ;                  //  地圖的列數、行數
vector<string> region ;     //  用字串（每一列讀成一個 string，region[row][col] 就是一格）
//  8 個方向的位移：第 i 個方向是 (row + move_x[i], col + move_y[i])，兩個陣列要成對
int move_x[8] = {-1, 0, 1, 1,  1,  0, -1, -1} ;
int move_y[8] = { 1, 1, 1, 0, -1, -1, -1,  0} ;

//  把 (row, col) 所在的整座島淹掉（全部改成 '0'）
void dfs(int row, int col){

    //  超過邊界( < 0 和 >= row(col) )或海('0')
    //  出界檢查要寫在 region[row][col] 之前，|| 會短路，才不會存取到界外
    if(row < 0 || col < 0 || row >= m || col >= n || region[row][col] == '0'){
        return ;
    }

    //  跑過變 '0'（等於標記走過了）
    region[row][col] = '0' ;

    //  八方向都DFS（往 8 個鄰居遞迴，鄰居是海或出界會在上面直接 return）
    for(int i=0;i<8;i++){
        int next_x = row + move_x[i] ;
        int next_y = col + move_y[i] ;
        dfs(next_x, next_y) ;
    }

}


int main(){

    //  考場上檔名要改成題目規定的
    freopen("testcase.txt", "r", stdin) ;
    freopen("output.txt", "w", stdout) ;

    while(cin >> m >> n){

        if(m == 0) break ;      //  m == 0 代表輸入結束

        int island = 0 ;        //  島的數量
        region.assign(m, "") ;  //  每筆測資重設成 m 列

        for(int i=0;i<m;i++){
            cin >> region[i] ;  //  字元之間沒有空白，整列直接讀成 string
        }

        //  雙層迴圈掃每一格：遇到還沒淹掉的陸地，就是一座新的島
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(region[i][j] == '1'){
                    island++ ;
                    dfs(i, j) ;     //  把這座島整個淹掉
                }
            }
        }

        cout << island << "\n" ;
    }
}
