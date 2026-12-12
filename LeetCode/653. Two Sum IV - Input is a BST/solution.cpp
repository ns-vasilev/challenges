/*

653. Two Sum IV - Input is a BST

Given the root of a binary search tree and an integer k, return true if there exist two elements in the BST such that their sum is equal to k, or false otherwise.

Example 1:

Input: root = [5,3,6,2,4,null,7], k = 9
Output: true

Example 2:


Input: root = [5,3,6,2,4,null,7], k = 28
Output: false

Constraints:

- The number of nodes in the tree is in the range [1, 10^4].
- -10^4 <= Node.val <= 10^4
- root is guaranteed to be a valid binary search tree.
- -10^5 <= k <= 10^5

*/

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
private:
    bool dfs(TreeNode* root, int k, std::unordered_set<int>& seen) {
        if (root == nullptr) {
            return false;
        }
        
        int target = k - root->val;
        
        if (seen.count(target)) {
            return true;
        }
        
        seen.insert(root->val);
        
        return dfs(root->left, k, seen) ||
              dfs(root->right, k, seen);
    }
public:
    bool findTarget(TreeNode* root, int k) {
        std::unordered_set<int> seen;
        
        return dfs(root, k, seen);
    }
};