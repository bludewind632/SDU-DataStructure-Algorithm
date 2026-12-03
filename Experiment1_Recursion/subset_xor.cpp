// 所有子集价值的异或

#include <iostream>
// #include <vector>
// #include <unordered_map>
// #include <functional>

using namespace std;

// int SumOfXORSubset(int* nums, int n) {
//     // unordered_map<int, int> cnt;
//     int ans = 0;
//     function<void(int, int, int)>dfs = [&](int i, int k, int sum)->void {
//         if (i == n) {
//             ans ^= sum;
//             return;
//         }
//         dfs(i + 1, k, sum);
//         dfs(i + 1, k + 1, sum + k * nums[i]);
//     };
//     dfs(0, 1, 0);
//     return ans;
// }

// 禁用STL
void dfs(int* nums, int n, int i, int k, int sum, int& ans) {
    if (i == n) {
        ans ^= sum;
        return;
    }
    dfs(nums, n, i + 1, k, sum, ans);
    dfs(nums, n, i + 1, k + 1, sum + k * nums[i], ans);
}
// Time: O(pow(2, n))
// Memo: O(1)

int SumOfXORSubset(int* nums, int n) {
    int ans = 0;
    dfs(nums, n, 0, 1, 0, ans);
    return ans;
}
// Time: O(dfs)
// Memo: O(1)

int main() {
    int n = 0;
    cin >> n;
    int* nums = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    int ans = SumOfXORSubset(nums, n);
    cout << ans << endl;

    delete[] nums;
    return 0;
}