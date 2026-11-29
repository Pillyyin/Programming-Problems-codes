//  2. Network Monitoring Stations
#include <bits/stdc++.h>
using namespace std ;

struct TreeNode{
    int status ;
    TreeNode *left ;
    TreeNode *right ;
};

vector<TreeNode*> nodes ;

int monitor_station(){
    int count = 0 ;
    
    for(int i=nodes.size()-1;i>=0;i--){
        TreeNode *cur = nodes[i] ;
        TreeNode *Lp = cur->left ;
        TreeNode *Rp = cur->right ;
        int L_status ;
        int R_status ;

        if(Lp == nullptr){
            L_status = 2 ;
        }else{
            L_status = nodes[i]->left->status ;
        }

        if(Rp == nullptr){
            R_status = 2 ;
        }else{
            R_status = nodes[i]->right->status ;
        }

        if(L_status == 3 || R_status == 3){
            cur->status = 1 ;
            count++ ;
        }else if(L_status == 1 || R_status == 1){
            cur->status = 2 ;
        }else{
            cur->status = 3 ;
        }

    }   

    if(nodes[0]->status == 3){     //  root == 3
        count++ ;
    }

    return count ;

}

int main(){

    freopen("testcase2.txt", "r", stdin);   
    freopen("output2.txt", "w", stdout); 

    int T ;
    cin >> T ;
    cin.ignore(numeric_limits<streamsize>::max(),'\n') ;

    while(T--){

        string level_order ;
        getline(cin, level_order) ;

        stringstream ss(level_order) ;
        string token ;
        vector<char> arr ;
        
        while(getline(ss, token, ',')){
            arr.push_back(token[0]) ;
        }

        queue<TreeNode*> q ;

        //  root
        TreeNode* p = new TreeNode ;
        p->left = nullptr ;
        p->right = nullptr ;
        nodes.push_back(p) ;
        q.push(p) ;    

        //  build tree
        for(int i=1;i<arr.size();i+=2){
            
            if(!q.empty()){
                p = q.front() ;
                q.pop() ;
            }else{
                break ;
            }
            
            
            if(arr[i] == '0'){
                TreeNode *lp = new TreeNode ;
                lp->left = nullptr ;
                lp->right = nullptr ;
                p->left = lp ;
                nodes.push_back(lp) ;
                q.push(lp) ;
            }

            if(i + 1 >= arr.size()) break; 

            if(arr[i+1] == '0'){
                TreeNode *rp = new TreeNode ;
                rp->left = nullptr ;
                rp->right = nullptr ;
                p->right = rp ;
                nodes.push_back(rp) ;
                q.push(rp) ;
            }

        }

        cout << monitor_station() << "\n" ;

        for(int i=0;i<nodes.size();i++){
            delete(nodes[i]) ;
        }
        
        nodes.clear() ;
    }

}