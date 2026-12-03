#include <iostream>
#include <string>
using namespace std;
int main() {
    int letter[26] = {0};
    string s;
    cin >> s;
    // letter[i]统计字母频率
    for (int i = 0; i < s.size(); i++) {
        letter[s[i] - 'a']++;
    }
    // O(n)
    int m = 0;
    int array[26];
    // array[m]统计出现过的字母的频率
    for (int i = 0; i < 26; i++) {
        if (letter[i] > 0)
            array[m++] = letter[i];
    }
    // O(n)
    long long sum = 0;
    if (m == 1) {
        sum = s.size();
    }
    while (m > 1) {
        // 选出两个频率最小的字母
        int min1 = 0;
        for (int i = 1; i < m; i++) {
            if (array[i] < array[min1])
                min1 = i;
        }
        int value1 = array[min1];
        array[min1] = array[m - 1];
        m--;
        int min2 = 0;
        for (int i = 1; i < m; i++) {
            if (array[i] < array[min2])
                min2 = i;
        }
        // O(n)
        int value2 = array[min2];
        array[min2] = array[m - 1];
        // 合并权值
        int value = value1 + value2;
        array[m - 1] = value;
        sum += value;
    }
    // O(n * n)
    cout << sum << endl;
}

// 复杂度分析:
// O(n + m * m), n为字符串长度, m为数组大小