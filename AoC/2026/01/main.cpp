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

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    constexpr int k = 3;
    int n; cin >> n;
    vi nums(n);
    for (int& num : nums) {
        cin >> num;
    }

    ll id = 1;
    vi result = top_k_frequent(nums, k);
    for (int num : result)
        id *= num;
    
    cout << id << endl;

    result = bot_k_frequent(nums, k);

    id = 1;
    for (int num : result) {
        id *= num;
    }

    cout << id << endl;

    return 0;
}
