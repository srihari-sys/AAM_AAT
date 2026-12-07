# Scramble String (Dynamic Programming)

A C++ solution to the **Scramble String** problem using **Top-Down Dynamic Programming (Memoization)** with sorting-based anagram pruning.

## Problem Statement

Given two strings `A` and `B` of the same length, determine if `B` is a scrambled string of `A`.

A string can be represented as a binary tree by recursively partitioning it into two non-empty substrings. To scramble the string, you may choose any non-leaf node and swap its two children.

- **Output:** `1` if `B` is a scrambled string of `A`, otherwise `0`.
- **Constraints:** `1 <= len(A), len(B) <= 50`

## Approach

1. **Base Case:** If `a == b`, return `true`.
2. **Memoization:** Store solved subproblems in an `unordered_map<string, bool>` using the key `a + "#" + b` to avoid recomputing overlapping subproblems.
3. **Anagram Pruning:** Sort copies of both substrings. If their sorted forms differ, they cannot be scrambles of each other—return `false` immediately.
4. **Recursive Split:** Try every split position `k` from `1` to `n - 1` and check both cases:
   - **No Swap:** `a[0..k-1]` matches `b[0..k-1]` AND `a[k..n-1]` matches `b[k..n-1]`
   - **Swap:** `a[0..k-1]` matches `b[n-k..n-1]` AND `a[k..n-1]` matches `b[0..n-k-1]`

## Complexity Analysis

- **Time Complexity:** $O(n^4 \log n)$ (due to $O(n^3)$ unique substring states, $O(n)$ splits, and $O(n \log n)$ sorting per state).
- **Space Complexity:** $O(n^4)$ (storing substring keys in the memoization map).

## Implementation (C++)

```cpp
unordered_map<string, bool> dp;

bool solve(string a, string b) {
    if (a == b) return true;

    string key = a + "#" + b;
    if (dp.find(key) != dp.end()) return dp[key];

    int n = a.size();
    string x = a, y = b;
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    if (x != y) return dp[key] = false;

    for (int k = 1; k < n; k++) {
        if (solve(a.substr(0, k), b.substr(0, k))
            solve(a.substr(k), b.substr(k)))
            return dp[key] = true;

        if (solve(a.substr(0, k), b.substr(n - k)) &&
            solve(a.substr(k), b.substr(0, n - k)))
            return dp[key] = true;
    }

    return dp[key] = false;
}

int Solution::isScramble(const string A, const string B) {
    if (A.size() != B.size()) return 0;
    return solve(A, B) ? 1 : 0;


## Test Cases & Output Screenshots

| Test Case | Input `A` | Input `B` | Output |
| :--- | :--- | :--- | :---: |
| **Case 1** | `phqtrnilf` | `ilthnqrpf` | `0` |
| **Case 2** | `hello` | `oelhl` | `1` |
| **Case 3** | `world` | `world` | `1` |

### Test Case 1 (`phqtrnilf`, `ilthnqrpf` -> `0`)
```<img width="455" height="202" alt="image" src="https://github.com/user-attachments/assets/d5aa9dee-c993-446c-b72c-43a24b372d26" />

### Test Case 2 (`hello`, `oelhl` -> `1`)
<img width="455" height="198" alt="image" src="https://github.com/user-attachments/assets/34f64146-55e3-475a-b231-d28237163bf4" />


### Test Case 3 (`world`, `world` -> `1`)
<img width="455" height="207" alt="image" src="https://github.com/user-attachments/assets/e54c5bdc-b91d-4236-bc9e-00831e8c8643" />
