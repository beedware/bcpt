#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)x.size()
typedef vector<int> vi;

vi bot_k_frequent(vi nums, int k) {
    if (k <= 0) return {};

    unordered_map<int, int> freq;
    for (int num : nums) 
        ++freq[num];

    vector<vi> buckets(sz(nums) + 1);
    for (const auto& [num, count] : freq)
        buckets[count].emplace_back(num);

    vi result;
    for (const auto& bucket : buckets) {
        for (int num : bucket) {
            result.emplace_back(num);
            if (sz(result) == k)
                return result;
        }
    }
    return result;
}

int main(int argc, char* argv[]) {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    string filename = argc > 1 ? argv[1] : "two.inp";
    ifstream file(filename);

    vi nums;
    string line;
    while (getline(file, line)) {
        nums.emplace_back(stoi(line));
    }

    constexpr int k = 3;
    vi result = bot_k_frequent(nums, k);

    int id = 1;
    for (int num : result) {
        id *= num;
    }

    cout << id << endl;

    return 0;
}
