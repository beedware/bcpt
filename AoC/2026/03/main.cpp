#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)(x).size()
typedef pair<int, int> pii;

int get_squares(vector<string>& grid) {
    int squares = 0;
    int n = sz(grid);
    rep (r, 0, n) {
        rep (c, 0, n) {
            if (grid[r][c] == '.') continue;
            rep(d, 1, n - max(r, c)) {
                if (grid[r][c + d] == '#' &&
                    grid[r + d][c + d] == '#' &&
                    grid[r + d][c] == '#')
                    ++squares;
            }
        }
    }
    return squares;
}

int get_rotated_squares(vector<string>& grid) {
    int squares = 0;
    int n = sz(grid);
    vector<pii> trees;
    rep (r, 0, n) {
        rep (c, 0, n) {
            if (grid[r][c] == '#')
                trees.emplace_back(r, c);
        }
    }

    auto has_tree = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < n && grid[r][c] == '#';
    };

    int t = sz(trees);
    rep (i, 0, t) {
        rep (j, i + 1, t) {
            auto [ar, ac] = trees[i];
            auto [br, bc] = trees[j];
            int dr = br - ar;
            int dc = bc - ac;
            if (has_tree(ar - dc, ac + dr) && has_tree(br - dc, bc + dr))
                ++squares;
        }
    }

    return squares / 2;
}  

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    vector<string> grid(n);
    for (string& row : grid) cin >> row;
    
    cout << get_squares(grid) << endl;
    cout << get_rotated_squares(grid) << endl;

    return 0;
}
