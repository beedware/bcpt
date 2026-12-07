#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
typedef vector<int> vi;

pair<int, int> two_sum(vi& nums, int target) {
    int l = 0, r = sz(nums) - 1;

    while (l < r) {
        int sum = nums[l] + nums[r];
        if (sum < target)
            l++;
        else if (sum > target)
            r--;
        else
            return {l + 1, r + 1};
    }

    return {-1, -1};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vi nums;
    string token;
    getline(cin, token);
    stringstream ss(token);
    int num;
    while (ss >> num) nums.push_back(num);
    int target; cin >> target;

    auto [i, j] = two_sum(nums, target);
    cout << "(" << i << ", " << j << ")" << endl;

    return 0;
}
