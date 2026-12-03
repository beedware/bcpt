#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll f(ll n) {
    return n * n - n + 1;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int t; cin >> t;
    while (t--) {
        ll y, x; cin >> y >> x;
        ll n = max(x, y);
        if (n & 1)
            cout << f(n) + x - y << '\n';
        else
            cout << f(n) + y - x << '\n';
    }

    return 0;
}
