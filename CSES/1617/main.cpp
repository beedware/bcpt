#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

constexpr ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);
    
    int n; cin >> n;
    int res = 1;

    while (n--) {
        res = res * 2 % MOD;
    }

    cout << res << endl;

    return 0;
}
