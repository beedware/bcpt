#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)(x).size()

int get_k(const string& barcode) {
    rep (k, 1, sz(barcode) + 1) {
        string seen(k, '?');
        bool valid = true;
        rep (i, 0, sz(barcode)) {
            char& c = seen[i % k];
            if (barcode[i] == '?' || c == barcode[i]) continue; 
            if (c == '?') { 
                c = barcode[i];
            } else {
                valid = false;
                break;
            }
        }
        if (valid) {
            return k;
        }
    }
    return -1;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int total = 0;
    string long_barcode, barcode;
    while (cin >> barcode) {
        total += get_k(barcode);
        long_barcode += barcode;
    }
    cout << total << endl;
    cout << get_k(long_barcode) << endl;

    return 0;
}
