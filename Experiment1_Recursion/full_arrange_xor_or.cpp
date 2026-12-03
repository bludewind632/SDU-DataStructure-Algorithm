// 全排列后价值的或

#include <iostream>
// #include <vector>
// #include <unordered_set>
// #include <functional>

using namespace std;

// int SumOfORFullArrange(int* nums, int n) {
//     // unordered_set<int> val;
//     bool vis[n] {};
//     int ans = 0;
//     function<void(int, int)> dfs = [&](int pos, int sum)->void {
//         if (pos == n) {
//             // val.insert(sum);
//             ans |= sum;
//             return;
//         }
//         for (int i = 0; i < n; i++) {
//             if (!vis[i]) {
//                 vis[i] = true;
//                 dfs(pos + 1, sum + ((pos + 1) ^ nums[i]));
//                 vis[i] = false;
//             }
//         }
//     };
//     dfs(0, 0);
//     return ans;
// }

// 禁用STL
void dfs(int* nums, int n, int pos, int sum, bool* vis, int& ans) {
    if (pos == n) {
        ans |= sum;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (!vis[i]) {
            vis[i] = true;
            dfs(nums, n, pos + 1, sum + ((pos + 1) ^ nums[i]), vis, ans);
            vis[i] = false;
        }
    }
}
// Time: O(n!)
// Memo: O(1)

int SumOfORFullArrange(int* nums, int n) {
    int ans = 0;
    bool vis[n] {};
    dfs(nums, n, 0, 0, vis, ans);
    return ans;
}

// Time: O(dfs)
// Memo: O(n)

int main() {
    int n = 0;
    cin >> n;
    int* nums = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    int ans = SumOfORFullArrange(nums, n);
    cout << ans << endl;

    delete[] nums;
    return 0;
}