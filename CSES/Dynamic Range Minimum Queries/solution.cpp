
/*

Dynamic Range Minimum Queries

Time limit: 1.00 s
Memory limit: 512 MB

Given an array of n integers, your task is to process q queries of the following types:

1. update the value at position k to u
2. what is the minimum value in range [a,b]?

Input

The first input line has two integers n and q: the number of values and queries.
The second line has n integers x_1,x_2,\dots,x_n: the array values.
Finally, there are q lines describing the queries. Each line has three integers: either "1 k u" or "2 a b".

Output

Print the result of each query of type 2.

Constraints

1 <= n,q <= 2 \cdot 10^5
1 <= x_i, u <= 10^9
1 <= k <= n
1 <= a <= b <= n

Example

Input:

8 4
3 2 4 5 1 1 5 3
2 1 4
2 5 6
1 2 3
2 1 4

Output:

2
1
3

*/

#include <vector>
#include <iostream>
#include <climits>

class segmented_tree {
private:
    std::vector<int> tree;
    std::vector<int> nums;
    int n;

    void build(std::vector<int> &tree, int parent, int left, int right) {
        if (left == right) {
            tree[parent] = nums[left];
            return;
        }

        int m = (left + right) / 2;

        build(tree, 2 * parent + 1, left, m);
        build(tree, 2 * parent + 2, m + 1, right);

        tree[parent] = std::min(tree[2 * parent + 1], tree[2 * parent + 2]);
    }

    int min(int parent, int tl, int tr, int left, int right) {
        if (left <= tl && tr <= right) {
            return tree[parent];
        }

        if (tl > right || tr < left) {
            return INT_MAX;
        }

        int m = (tl + tr) / 2;

        return std::min(
            min(2 * parent + 1, tl, m, left, right),
            min(2 * parent + 2, m + 1, tr, left, right)
        );
    }

    void update(int parent, int tl, int tr, int value, int index) {
        if (index == tl && index == tr) {
            tree[parent] = value;
            nums[index] = value;
            return;
        }

        if (tl > index || tr < index) {
            return;
        }

        int m = (tl + tr) / 2;

        update(2 * parent + 1, tl, m, value, index);
        update(2 * parent + 2, m + 1, tr, value, index);

        tree[parent] = std::min(
            tree[2 * parent + 1],
            tree[2 * parent + 2]
        );
    }
public:
    segmented_tree(std::vector<int> &nums) {
        this->nums = nums;
        this->n = nums.size();

        this->tree = std::vector<int>(4 * n + 1, INT_MAX);

        build(tree, 0, 0, n - 1);
    }

    int min(int left, int right) {
        return min(0, 0, n - 1, left, right);
    }

    void update(int value, int index) {
        update(0, 0, n - 1, value, index);
    }
};

int main() {
    int n, k;
    
    std::cin >> n >> k;

    std::vector<int> nums(n, 0);

    for (int i = 0; i < n; ++i) {
        std::cin >> nums[i];
    }

    int t;
    segmented_tree tree(nums);

    while (std::cin >> t >> n >> k) {
        if (t == 1) {
            tree.update(k, n - 1);
        } else if (t == 2) {
            std::cout << tree.min(n - 1, k - 1) << std::endl;
        }
    }

    return 0;
}