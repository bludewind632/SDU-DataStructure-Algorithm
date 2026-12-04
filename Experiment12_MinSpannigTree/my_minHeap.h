#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T, typename Comp>
class minHeap
{
private:
    T* heap;
    int heapSize; // 数组首位置为空，heapSize最小为1
    int heapCapacity;
    void resize() {
        T* tmp = heap;
        heapCapacity *= 2;
        heap = new T[heapCapacity] {};
        for (int i = 1; i <= heapSize; i++) {
            heap[i] = move(tmp[i]);
        }
        delete[] tmp;
    }
    Comp comp;
public:
    minHeap(int capacity = 50) : heapCapacity(capacity), heapSize(0) {
        heap = new T[heapCapacity];
    }
    ~minHeap() { delete[] heap;}
    void push_heap(T val);
    void pop_heap();
    T& top() {
        if (heapSize == 0) throw domain_error("堆内没有元素！");
        return heap[1];
    }
    const T& top() const {
        if (heapSize == 0) throw domain_error("堆内没有元素！");
        return heap[1];
    }
    bool empty() { return heapSize == 0; }
    int size() const { return heapSize; }
};

template <typename T, typename Comp>
void minHeap<T, Comp>::push_heap(T val) {
    if (heapSize == heapCapacity - 1) resize();
    int cur_idx = ++heapSize;
    while (cur_idx != 1 && comp(heap[cur_idx / 2], val)) {
        heap[cur_idx] = heap[cur_idx / 2];
        cur_idx /= 2;
    }
    heap[cur_idx] = val;
}

template <typename T, typename Comp>
void minHeap<T, Comp>::pop_heap() {
    if (heapSize == 0) {
        throw domain_error("堆内没有元素！");
    }
    T val = move(heap[heapSize--]);
    int cur_idx = 1, child_idx = 2;
    while (child_idx <= heapSize) {
        if (child_idx < heapSize && comp(heap[child_idx], heap[child_idx + 1])) {
            child_idx++;
        }
        if (!comp(val, heap[child_idx])) {
            break;
        }
        heap[cur_idx] = heap[child_idx];
        cur_idx = child_idx;
        child_idx *= 2;
    }
    heap[cur_idx] = val;
}