#include "ChainList.h"

template <typename T>
ChainList<T> MergeList(ChainList<T>& chain1, ChainList<T>& chain2) {
    auto it1 = chain1.begin();
    auto it2 = chain2.begin();
    int n = chain1.size() + chain2.size();
    ListNode<T>* dummy = new ListNode<T>(0);
    ListNode<T>* cur = dummy;
    while (it1 != chain1.end() && it2 != chain2.end()) {
        if (*it1 < *it2) {
            cur->next = new ListNode<T>(*it1);
            it1++;
        } else{
            cur->next = new ListNode<T>(*it2);
            it2++;
        }
        cur = cur->next;
    }

    while (it1 != chain1.end()) {
        cur->next = new ListNode<T>(*it1);
        cur = cur->next;
        it1++;
    }
    while (it2 != chain1.end()) {
        cur->next = new ListNode<T>(*it2);
        cur = cur->next;
        it2++;
    }

    ChainList<T> newChain(dummy->next, n);
    delete dummy;
    return newChain;
}

template <typename T>
int XORChain(ChainList<T>& chain) {
    auto it = chain.begin();
    int idx = 0, sum = 0;
    while (it != chain.end()) {
        sum += idx ^ (*it);
        it++;
        idx++;
    }
    return sum;
}

int main() {
    int N, M;
    cin >> N >> M;
    int *arr1 = new int[N], *arr2 = new int[M];
    for (int i = 0; i < N; i++) {
        cin >> arr1[i];
    }
    for (int i = 0; i < M; i++) {
        cin >> arr2[i];
    }
    ChainList<int> chain1(arr1, N);
    ChainList<int> chain2(arr2, M);
    chain1.sort();
    chain2.sort();
    ChainList<int> newChain = MergeList(chain1, chain2);
    int ans[3] {};
    ans[0] = XORChain(chain1);
    ans[1] = XORChain(chain2);
    ans[2] = XORChain(newChain);

    for (int i = 0; i < 3; i++) {
        cout << ans[i] << endl;
    }

    return 0;
}


// ChainList<T> MergeList(ChainList<T>& chain1, ChainList<T>& chain2) {
//     auto it1 = chain1.begin();
//     auto it2 = chain2.begin();
//     ChainList<T> newChain;
//     int idx = 0;
//     while (it1 != chain1.end() && it2 != chain2.end()) {
//         if (*it1 < *it2) {
//             newChain.insert(idx++, *it1);
//             it1++;
//         } else{
//             newChain.insert(idx++, *it2);
//             it2++;
//         }
//     }

//     if (it1 == chain1.end()) {
//         while (it2 != chain2.end()) {
//             newChain.insert(idx++, *it2);
//             it2++;
//         }
//     } else {
//         while (it1 != chain1.end()) {
//             newChain.insert(idx++, *it1);
//             it1++;
//         }
//     }

//     return newChain;
// }
