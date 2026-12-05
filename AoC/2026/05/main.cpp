#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
typedef long long ll;

ll to_octal(ll n) {
    ostringstream ss;
    ss << oct << n;
    return stoll(ss.str());
}

ll apply_button(const string& button, ll display) {
    if (button == "oct") {
        return to_octal(display);
    }
    if (button == "bksp") {
        return display / 10;
    }
    if (button[0] == '*') {
        return display * stoll(button.substr(1));
    }
    if (button[0] == '/') {
        return display / stoll(button.substr(1));
    }
    if (button.contains("->")) {
        size_t pos = button.find("->");
        char a = button[pos - 1];
        char b = button[pos + 2];

        string s = to_string(display);
        replace(all(s), a, b);
        return stoll(s);
    }

    return stoll(to_string(display) + button);
}

unordered_set<ll> get_reachable_one(const vector<string>& buttons) {
    unordered_set<ll> reachable;
    queue<pair<ll, int>> q;
    q.push({0, 0});

    while (!q.empty()) {
        auto [curr, depth] = q.front();
        q.pop();

        if (reachable.contains(curr)) continue;
        reachable.insert(curr);
        if (depth == 3) continue;

        for (const string& button : buttons) {
            q.push({apply_button(button, curr), depth + 1});
        }
    }

    return reachable;
}

unordered_set<ll> get_reachable_two(const vector<string>& buttons) {
    unordered_set<ll> reachable;
    queue<ll> q;
    q.push(0);

    while (!q.empty()) {
        ll curr = q.front();
        q.pop();

        if (reachable.contains(curr)) continue;
        reachable.insert(curr);

        for (const string& button : buttons) {
            ll next = apply_button(button, curr);

            if (next > 9999) continue;

            q.push(next);
        }
    }

    return reachable;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<string> buttons;
    string token;

    while (cin >> token) {
        buttons.push_back(token.substr(1, sz(token) - 2));
    }

    auto part1 = get_reachable_one(buttons);
    auto part2 = get_reachable_two(buttons);

    cout << accumulate(all(part1), 0LL) << endl;
    cout << accumulate(all(part2), 0LL) << endl;

    return 0;
}
