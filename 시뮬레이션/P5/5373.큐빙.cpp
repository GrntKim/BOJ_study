#include <iostream>
#include <unordered_map>
#include <algorithm>

using namespace std;

unordered_map<char, int> face = {
    {'U', 0}, {'L', 1}, {'F', 2},
    {'R', 3}, {'B', 4}, {'D', 5}
};

char side_colors[6] = {'w', 'g', 'r', 'b', 'o', 'y'};

char cube[6][3][3];

void rotate_face_cw(char side) {
    int tmp[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            tmp[j][2-i] = cube[face[side]][i][j];
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cube[face[side]][i][j] = tmp[i][j];
        }
    }
}

void rotate_face_ccw(char side) {
    for (int i = 0; i < 3; i++)
        rotate_face_cw(side);
}

void cycle_rows(int f1, int f2, int f3, int f4, int r) {
    char tmp[3];
    copy(cube[f1][r], cube[f1][r]+3, tmp);
    copy(cube[f2][r], cube[f2][r]+3, cube[f1][r]);
    copy(cube[f3][r], cube[f3][r]+3, cube[f2][r]);
    copy(cube[f4][r], cube[f4][r]+3, cube[f3][r]);
    copy(tmp, tmp+3, cube[f4][r]);
}

void cycle_side_cw(char side) {
    if (side == 'U') { 
        // 1. U회전: tmp <- F r0 <- R r0 <- B r0 <- L r0 <- tmp
        cycle_rows(2, 3, 4, 1, 0);
    } else if (side == 'D') {
        // 2. D회전: tmp <- F r2 <- L r2 <- B r2 <- R r2 <- tmp
        cycle_rows(2, 1, 4, 3, 2);
    } else if (side == 'L') {
        // 3. L회전: tmp <- U c0 <- B c2 <- D c0 <- F c0 <- tmp

        // U->cw, B->ccw, D->cw, F->cw;
        rotate_face_cw('U');
        rotate_face_ccw('B');
        rotate_face_cw('D');
        rotate_face_cw('F');

        cycle_rows(0, 4, 5, 2, 0);

        // 원상복구
        rotate_face_ccw('U');
        rotate_face_cw('B');
        rotate_face_ccw('D');
        rotate_face_ccw('F');
    } else if (side == 'R') {
        // 4. R회전: tmp <- U c2 <- F c2 <- D c2 <- B c0 <- tmp

        // U->cw, F->cw, D->cw, B->ccw;
        rotate_face_cw('U');
        rotate_face_cw('F');
        rotate_face_cw('D');
        rotate_face_ccw('B');

        cycle_rows(0, 2, 5, 4, 2);

        // 원상복구
        rotate_face_ccw('U');
        rotate_face_ccw('F');
        rotate_face_ccw('D');
        rotate_face_cw('B');
    } else if (side == 'F') {
        // 5. F회전: tmp <- U r2 <- L c2 <- D r0 <- R c0 <- tmp

        // L->cw, D->cw x2, R->ccw
        rotate_face_cw('L');
        rotate_face_cw('D');
        rotate_face_cw('D');
        rotate_face_ccw('R');

        cycle_rows(0, 1, 5, 3, 2);

        // 원상복구
        rotate_face_ccw('L');
        rotate_face_cw('D');
        rotate_face_cw('D');
        rotate_face_cw('R');
    } else if (side == 'B') {
        // 6. B회전: tmp <- U r0 <- R c2 <- D r2 <- L c0 <- tmp

        // R->ccw, D->cw x 2, L->cw;
        rotate_face_ccw('R');
        rotate_face_cw('D');
        rotate_face_cw('D');
        rotate_face_cw('L');

        cycle_rows(0, 3, 5, 1, 0);

        // 원상복구
        rotate_face_cw('R');
        rotate_face_cw('D');
        rotate_face_cw('D');
        rotate_face_ccw('L');
    }
}

void cycle_side_ccw(char side) {
    for (int i = 0; i < 3; i++)
        cycle_side_cw(side);
}

void turn(char side, char direction) {
    if (direction == '+') {
        rotate_face_cw(side);
        cycle_side_cw(side);
    } else {
        rotate_face_ccw(side);
        cycle_side_ccw(side);
    }
}

void initialize_cube() {
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                cube[i][j][k] = side_colors[i];
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; 
    cin >> t;
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
    
        initialize_cube();

        for (int j = 0; j < n; j++) {
            string cmd;
            cin >> cmd;
            turn(cmd[0], cmd[1]);
        }
        for (int k = 0; k < 3; k++) {
            for (int l = 0; l < 3; l++)
                cout << cube[0][k][l];
            cout << '\n';
        }
    }

    return 0;
}