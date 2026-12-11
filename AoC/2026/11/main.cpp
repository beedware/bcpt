#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct instruction {
    char operation, comparison;
    ll operand, threshold;

    bool applies(ll acc) const {
        if (comparison == '<') {
            return acc < threshold;
        }
        if (comparison == '>') {
            return acc > threshold;
        }
        return true;
    }

    ll apply(ll acc) const {
        return operation == '+' ? acc + operand : operand - acc;
    }
};

struct range {
    ll begin, end, count;
};

ll count_locations(const vector<instruction>& program, ll item) {
    ll limit = abs(item);
    for (const auto& step : program) {
        limit += abs(step.operand);
    }

    vector<range> ranges{{-limit, limit + 1, 1}};
    for (const auto& step : program) {
        map<ll, ll> changes;
        auto add = [&](ll begin, ll end, ll count) {
            if (step.applies(begin)) {
                ll first = step.apply(begin);
                ll last = step.apply(end - 1);
                begin = min(first, last);
                end = max(first, last) + 1;
            }
            changes[begin] += count;
            changes[end] -= count;
        };

        for (auto [begin, end, count] : ranges) {
            if (step.comparison != '\0') {
                ll split = step.threshold;
                if (step.comparison == '>' && split < end) {
                    ++split;
                }
                if (begin < split && split < end) {
                    add(begin, split, count);
                    begin = split;
                }
            }
            add(begin, end, count);
        }

        ranges.clear();
        ll begin = 0, count = 0;
        for (auto [point, change] : changes) {
            if (change == 0) {
                continue;
            }
            if (count != 0) {
                ranges.push_back({begin, point, count});
            }
            begin = point;
            count += change;
        }
    }

    for (auto [begin, end, count] : ranges) {
        if (begin <= item && item < end) {
            return count;
        }
    }
    return 0;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    constexpr ll item = 2026;
    ll acc = item;
    vector<instruction> program;
    for (string line; getline(cin, line);) {
        istringstream input(line);
        string destination, left, right;
        char equals, operation;
        if (!(input >> destination >> equals >> left >> operation >> right)) {
            continue;
        }

        string keyword, register_name;
        instruction step{operation, '\0', stoll(operation == '+' ? right : left), 0};
        input >> keyword >> register_name >> step.comparison >> step.threshold;
        program.push_back(step);
        if (step.applies(acc)) {
            acc = step.apply(acc);
        }
    }

    cout << acc << '\n' << count_locations(program, item) << '\n';
    return 0;
}
