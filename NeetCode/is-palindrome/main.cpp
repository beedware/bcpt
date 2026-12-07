#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s;
    getline(cin, s);

    string clean;
    for (char c : s) {
        if (!isalnum(c)) continue;
        clean += tolower(c);
    }

    int l = 0, r = clean.size();

    while (l <= r) {
        if (clean[l] != clean[r]) {
            cout << "NO" << endl;
            return 0;
        }
        l++; r--;
    }

    cout << "YES" << endl;

    return 0;
}
