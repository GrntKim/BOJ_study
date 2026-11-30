#include <iostream>

using namespace std;

int t[20];
int p[20];
int dp[20];

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> t[i] >> p[i];

    for (int i = n; i >= 1; i--) {
        if (i + t[i] > n+1) dp[i] = dp[i+1];
        else dp[i] = max(dp[i+1], p[i] + dp[i + t[i]]);
    }

    cout << dp[1] << '\n';

    return 0;
}