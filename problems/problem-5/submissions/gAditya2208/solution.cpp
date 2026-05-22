#include <bits/stdc++.h>
using namespace std;

int board[9][9];
int row_mask[9], col_mask[9], box_mask[9];

bool solve() {
    // MRV: find empty cell with fewest valid candidates
    int best_r = -1, best_c = -1, best_avail = 0, best_cnt = 10;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                int used = row_mask[i] | col_mask[j] | box_mask[(i / 3) * 3 + j / 3];
                int avail = (~used) & 0x3FE; // bits 1-9
                int cnt = __builtin_popcount(avail);
                if (cnt == 0) return false;
                if (cnt < best_cnt) {
                    best_cnt = cnt; best_r = i; best_c = j; best_avail = avail;
                    if (cnt == 1) goto done;
                }
            }
        }
    }
    done:
    if (best_r == -1) return true; // solved

    {
        int bx = (best_r / 3) * 3 + best_c / 3;
        int avail = best_avail;
        while (avail) {
            int bit = avail & (-avail);
            avail &= avail - 1;
            int num = __builtin_ctz(bit);

            board[best_r][best_c] = num;
            row_mask[best_r] |= bit;
            col_mask[best_c] |= bit;
            box_mask[bx]     |= bit;

            if (solve()) return true;

            board[best_r][best_c] = 0;
            row_mask[best_r] &= ~bit;
            col_mask[best_c] &= ~bit;
            box_mask[bx]     &= ~bit;
        }
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int K;
    cin >> K;

    long long total = 0;
    for (int p = 0; p < K; p++) {
        memset(row_mask, 0, sizeof(row_mask));
        memset(col_mask, 0, sizeof(col_mask));
        memset(box_mask, 0, sizeof(box_mask));

        string line;
        for (int i = 0; i < 9; i++) {
            cin >> line;
            for (int j = 0; j < 9; j++) {
                board[i][j] = line[j] - '0';
                if (board[i][j]) {
                    int bit = 1 << board[i][j];
                    row_mask[i]               |= bit;
                    col_mask[j]               |= bit;
                    box_mask[(i/3)*3 + j/3]   |= bit;
                }
            }
        }

        solve();
        total += board[0][0] * 100 + board[0][1] * 10 + board[0][2];
    }

    cout << total << '\n';
    return 0;
}
