/*

Range Update Queries

Time limit: 1.00 s
Memory limit: 512 MB

Given an array of n integers, your task is to process q queries of the following types:

1. increase each value in range [a,b] by u
2. what is the value at position k?

Input

The first input line has two integers n and q: the number of values and queries.
The second line has n integers x_1,x_2,\dots,x_n: the array values.
Finally, there are q lines describing the queries. The format of each line is either "1 a b u" or "2 k".

Output

Print the result of each query of type 2.

Constraints

1 <= n,q <= 2 \cdot 10^5
1 <= x_i, u <= 10^9
1 <= k <= n
1 <= a <= b <= n

Example

Input:

8 3
3 2 4 5 1 1 5 3
2 4
1 2 5 1
2 4

Output:

5
6

*/

#include <iostream>
#include <vector>

class fenwick_tree {
private:
    std::vector<long long> tree;
    int n;

    void build(const std::vector<long long>& nums) {
        for (int i = 1; i <= n; ++i) {
            tree[i] += nums[i - 1];

            int parent = i + (i & -i);

            if (parent <= n) {
                tree[parent] += tree[i];
            }
        }
    }

    long long sum(int x) {
        long long res = 0;

        for (; x > 0; x -= x & -x) {
            res += tree[x];
        }

        return res;
    }

public:
    fenwick_tree(const std::vector<long long>& nums) {
        n = nums.size();
        tree.assign(n + 1, 0);

        std::vector<long long> diff(n);

        diff[0] = nums[0];

        for (int i = 1; i < n; ++i) {
            diff[i] = nums[i] - nums[i - 1];
        }

        build(diff);
    }

    void update(int left, int right, long long value) {
        for (int i = left; i <= n; i += i & -i) {
            tree[i] += value;
        }

        for (int i = right + 1; i <= n; i += i & -i) {
            tree[i] -= value;
        }
    }

    long long get(int index) {
        return sum(index);
    }
};

int main() {
    int n, q;
    std::cin >> n >> q;

    std::vector<long long> nums(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> nums[i];
    }

    fenwick_tree tree(nums);

    while (q--) {
        int type;
        std::cin >> type;

        if (type == 1) {
            int a, b;
            long long u;

            std::cin >> a >> b >> u;

            tree.update(a, b, u);
        } else if (type == 2) {
            int k;
            std::cin >> k;

            std::cout << tree.get(k) << '\n';
        }
    }

    return 0;
}