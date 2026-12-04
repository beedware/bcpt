#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)(x).size()

int get_k(const string& barcode) {
    rep (k, 1, sz(barcode) + 1) {
        vector<char> seen(k, '?');
        bool valid = true;
        rep (i, 0, sz(barcode)) {
            if (barcode[i] == '?') continue; 
            if (seen[i % k] == barcode[i]) continue; 
            if (seen[i % k] == '?') { 
                seen[i % k] = barcode[i];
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
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    vector<string> barcodes(n);
    for (string& barcode : barcodes) cin >> barcode;

    int total = 0;
    for (const string& barcode : barcodes) {
        total += get_k(barcode);
    }
    cout << total << endl;

    string long_barcode = "";
    for (const string& barcode : barcodes) {
        long_barcode += barcode;
    }
    cout << get_k(long_barcode) << endl;

    return 0;
}
