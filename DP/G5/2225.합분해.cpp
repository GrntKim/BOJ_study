#include <iostream>

using namespace std;

int dp[205][205];

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= k; i++) {
        dp[i][0] = 1;
        for (int j = 1; j <= n; j++)
            dp[i][j] = (dp[i-1][j] + dp[i][j-1]) % 1000000000;
    }

    cout << dp[k][n] % 1000000000 << '\n';
    return 0;
}