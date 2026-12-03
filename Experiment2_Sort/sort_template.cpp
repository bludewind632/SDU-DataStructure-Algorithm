// 排序模板
#include <iostream>

using namespace std;

template<typename T>
class Sort 
{
public:
    // 名次排序
    int* getRank(T* arr, int n) {
        int* rank = new int[n] {};
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[j] <= arr[i]) rank[i]++;
                else rank[j]++;
            }
        }
        return rank;
    }

    // Time: O(n * (n - 1) / 2) --> O(n * n)
    //
    // int* getRank(T* arr, int n) {
    //     int* rank = new int[n] {};
    //     for (int i = 0; i < n; i++) {
    //         for (int j = 0; j < n; j++) {
    //             if (i != j && arr[j] <= arr[i]) rank[i]++;
    //         }
    //     }
    // }

    void rankSort(T* arr, int n) {
        int* rank = getRank(arr, n);
        for (int i = 0; i < n; i++) {
            while (rank[i] != i) {
                swap(arr[i], arr[rank[i]]);
                swap(rank[i], rank[rank[i]]);
            }
        }
    }
    // Time: O(n - 1) --> O(n)
    // Memo: O(1)

    // 及时终止的选择排序
    void selectionSort(T* arr, int n) {
        for (int i = n - 1; i > 0; i--) {
            int max_idx = 0;
            // 检查剩余数组是否已经有序
            bool isSorted = true;
            for (int j = 1; j <= i; j++) {
                if (arr[j] > arr[max_idx]) {
                    max_idx = j;
                } else {
                    isSorted = false;
                }
            }
            if (isSorted) break;
            swap(arr[i], arr[max_idx]);
        }
    }
    // Time: O(n * (n - 1) / 2) --> O(n * n)
    // Memo: O(1)

    // 及时终止的冒泡排序
    void bubbleSort(T* arr, int n) {
        for (int i = 0; i < n; i++) {
            // 检查剩余数组中是否发生交换
            bool isSwapped = false;
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    isSwapped = true;
                    swap(arr[j], arr[j + 1]);
                }
            }
            if (!isSwapped) break;
        }
    }
    // Time: O(n * (n - 1) / 2) --> O(n * n)
    // Memo: O(1)

    void insertionSort(T* arr, int n) {
        for (int i = 1; i < n; i++) {
            int j = i;
            int val = arr[j];
            while (j > 0 && val < arr[j - 1]) {
                arr[j] = arr[j - 1];
                j--;
            }
            arr[j] = val;
        }
    }
    // Time: O(n * (n - 1) / 2) --> O(n * n)
    // Memo: O(1)
};


int main() {
    int n = 0;
    cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    Sort<int> sort;
    sort.rankSort(arr, n);
    for (int i = 0; i < n; i++) {
        cout << arr[i] << ' ';
    }
    cout << endl;

    delete[] arr;
    return 0;
}