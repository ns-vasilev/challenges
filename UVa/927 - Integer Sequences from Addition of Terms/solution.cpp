/*

927 - Integer Sequences from Addition of Terms

Time limit: 3.000 seconds

We consider sequences formed from the addition of terms of a given sequence. Let {a_n}, n = 1, 2, 3, ..., be an arbitrary sequence of integer numbers; d a positive integer. We construct another sequence {b_m}, m = 1, 2, 3, ..., by defining b_m as consisting of n × d occurrences of the term a_n:

b_1 = a_1, ..., a_1 (d occurrences of a_1), b_2 = a_2, ..., a_2 (2d occurrences of a_2), b_3 = a_3, ..., a_3 (3d occurrences of a_3), ...

For example, if a_n = n, and d = 1,then the resulting sequence {b_m} is:

1 (b_1), 2, 2 (b_2), 3, 3, 3 (b_3), 4, 4, 4, 4 (b_4), ...

Given a_n and d we want to obtain the corresponding k-th integer in the sequence {b_m}. For example, with a_n = n and d = 1 we have 3 for k = 6; we have 4 for k = 7. With a_n = n and d = 2, we have 2 for k = 6; we have 3 for k = 7.

Input

The first line of input contains C (0 < C < 100), the number of test cases that follows.
Each of the C test cases consists of three lines:

1. The first line represents a_n — a polynomial in n of degree i with non-negative integer coefficients in increasing order of the power:

a_n = c_0 + c_1 n + c_2 n^2 + c_3 n^3 + ... + c_i n^i

where c_j ∈ N_0, j = 0, ..., i. This polynomial a_n is codified by its degree i followed by the coefficients c_j, j = 0, ..., i. All the numbers are separated by a single space.

2. The second line is the positive integer d.

3. The third line is the positive integer k.

It is assumed that the polynomial a_n is a polynomial of degree less or equal than 20 (1 ≤ i ≤ 20) with non-negative integer coefficients less or equal than 10000 (0 ≤ c_j ≤ 10000, j = 0, ..., i); 1 ≤ d ≤ 100000; 1 ≤ k ≤ 1000000.

Output

The output is a sequence of lines, one for each test case. Each of these lines contains the k-th integer in the sequence {b_m} for the corresponding test case. This value is less or equal than 2^63 − 1.

Sample Input

2
4 3 0 0 0 23
25

*/

#include <iostream>

int main() {
    int c = 0;
    std::cin >> c;

    while (c--) {
        int deg;
        long long c[21], d, k;

        std::cin >> deg; 

        for (int j = 0; j <= deg; ++j) {
            std::cin >> c[j];
        }

        std::cin >> d >> k;

        long long n = 0, total = 0;

        while (total < k) {
            n++;
            total += n * d;
        }

        long long res = 0;
        for (int j = deg; j >= 0; j--) {
            res = res * n +c[j];
        }

        std::cout << res << "\n";
    }

    return 0;
}