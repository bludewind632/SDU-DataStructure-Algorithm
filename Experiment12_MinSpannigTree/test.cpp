// 快速排序Hoare双向指针法
#include <iostream>

using namespace std;

int partition(int* arr, int l, int r) {
    int pivot = arr[l];
    int key = l;
    while (l <= r) {
        while (l <= r && arr[l] <= pivot) l++;
        while (l <= r && arr[r] >= pivot) r--;
        if(l < r) swap(arr[l], arr[r]);
    }
    swap(arr[key], arr[r]);
    return r;
}

void QuickSort(int* arr, int l, int r) {
    if (l >= r) return;
    int mid = partition(arr, l, r);
    QuickSort(arr, l, mid - 1);
    QuickSort(arr, mid + 1, r);
}

int main() {
    int n = 0;
    cin >> n;
    int* arr = new int[n] {};
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    QuickSort(arr, 0, n - 1);
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    return 0;
}