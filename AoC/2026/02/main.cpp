#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)x.size()
typedef vector<int> vi;

constexpr int MOD = 6;

int get_value(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
} 

char get_wp(int n) {
    switch (n) {
        case 0:
            return 'r';
        case 1:
            return 'o';
        case 2:
            return 'y';
        case 3:
            return 'g';
        case 4:
            return 'b';
        case 5:
            return 'v';
    }
    return ' ';
}

int get_distance(int u, int v) {
    if (u < v) {
        return v - u;
    }
    return MOD + v - u;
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
    cin.exceptions(cin.failbit);

    string program; cin >> program;    
    cout << get_total_distance(program) << endl;

    program = rearrange(program);
    cout << get_total_distance(program) << endl;

    return 0;
}
