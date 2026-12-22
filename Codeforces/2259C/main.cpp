#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
using vi = vector<int>;

void solve() {
    int n; cin >> n;
    vi a(n); for (int& h : a) cin >> h;
    for (int i = 0; i < n; ++i) {
        if (a[i] == -1) a[i] = 1;
        if (a[i] == 1) break;
    }
    for (int i = n - 1; i >= 0; --i) {
        if (a[i] == -1) a[i] = 1;
        if (a[i] == 1) break;
    }

    for (int i = 0; i < n; ++i) {
        cout << max(0, a[i]) << (i < n - 1 ? " " : "\n");
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}
