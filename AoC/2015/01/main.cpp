#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
#define rep(i, a, b) for (int i = a; i < (b); ++i)
typedef pair<int, int> pii;

pii get_floor(const string& inp) {
    int floor = 0;
    int basement = -1;
    rep (i, 0, sz(inp)) {
        char c = inp[i];
        if (c == '(') ++floor;
        else --floor;
        if (basement == -1 && floor == -1) {
            basement = i + 1;
        }
    }
    return {floor, basement};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    while (n--) {
        string inp; cin >> inp;
        auto [floor, basement] = get_floor(inp);
        cout << floor << ' ' << basement << endl;
    }

    return 0;
}
