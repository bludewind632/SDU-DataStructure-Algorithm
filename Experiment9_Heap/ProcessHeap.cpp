#include <iostream>
#include <stdexcept>

using namespace std;

// 小根堆
template <typename T>
class minHeap
{
private:
    T* heap;
    int heapSize; // 数组首位置为空，heapSize最小为1
    int heapCapacity;
    void resize() {
        T* tmp = heap;
        heapCapacity *= 2;
        heap = new int[heapCapacity] {};
        for (int i = 1; i <= heapSize; i++) {
            heap[i] = move(tmp[i]);
        }
        delete[] tmp;
    }
public:
    minHeap(int capacity = 50) : heapCapacity(capacity), heapSize(0) {
        heap = new T[heapCapacity];
    }
    ~minHeap() {}
    void push_heap(T val);
    void pop_heap();
    T top() {
        if (heapSize == 0) throw domain_error("堆内没有元素！");
        return heap[1];
    }
    bool empty() { return heapSize == 0; }
};

template <typename T>
void minHeap<T>::push_heap(T val) {
    if (heapSize == heapCapacity - 1) resize();
    int cur_idx = ++heapSize;
    while (cur_idx != 1 && heap[cur_idx / 2] > val) {
        heap[cur_idx] = heap[cur_idx / 2];
        cur_idx /= 2;
    }
    heap[cur_idx] = val;
}

template <typename T>
void minHeap<T>::pop_heap() {
    if (heapSize == 0) {
        throw domain_error("堆内没有元素！");
    }
    heap[1].~T();
    int val = heap[heapSize--];
    int cur_idx = 1, child_idx = 2;
    while (child_idx <= heapSize) {
        if (child_idx < heapSize && heap[child_idx] > heap[child_idx + 1]) {
            child_idx++;
        }
        if (val < heap[child_idx]) {
            break;
        }
        heap[cur_idx] = heap[child_idx];
        cur_idx = child_idx;
        child_idx *= 2;
    }
    heap[cur_idx] = val;
}

// 堆排序
void HeapSort(int* arr, int n) {
    minHeap<int> hp;
    for (int i = 0; i < n; i++) {
        hp.push_heap(arr[i]);
    }
    while (!hp.empty()) {
        cout << hp.top() << " ";
        hp.pop_heap();
    }
    cout << "\n";
}
int main() {
    int n = 0;
    cin >> n;
    minHeap<int> hp;
    int val = 0;
    for (int i = 0; i < n; i++) {
        cin >> val;
        hp.push_heap(val);
    }
    cout << hp.top() << endl;
    int m = 0;
    cin >> m;
    int id = 0;
    for (int i = 0; i < m; i++) {
        cin >> id;
        if (id == 1) {
            cin >> val;
            hp.push_heap(val);
            cout << hp.top() << endl;
        } else if (id == 2) {
            hp.pop_heap();
            cout << hp.top() << endl;
        } else if (id == 3) {
            int k = 0;
            cin >> k;
            int* tmp = new int[k] {};
            for (int j = 0; j < k; j++) {
                cin >> tmp[j];
            }
            HeapSort(tmp, k);
        }
    }
    return 0;
}