#include "ChainList.h"
#include <iostream>

using namespace std;

int main() {
    int arr[] {1, 2, 3, 4, 5};
    ChainList chain(arr, 5);
    auto it = chain.begin();
    cout << it->val << endl;
    cout << it->next->val << endl;
    int ans = chain.output();
    cout << ans << endl;
    int idx = chain.find(4);
    cout << idx << endl;
    return 0;
}