/*

Dynamic Range Sum Queries

Time limit: 1.00 s Memory limit: 512 MB

Given an array of n integers, your task is to process q queries of the following types:

update the value at position k to u
what is the sum of values in range [a,b]?

Input

The first input line has two integers n and q: the number of values and queries.
The second line has n integers x_1,x_2,...,x_n: the array values.
Finally, there are q lines describing the queries. Each line has three integers: either "1 k u" or "2 a b".

Output
Print the result of each query of type 2.

Constraints

1 <= n,q <= 2 * 10^5
1 <= x_i, u <= 10^9
1 <= k <= n
1 <= a <= b <= n

Example

Input:
8 4
3 2 4 5 1 1 5 3
2 1 4
2 5 6
1 3 1
2 1 4

Output:
14
2
11

*/

#include <iostream>
#include <vector>

class segment_tree {
private:
    std::vector<long long> tree;
    std::vector<int> arr;
    int n;

    void build(std::vector<int>& nums, int p, int l, int r) {
        if (l == r) {
            tree[p] = nums[l];
            return;
        }
        
        int m = (l + r) / 2;
        
        build(nums, 2 * p + 1, l, m);
        build(nums, 2 * p + 2, m + 1, r);
        
        tree[p] = tree[2 * p + 1] + tree[2 * p + 2];
    }
    
    long long sum(int p, int l, int r, int tl, int tr) {
        if (l <= tl && tr <= r) {
            return tree[p];
        }
        
        if (r < tl || tr < l) {
            return 0;
        }
        
        int m = (tl + tr) / 2;
        
        return sum(2 * p + 1, l, r, tl, m) + sum(2 * p + 2, l, r, m + 1, tr);
    }
    
    void update(int p, int l, int r, int index, int value) {
        if (index == l && index == r) {
            tree[p] = value;
            arr[index] = value;
            return;
        }
        
        if (index < l || r < index) {
            return;
        }
        
        int m = (l + r) / 2;
        
        update(2 * p + 1, l, m, index, value);
        update(2 * p + 2, m + 1, r, index, value);
        
        tree[p] = tree[2 * p + 1] + tree[2 * p + 2];
    }
public:
    segment_tree(std::vector<int> nums) {
        arr = nums;
        n = nums.size();
        
        tree = std::vector<long long>(4 * n + 1, 0);
        
        build(nums, 0, 0, n - 1);
    }
    
    long long sum(int l, int r) {
        return sum(0, l, r, 0, n - 1);
    }
    
    void update(int index, int value) {
        update(0, 0, n - 1, index, value);
    }
};

int main() {
    int n, q;
    
    std::cin >> n >> q;
    
    std::vector<int> nums(n);
    
    for (int i = 0; i < n; ++i) {
        std::cin >> nums[i];
    }
    
    segment_tree tr(nums);
    
    while (q--) {
        int a, b, c;
        
        std::cin >> a >> b >> c;
        
        if (a == 1) {
            tr.update(b - 1, c);
        } else if (a == 2) {
            std::cout << tr.sum(b - 1, c - 1) << '\n';
        }
    }
    
    return 0;
}