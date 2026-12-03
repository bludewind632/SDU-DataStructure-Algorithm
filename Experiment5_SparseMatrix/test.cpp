#include <vector>
#include <iostream>

using namespace std;

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    arr.push_back(6);
    for (int& x : arr) {
        cout << x << endl;
    }
    return 0;
}