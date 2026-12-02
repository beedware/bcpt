#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
typedef long long ll;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int n; cin >> n;
    vector<int> nums(n);
    for (int& num : nums) cin >> num;

    ll moves = 0;
    rep(i, 1, n) {
        if (nums[i - 1] > nums[i]) {
            moves += nums[i - 1] - nums[i];
            nums[i] = nums[i - 1];
        } 
    }

    cout << moves << endl;

    return 0;
}
