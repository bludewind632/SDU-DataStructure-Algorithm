#include <iostream>
#include <stdexcept>
#include "my_array.h"

using namespace std;

template<typename T>
struct matrixTerm
{
    int row, col;
    T val;

    matrixTerm() = default;
    matrixTerm(int _row, int _col, T v) : row(_row), col(_col), val(v) {};
};

template<typename T>
my_array<matrixTerm<T>> MergeSort(my_array<matrixTerm<T>>& terms, int l, int r) {
    if (l > r) {
        my_array<matrixTerm<T>> terms_empty;
        return terms_empty;
    }
    if (l == r) {
        my_array<matrixTerm<T>> terms_only;
        terms_only.push_back(terms[l]);
        return terms_only;
    }
    int mid = l + (r - l) / 2;    
    my_array<matrixTerm<T>> terms_left = MergeSort(terms, l, mid);
    my_array<matrixTerm<T>> terms_right = MergeSort(terms, mid + 1, r);
    my_array<matrixTerm<T>> terms_sorted = merge(terms_left, terms_right);
    return terms_sorted;
}

template<typename T>
my_array<matrixTerm<T>> merge(const my_array<matrixTerm<T>>& terms_a, const my_array<matrixTerm<T>>& terms_b) {
    int i = 0, j = 0;
    my_array<matrixTerm<T>> terms_sorted;
    while (i < terms_a.size() && j < terms_b.size()) {
        if (terms_a[i].row == terms_b[j].row && terms_a[i].col == terms_b[j].col) {
            if (terms_a[i].val + terms_b[j].val != 0) {
                terms_sorted.push_back(matrixTerm<T>(terms_a[i].row, terms_a[i].col, terms_a[i].val + terms_b[j].val));
            }
            i++; j++;
        } else if ((terms_a[i].row < terms_b[j].row) || (terms_a[i].row == terms_b[j].row && terms_a[i].col < terms_b[j].col)) {
            terms_sorted.push_back(terms_a[i]);
            i++;
        } else {
            terms_sorted.push_back(terms_b[j]);
            j++;
        }
    }

    if (i == terms_a.size()) {
        while (j < terms_b.size()) {
            terms_sorted.push_back(terms_b[j]);
            j++;
        }
    } else {
        while (i < terms_a.size()) {
            terms_sorted.push_back(terms_a[i]);
            i++;
        }
    }

    return terms_sorted;
}


template<typename T>
class SparseMatrix
{
private:
    int rows, cols;
    my_array<matrixTerm<T>> terms;
    // terms始终保持有序(字典序)
public:
    SparseMatrix() : rows(0), cols(0) {}
    SparseMatrix(int _rows, int _cols) : rows(_rows), cols(_cols) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int v = 0;
                cin >> v;
                if (v) {
                    terms.push_back(matrixTerm<T>(i, j, v));
                }
            }
        }
    }
    SparseMatrix(int _rows, int _cols, int cnt) : rows(_rows), cols(_cols) {
        for (int k = 0; k < cnt; k++) {
            int i, j, v;
            cin >> i >> j >> v;
            i--; j--;
            terms.push_back(matrixTerm<T>(i, j, v));
        }
    }

    // 深拷贝
    SparseMatrix(const SparseMatrix& other) : rows(other.rows), cols(other.cols) {
        terms.clear();
        for (int i = 0; i < other.terms.size(); i++) {
            terms.push_back(other.terms[i]);
        }
    }

    SparseMatrix& operator= (const SparseMatrix& other) {
        if (this == &other) {
            return *this;
        }
        rows = other.rows;
        cols = other.cols;
        terms.clear();
        for (int i = 0; i < other.terms.size(); i++) {
            terms.push_back(other.terms[i]);
        }

        return *this;
    }

    int getRow() { return rows; }
    int getCol() { return cols; }
    T& getVal(int row, int col) {
        for (int i = 0; i < terms.size(); i++) {
            if (terms[i].row == row && terms[i].col == col) {
                return terms[i].val;
            }
            return 0;
        }
    }
    // 转置
    void transpose();
    // Add加法
    bool add(const SparseMatrix<T>& b);
    // Multiply乘法
    bool multiply(const SparseMatrix<T>& b);
    // output输出
    void output();
};

