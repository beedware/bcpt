#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll l, w, h;
    ll paper = 0, ribbon = 0;
    char x;

    while (cin >> l >> x >> w >> x >> h) {
        ll lw = l * w, wh = w * h, hl = h * l;
        paper += 2 * (lw + wh + hl) + min({lw, wh, hl});

        ll wrap = 2 * min({l + w, w + h, h + l});
        ll bow = l * w * h;
        ribbon += wrap + bow;
    }

    cout << paper << '\n' << ribbon << '\n';

    return 0;
}
