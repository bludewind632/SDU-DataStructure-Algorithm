// 表达式计算
#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>

using namespace std;

// Stack(FIFO)
template<typename T>
class my_stack
{
private:
    T* arr;
    int stkSize;
    int stkCapacity;
    void resize() {
        T* tmp = arr;
        stkCapacity *= 2;
        arr = new T[stkCapacity];
        for (int i = 0; i < stkSize; i++) {
            arr[i] = move(tmp[i]);
        }
        delete[] tmp;
    }
public:
    my_stack(int _capacity = 50) : stkSize(0), stkCapacity(_capacity) {
        arr = new T[stkCapacity];
    }
    ~my_stack() {
        delete[] arr;
        stkSize = 0;
        stkCapacity = 0;
    }

    my_stack(const my_stack& other) : stkSize(other.stkSize), stkCapacity(other.stkCapacity) {
        arr = new T[stkCapacity];
        for (int i = 0; i < other.stkSize; i++) {
            arr[i] = other.arr[i];
        }
    }

    my_stack& operator= (const my_stack& other) {
        if (this == &other) {
            return *this;
        }
        stkSize = other.stkSize;
        stkCapacity = other.stkCapacity;
        delete[] arr;
        arr = new T[stkCapacity];
        for (int i = 0; i < stkSize; i++) {
            arr[i] = other.arr[i];
        }
        return *this;
    }

    bool empty() {
        return stkSize == 0;
    }
    void push(T val) {
        arr[stkSize++] = val;
        if (stkSize == stkCapacity) {
            resize();
        }
    }
    void pop() {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        stkSize--;
    }
    T& top() {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        return arr[stkSize - 1];
    }
    const T& top() const {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        return arr[stkSize - 1];
    }
};

void binaryOp(my_stack<double>& nums, my_stack<char>& signs);
// void MultiplyandDivision(my_stack<double>& nums, my_stack<char>& signs);

double calc(string s) {
    my_stack<double> nums;
    my_stack<char> signs;
    for (int i = 0; i < s.size(); i++) {
        char& ch = s[i];
        // 如果是数字
        if (ch >= '0' && ch <= '9') {
            double b = ch - '0';
            if (!signs.empty() && (signs.top() == '*' || signs.top() == '/')) {
                char sign = signs.top();
                signs.pop();
                double a = nums.top();
                nums.pop();
                if (sign == '*') nums.push(a * b);
                else nums.push(a / b);
            } else {
                nums.push(b);
            }
        }
        // 如果是乘除运算符或者左括号
        else if (ch == '(' || ch == '*' || ch == '/') {
            signs.push(ch);
        }
        // 如果是加减运算符
        else if (ch == '+' || ch == '-') {
            binaryOp(nums, signs);
            signs.push(ch);
        }
        // 如果是右括号
        else if (ch == ')') {
            binaryOp(nums, signs);
            signs.pop();
            if (!signs.empty() && (signs.top() == '*' || signs.top() == '/')) {
                char sign = signs.top();
                signs.pop();
                double b = nums.top();
                nums.pop();
                double a = nums.top();
                nums.pop();
                if (sign == '*') nums.push(a * b);
                else nums.push(a / b);
            }
        }
    }

    binaryOp(nums, signs);
    double ans = nums.top();
    return ans;
}

void binaryOp(my_stack<double>& nums, my_stack<char>& signs) {
    while (!signs.empty() && signs.top() != '(') {
        char sign = signs.top();
        signs.pop();
        double b = nums.top();
        nums.pop();
        double a = nums.top();
        nums.pop();
        // if (sign == '*') nums.push(a * b);
        // else if (sign == '/') nums.push(a / b);
        if (sign == '+') nums.push(a + b);
        else if (sign == '-') nums.push(a - b);
    }
}


int main() {
    int n = 0;
    cin >> n;
    double* ans = new double[n] {0.0};
    string expression = "";
    for (int i = 0; i < n; i++) {
        cin >> expression;
        ans[i] = calc(expression);
    }
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; i++) {
        cout << ans[i] << endl;
    }
    return 0;
}