// 快速转置算法
template<typename T>
void SparseMatrix<T>::transpose() {
    if (terms.size() == 0) return;
    int n = terms.size();
    int* pos = new int[cols + 1] {0};
    // 求每列元素个数
    for (int i = 0; i < n; i++) {
        int j = terms[i].col + 1;
        pos[j]++;
    }
    // 前缀和数组求每列起始位置
    for (int i = 1; i <= cols; i++) {
        pos[i] += pos[i - 1];
    }
    // 统计名次
    int* rank = new int[n] {0};
    for (int i = 0; i < n; i++) {
        int j = terms[i].col;
        rank[i] = pos[j];
        pos[j]++;
    }

    for (int i = 0; i < n; i++) {
        while (rank[i] != i) {
            swap(terms[i], terms[rank[i]]);
            swap(rank[i], rank[rank[i]]);
        }
    }
    for (int i = 0; i < n; i++) {
        swap(terms[i].row, terms[i].col);
    }

    swap(rows, cols);
    delete[] pos;
    delete[] rank;
}
// O(cols + K), K = terms.size()

// 合并加法
template<typename T>
bool SparseMatrix<T>::add(const SparseMatrix<T>& b) {
    if (rows != b.rows || cols != b.cols) {
        *this = b;
        return false;
    }

    SparseMatrix<T> c;
    c.rows = rows, c.cols = cols;
    c.terms = merge(terms, b.terms);
    *this = c;
    return true;
}
// O(K), K = terms.size() + b.terms.size()

// 乘法
template<typename T>
bool SparseMatrix<T>::multiply(const SparseMatrix<T>& b) {
    if (cols != b.rows) {
        *this = b;
        return false;
    }

    SparseMatrix<T> c;
    c.rows = rows;
    c.cols = b.cols;
    int* pos_row = new int[b.rows + 1] {0};
    for (int i = 0; i < b.terms.size(); i++) {
        pos_row[b.terms[i].row + 1]++;
    }
    for (int i = 0; i < b.rows; i++) {
        pos_row[i + 1] += pos_row[i];
    }

    int idx_a = 0;
    int* sum = new int[b.cols] {0};
    for (int i = 0; i < rows; i++) {
        while (idx_a < terms.size() && terms[idx_a].row == i) {
            int col_a = terms[idx_a].col;
            int val_a = terms[idx_a].val;
            for (int j = pos_row[col_a]; j < pos_row[col_a + 1]; j++) {
                sum[b.terms[j].col] += val_a * b.terms[j].val;
            }
            idx_a++;
        }
        for (int k = 0; k < b.cols; k++) {
            if (sum[k] != 0) {
                c.terms.push_back(matrixTerm<T>(i, k, sum[k]));
                sum[k] = 0;
            }
        }
    }

    delete[] sum;
    delete[] pos_row;
    *this = c;
    return true;
}
// O(kb + rb + ka * cb + ra * cb):
// ka = a.terms.size(), kb = b.terms.size(), a矩阵ra行ca列, b矩阵rb行cb列

// Output输出
template<typename T>
void SparseMatrix<T>::output() {
    cout << rows << ' ' << cols << '\n';
    int idx = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (idx < terms.size() && i == terms[idx].row && j == terms[idx].col) {
                cout << terms[idx++].val;
            } else {
                cout << 0;
            }
            cout << " ";
        }
        cout << '\n';
    }
}

void process(int w) {
    int id;
    SparseMatrix<int> A;
    int n = 0, m = 0, t = 0;
    for (int i = 0; i < w; i++) {
        cin >> id;
        if (id == 1) {
            cin >> n >> m;
            A = SparseMatrix<int>(n, m);
        } else if (id == 2) {
            cin >> n >> m;
            cin >> t;
            SparseMatrix<int> B(n, m, t);
            if (!A.multiply(B)) {
                cout << -1 << endl;
            }
        } else if (id == 3) {
            cin >> n >> m;
            cin >> t;
            SparseMatrix<int> B(n, m, t);
            if (!A.add(B)) {
                cout << -1 << endl;
            }
        } else if (id == 4) {
            A.output();
        } else if (id == 5) {
            A.transpose();
        } else {
            throw invalid_argument("你输入的什么玩意？");
        }
    }
}

int main() {
    int w = 0;
    cin >> w;
    process(w);
    return 0;
}