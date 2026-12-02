#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    ll sum = 0;
    ll total = n * (n + 1) / 2;
    --n;
    while (n--) {
        int num; cin >> num;
        sum += num;
    }

    cout << total - sum << endl;

    return 0;
}
