#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)x.size()

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    string dna; cin >> dna;
    int length = 1;
    int longest = 1;
    rep(i, 1, sz(dna)) {
        if (dna[i - 1] == dna[i])
            ++length;  
        else
            length = 1;
        longest = max(longest, length);
    }

    cout << longest << endl;

    return 0;
}
