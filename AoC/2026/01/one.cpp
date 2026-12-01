#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)x.size()
typedef vector<int> vi;
typedef long long ll;

vi top_k_frequent(const vi& nums, int k) {
    if (k <= 0) return {};

    unordered_map<int, int> freq;
    for (int num : nums)
        ++freq[num];

    vector<vi> counts(nums.size() + 1);
    for (const auto& [num, count] : freq)
        counts[count].emplace_back(num);

    vi result;
    for (const auto& bucket : counts | views::reverse) {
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

    const string filename = argc > 1 ? argv[1] : "one.inp";
    ifstream file(filename);
    if (!file) {
        cerr << "Failed to open file" << endl;
        return 1;
    }
    constexpr int k = 3;
    vi nums;
    string line;
    while (getline(file, line))
        nums.emplace_back(stoi(line));

    ll id = 1;
    const vi result = top_k_frequent(nums, k);
    for (int num : result)
        id *= num;
    
    cout << id << endl;

    return 0;
}
