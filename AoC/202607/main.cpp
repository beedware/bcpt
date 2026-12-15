#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const ld EPS = 1e-10L;

map<string, tuple<map<string, ld>, ld, ld>> equations;

void subtract(map<string, ld>& a, const map<string, ld>& b, ld k) {
    for (auto [v, c] : b) {
        a[v] -= k * c;

        if (abs(a[v]) < EPS)
            a.erase(v);
    }
}

void add(map<string, ld> a, ld x, ld y) {
    while (!a.empty()) {
        auto [u, k] = *a.begin();

        if (!equations.contains(u)) {
            for (auto& [v, c] : a)
                c /= k;

            equations[u] = {a, x / k, y / k};
            return;
        }

        auto& [b, bx, by] = equations[u];

        subtract(a, b, k);
        x -= k * bx;
        y -= k * by;
    }
}

pair<ll, ll> solve(string u) {
    map<string, ld> a = {{u, 1}};
    ld x = 0, y = 0;

    while (!a.empty()) {
        auto [v, k] = *a.begin();

        auto it = equations.find(v);
        if (it == equations.end())
            return {-1, -1};

        auto& [b, bx, by] = it->second;

        subtract(a, b, k);
        x += k * bx;
        y += k * by;
    }

    return {llround(x), llround(y)};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string line;

    while (getline(cin, line)) {
        stringstream ss(line);

        string u, tmp, type, a, b;
        if (!(ss >> u >> tmp >> type)) continue;

        ld x, y;
        char comma;

        map<string, ld> row;

        if (type == "at") {
            ss >> x >> comma >> y;

            add({{u, 1}}, x, y);
        }
        else if (type == "between") {
            ss >> a >> tmp >> b;

            row[u] += 2;
            row[a]--;
            row[b]--;

            add(row, 0, 0);
        }
        else {
            stringstream coords(type);
            coords >> x >> comma >> y;

            ss >> tmp >> a;

            row[u]++;
            row[a]--;

            add(row, x, y);
        }
    }

    auto [x1, y1] = solve("SHOVEL");
    auto [x2, y2] = solve("X");

    cout << x1 << "," << y1 << '\n';
    cout << x2 << "," << y2 << '\n';
}
