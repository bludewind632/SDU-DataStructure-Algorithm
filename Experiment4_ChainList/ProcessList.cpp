#include "ChainList.h"


void process(int N, int Q) {
    ChainList<int> arr;
    for (int i = 0; i < N; i++) {
        int v;
        cin >> v;
        arr.insert(i, v);
    }

    int* menu = new int[Q];
    int* ans = new int[Q];
    int outSize = 0;
    int idx = 0, val = 0;
    for (int i = 0; i < Q; i++) {
        cin >> menu[i];
        switch(menu[i]){
            case 1:
            cin >> idx >> val;
            arr.insert(idx, val);
            break;
            
            case 2:
            cin >> val;
            if (!arr.erase(val)) ans[outSize++] = -1;
            break;
            
            case 3:
            arr.reverse();
            break;
            
            case 4:
            cin >> val;
            ans[outSize++] = arr.find(val);
            break;

            case 5:
            ans[outSize++] = arr.output();
            break;
        }
    }

    for (int i = 0; i < outSize; i++) {
        cout << ans[i] << endl;
    }
}

int main() {
    int N, Q;
    cin >> N >> Q;
    
    process(N, Q);
    
    return 0;
}

// 10 5
// 0 1 2 3 4 5 6 7 8 9
// 1 10 10
// 2 10
// 3
// 4 5
// 5

// 9 8 7 6 5 4 3 2 1 0