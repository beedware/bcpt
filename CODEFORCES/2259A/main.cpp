#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int t; cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        string s; cin >> s;
        int m = 0;
        for (int i = 0; i < n; i += k)
            if (!s.substr(i, k).contains('0')) ++m;
        cout << m << endl;
    }

    return 0;
}
