#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        int odd = 0, mod0 = 0, mod2 = 0;
        while (n--) {
            int a; cin >> a;
            if (a & 1) ++odd;
            else if (a % 4 == 2) ++mod0;
            else ++mod2;
        }
        cout << max({odd, mod0, mod2}) << endl;
    }

    return 0;
}
