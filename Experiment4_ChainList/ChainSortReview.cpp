#include "ChainList.h"
#include <cassert>

// 在本目录编译：g++ -std=c++17 ChainSortReview.cpp -o review
void show(const char* label, ChainList<int>& a) {
    cout << label;
    for (int x : a) cout << x << ' ';
    cout << '\n';
}

int main() {
    // 课件第 51 页，A 到 J 的分数。相同分数 4 的原顺序是 B、D、G、I。
    int scores[] = {2, 4, 5, 4, 3, 0, 4, 3, 4, 3};
    ChainList<int> a(scores, 10);
    ChainList<int> b(a); // 深拷贝，让两种方法从同一组数据开始
    show("原始分数  ", a);
    a.binSortByFront(5); // 程序 6-17，两个阶段都头插
    b.binSort(5);        // 程序 6-18，范围 [0,5]，共 6 个箱子；也可写 b.binSort()
    show("两次头插  ", a);
    show("尾插拼接  ", b);

    // 课本图 6-9、课件第 54 页。第二个参数传 &cout 可以观察每一趟。
    int nums[] = {216, 521, 425, 116, 91, 515, 124, 34, 96, 24};
    ChainList<int> c(nums, 10);
    show("\n原始数据  ", c);
    c.radixSort(10, &cout); // 只要最终结果时写 c.radixSort()
    // 观察十位同为 2 的 521、124、24、425，它们保留了个位排序后的顺序。
    int expected[] = {24, 34, 91, 96, 116, 124, 216, 425, 515, 521};
    assert(c.size() == 10);
    int i = 0;
    for (int x : c) {
        assert(i < 10 && x == expected[i]);
        ++i;
    }
    assert(i == 10);
}
