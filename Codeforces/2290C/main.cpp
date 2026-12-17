#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
using vi = vector<int>;

void solve() {
    map<int, int> mp;
    int n; cin >> n;
    vi hs(n); for (int& h : hs) { cin >> h; ++mp[h]; }

    vi ls, ms, rs;

    for (auto [x, c] : mp) {
        ls.push_back(x);    
        if (c >= 2) rs.push_back(x);
        rep(i, 2, c) ms.push_back(x);
    }

    reverse(all(rs));

    cout << sz(ls) + sz(rs) << endl;
    for (int l : ls) cout << l << " ";
    for (int m : ms) cout << m << " ";
    rep (i, 0, sz(rs)) cout << rs[i] << (i < sz(rs) - 1 ? ' ' : '\n');
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}
