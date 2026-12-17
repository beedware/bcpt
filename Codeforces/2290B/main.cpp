#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)

char swap(char p) {
    if (p == 'R') return 'B';
    return 'R';
}

void solve() {
    int n; cin >> n;
    string s; cin >> s;
    char p = 'R';
    int m = 0;
    rep(i, 0, n) {
        if (s[i] != p) { ++m; p = swap(p); }
        p = swap(p);
    }
    cout << m << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);
    int t; cin >> t;
    while(t--) solve();
    return 0;
}
