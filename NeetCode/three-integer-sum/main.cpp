#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
typedef vector<int> vi;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    string token; getline(cin, token);
    stringstream ss(token);
    vi nums;
    int num_inp;
    while (ss >> num_inp) nums.push_back(num_inp);
    
    sort(all(nums));
    vector<vi> res;
    for (int i = 0; i < sz(nums); ++i) {
        if (nums[i] > 0) break;
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        int l = i + 1, r = sz(nums) - 1;
        while (l < r) {
            int sum = nums[i] + nums[l] + nums[r];
            if (sum > 0) r--;
            else if (sum < 0) l++;
            else {
                res.push_back({nums[i], nums[l], nums[r]});
                l++; r--;
                while (l < r && nums[l] == nums[l - 1]) l++;
            }
        }
    }

    cout << '[';
    for (int i = 0; i < sz(res); ++i) {
        cout << '[';
        for (int j = 0; j < sz(res[i]); ++j)
            cout << res[i][j] << (j < sz(res[i]) - 1 ? ", " : "]");
        cout << (i < sz(res) - 1 ? ", " : "");
    }
    cout << ']' << endl;

    return 0;
}
