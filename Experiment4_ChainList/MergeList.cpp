#include "ChainList.h"

ChainList MergeList(ChainList& chain1, ChainList& chain2) {
    auto it1 = chain1.begin();
    auto it2 = chain2.begin();
    int n = chain1.size() + chain2.size();
    ListNode* dummy = new ListNode(0);
    ListNode* cur = dummy;
    while (it1 != chain1.end() && it2 != chain2.end()) {
        if (*it1 < *it2) {
            cur->next = new ListNode(*it1);
            it1++;
        } else{
            cur->next = new ListNode(*it2);
            it2++;
        }
        cur = cur->next;
    }

    // if (it1 == chain1.end()) {
    //     cur->next = new ListNode(*it2, it2->next);
    // } else {
    //     cur->next = new ListNode(*it1, it1->next);
    // }
    while (it1 != chain1.end()) {
        cur->next = new ListNode(*it1);
        cur = cur->next;
        it1++;
    }
    while (it2 != chain1.end()) {
        cur->next = new ListNode(*it2);
        cur = cur->next;
        it2++;
    }

    ChainList newChain(dummy->next, n);
    delete dummy;
    return newChain;
}

int XORChain(ChainList& chain) {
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
    ChainList chain1(arr1, N);
    ChainList chain2(arr2, M);
    chain1.sort();
    chain2.sort();
    ChainList newChain = MergeList(chain1, chain2);
    int ans[3] {};
    ans[0] = XORChain(chain1);
    ans[1] = XORChain(chain2);
    ans[2] = XORChain(newChain);

    for (int i = 0; i < 3; i++) {
        cout << ans[i] << endl;
    }

    return 0;
}


// ChainList MergeList(ChainList& chain1, ChainList& chain2) {
//     auto it1 = chain1.begin();
//     auto it2 = chain2.begin();
//     ChainList newChain;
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
