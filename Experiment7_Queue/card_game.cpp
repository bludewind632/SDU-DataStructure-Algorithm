// 无队列版本
#include <iostream>
#include <cmath>

using namespace std;

int card_game(int n) {
    if (n & (n - 1) == 0) {
        return n;
    }
    int last_digit = n;
    int rounds = 0;
    while (n) {
        if (n % 2) {
            last_digit = last_digit - (1 << rounds);
            n = (n + 1) / 2;
        }
        else n /= 2;
        // cout << n << ", " << last_digit << endl;
        if (n & (n - 1) == 0) {
            return last_digit;
        }
        rounds++;
    }
    return last_digit;
}

int main() {
    int n = 0;
    cin >> n;
    int ans = card_game(n);
    cout << ans << endl;
    return 0;
}