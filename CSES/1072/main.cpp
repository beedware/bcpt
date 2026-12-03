#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    
    rep(k, 1, n + 1) {
        cout << 1LL * (k * k * k * k - 9 * k * k + 24 * k - 16) / 2 << '\n';
    }

    return 0;
}
