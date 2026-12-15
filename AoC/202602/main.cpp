#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)x.size()
typedef vector<int> vi;

constexpr int MOD = 6;
const string COLORS = "roygbv";

int get_value(char c) {
    return COLORS.find(c);
}

char get_wp(int n) {
    return COLORS[n];
}

int get_distance(int u, int v) {
    return (v - u + MOD - 1) % MOD + 1;
}

int get_total_distance(string program) {
    int u = 0, d = 0;
    for (char c : program) {
        int v = get_value(c);
        d += get_distance(u, v);
        u = v;
    }
    return d;
}

int get_candidate(int u, unordered_map<int, int>& freq) {
    rep(i, 0, MOD) {
        int v = (u - i + MOD) % MOD;
        if (freq[v])
            return v;
    }
    return -1;
}

string rearrange(string program) {
    unordered_map<int, int> freq;
    for (char c : program) ++freq[get_value(c)];
    string res = "";
    int u = 0;
    rep(i, 0, sz(program)) {
        int v = get_candidate(u, freq);
        --freq[v];
        res += get_wp(v);
        u = v;
    }
    return res;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string program, chunk;
    while (cin >> chunk) {
        program += chunk;
    }
    cout << get_total_distance(program) << endl;

    program = rearrange(program);
    cout << get_total_distance(program) << endl;

    return 0;
}
