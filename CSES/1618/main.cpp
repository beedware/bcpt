#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    int zeros = 0;

    while (n > 0) {
        zeros += n / 5;
        n /= 5;
    }  

    cout << zeros << endl;

    return 0;
}
