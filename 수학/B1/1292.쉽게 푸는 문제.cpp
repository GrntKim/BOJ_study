#include <iostream>

using namespace std;

int sum[1100];

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b;
    cin >> a >> b;

    int cnt = 1;
    for (int i = 0; i < b; i++) {
        for (int j = 0; i < b && j < cnt; j++) {
            sum[i+1] = sum[i] + cnt;
            i++;
        }
        i--;
        cnt++;
    }

    cout << sum[b] - sum[a-1] << '\n';
    
    return 0;
}