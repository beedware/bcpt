#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;

    if (n == 2 || n == 3) {
        cout << "NO SOLUTION" << endl;
        return 0;
    }
    for (int i = n - 1; i > 0; i -= 2) {
        cout << i << ' ';
    }
    for (int i = n; i > 0; i -= 2) {
        cout << i << (i > 2 ? ' ' : '\n');
    }

    return 0;
}
