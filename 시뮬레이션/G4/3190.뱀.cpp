#include <iostream>
#include <deque>
#include <queue>
#include <utility>

using namespace std;


int n, k, l;
int board[105][105];
deque<pair<int, int>> hpos;
queue<pair<int, char>> rotate_times;

int dr[4] = {0, 1, 0, -1};
int dc[4] = {1, 0, -1, 0};

bool crashed(int r, int c) {
    if (r < 0 || r >= n || c < 0 || c >= n)
        return true;
    
    for (auto it = hpos.begin(); it != hpos.end(); it++)
        if (r == (*it).first && c == (*it).second)
            return true;

    return false;
}

bool simulate(int dir) {
    int nhr = hpos.front().first;
    int nhc = hpos.front().second;

    nhr += dr[dir];
    nhc += dc[dir];

    if (crashed(nhr, nhc))
        return false;

    hpos.push_front({nhr, nhc});
    if (board[nhr][nhc] == 1) {
        board[nhr][nhc] = 0;
    } else {
        hpos.pop_back();
    }

    return true;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    hpos.push_back({0, 0});

    cin >> n;
    cin >> k;
    for (int i = 0; i < k; i++) {
        int r, c;
        cin >> r >> c;
        board[r-1][c-1] = 1;
    }

    cin >> l;
    for (int i = 0; i < l; i++) {
        int t;
        char d;
        cin >> t >> d;
        rotate_times.push({t, d});
    }

    int t = 0;
    int dir = 0;
    while (true) {
        if (!rotate_times.empty() && t == rotate_times.front().first) {
            char d = rotate_times.front().second;
            if (d == 'D') 
                dir = (dir+1) % 4;
            else
                dir = (dir+3) % 4;
            rotate_times.pop();
        }

        t++;
        if (!simulate(dir)) break;
    }

    cout << t << '\n';

    return 0;
}