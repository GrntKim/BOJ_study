#include <iostream>
#include <vector>

using namespace std;

int dp[10005];

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> coins(n);
    for (int& coin : coins) cin >> coin;

    for (int i = 1; i <= k; i++) {
        dp[i] = 1e9;
        for (const int& coin : coins) {
            if (coin <= i) {
                dp[i] = min(dp[i], dp[i-coin]+1);
            }
        }
    }

    cout << (dp[k] > 10000 ? -1 : dp[k]) << '\n';

    return 0;
}