#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
#define rep(i, a, b) for (int i = a; i < (b); ++i)
typedef vector<int> vi;

pair<int, int> two_sum(vi& nums, int target) {
    map<int, int> needed;
    rep(i, 0, sz(nums)) {
        int num = nums[i];
        int diff = target - num;
        if (needed.contains(num))
            return {needed[num], i};
        needed[diff] = i;
    }
    return {-1, -1};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vi nums;
    string token; getline(cin, token);
    stringstream ss(token);
    int num;
    while (ss >> num) nums.push_back(num);
    int target; cin >> target;

    auto [i, j] = two_sum(nums, target);
    cout << "(" << i << ", " << j << ")" << endl;

    return 0;
}
