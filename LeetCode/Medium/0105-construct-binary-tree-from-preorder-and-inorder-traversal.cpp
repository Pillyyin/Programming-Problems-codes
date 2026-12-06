/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        TreeNode* root = new TreeNode(preorder[0]) ;
        int k = 0 ;
        while(inorder[k] != preorder[0]) k++ ;  //  find how many node in root left subtree
        root->left = buildTree(preorder + 1, inorder) ;
        root->right = buildTree(preorder + 1 + k, inorder + k + 1) ;

        return root ;
    }
};