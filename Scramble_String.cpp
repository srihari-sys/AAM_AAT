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
