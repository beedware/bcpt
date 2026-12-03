#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
typedef vector<int> vi;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;

    if (n % 4 == 1 || n % 4 == 2) {
        cout << "NO" << endl;
        return 0;
    }

    vi set_one, set_two;

    int start = 1;
    if (n % 4 == 3) {
        set_one = {1, 2};
        set_two = {3};
        start = 4;
    }

    for (int x = start; x <= n; x += 4) {
        set_one.push_back(x);
        set_one.push_back(x + 3);
        set_two.push_back(x + 1);
        set_two.push_back(x + 2);
    }

    cout << "YES\n";
    cout << sz(set_one) << '\n';
    for (int i = 0; i < sz(set_one); ++i) cout << set_one[i] << (i < sz(set_one) - 1 ? ' ' : '\n');
    cout << sz(set_two) << '\n';
    for (int i = 0; i < sz(set_two); ++i) cout << set_two[i] << (i < sz(set_two) - 1 ? ' ' : '\n');

    return 0;
}
