#include <iostream>
using namespace std;

// 自己实现最小堆
class MinHeap
{
private:
    int heapCapacity;
    int heapSize;               // 当前堆中元素个数
    int* data;     // 存储堆中元素
    void resize() {
        int* tmp = data;
        data = new int[heapCapacity * 2];
        for (int i = 0; i < heapCapacity; i++) {
            data[i] = tmp[i];
        }
        delete[] tmp;
        heapCapacity *= 2;
    }
public:
    // 构造函数
    MinHeap() {
        heapCapacity = 1000;
        data = new int[heapCapacity];
        heapSize = 0;
    }
    // 向最小堆中插入一个元素
    void push(int x) {
        int i = ++heapSize;
        if (heapSize == heapCapacity) {
            resize();
        }
        // 向上调整
        // 如果父节点比新元素大，就将父节点向下移动
        while (i > 1 && data[i / 2] > x)
        {
            data[i] = data[i / 2];
            i = i / 2;
        }

        data[i] = x;
    }
    // 删除并返回堆顶的最小元素
    int pop() {
        int result = move(data[1]);
        int x = data[heapSize--];

        int i = 1;
        int child;

        // 向下调整
        while (i * 2 <= heapSize) {
            child = i * 2;
            // 找到左右孩子中较小的一个
            if (child < heapSize && data[child + 1] < data[child]) {
                child++;
            }
            // 如果最后一个元素已经不大于较小的孩子，停止
            if (x <= data[child]) {
                break;
            }
            // 将较小的孩子向上移动
            data[i] = data[child];
            i = child;
        }
        data[i] = x;
        return result;
    }
    // 判断堆是否为空
    bool empty() {
        return heapSize == 0;
    }
    // 返回堆中元素个数
    int getSize() {
        return heapSize;
    }
};

int main() {
    // 统计26个小写字母的出现次数
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int count[26] = {0};
    char ch;
    // 读取字符串并统计每个字符出现的次数
    while (cin >> ch) {
        count[ch - 'a']++;
    }
    // 创建最小堆
    MinHeap heap;
    // 将所有出现过的字符的频率放入最小堆
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            heap.push(count[i]);
        }
    }
    // 霍夫曼编码后的总长度
    int ans = 0;
    // 不断取出两个最小权值进行合并
    while (heap.getSize() > 1) {
        // 取出两个最小的权值
        int x = heap.pop();
        int y = heap.pop();
        // 合并成新的节点
        int sum = x + y;
        // 新节点的权值加入总编码长度
        ans += sum;
        // 将新节点重新放入最小堆
        heap.push(sum);
    }
    cout << ans << endl;
    return 0;
}