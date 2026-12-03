#include <iostream>
#include <stdexcept>

using namespace std;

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


// Queue(FILO)
template<typename T>
class my_queue
{
private:
    T* que;
    int queLength;
    int idx_front, idx_back;
    // idx_front指向首元素的前一个位置
    // idx_back指向末尾元素所在位置
    void resize() {
        // 队列长度为queLength - 1时为满队列
        T* newQue = new T[queLength * 2];
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            // 没有形成环
            copy(que + start, que + idx_back + 1, newQue);
        } else {
            // 形成环
            copy(que + start, que + queLength, newQue);
            copy(que, que + idx_back + 1, newQue + queLength - start);
        }
        idx_front = 2 * queLength - 1;
        idx_back = queLength - 2;
        queLength *= 2;
        delete[] que;
        que = newQue;
    }
public:
    my_queue(int _queLength = 50) : queLength(_queLength), idx_front(0), idx_back(0) {
        que = new T[queLength];
    }
    ~my_queue() {
        delete[] que;
        queLength = 0;
        idx_front = 0; idx_back = 0;
    }
    my_queue(const my_queue<T>& other) : queLength(other.queLength) {
        que = new T[queLength];
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        if (idx_front == idx_back) return;
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            for (int i = start; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        } else {
            for (int i = start; i < queLength; i++) {
                que[i] = other.que[i];
            }
            for (int i = 0; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        }
    }
    my_queue& operator= (const my_queue<T>& other) {
        if (this == &other) {
            return *this;
        }
        queLength = other.queLength;
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        T* newQue = new T[queLength];
        if (idx_front != idx_back) {
            int start = (idx_front + 1) % queLength;
            if (start <= idx_back) {
                for (int i = start; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            } else {
                for (int i = start; i < queLength; i++) {
                    newQue[i] = other.que[i];
                }
                for (int i = 0; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            }
        }
        delete[] que;
        que = newQue;
        return *this;
    }
    bool empty() { return idx_front == idx_back; }
    T& front() { return que[(idx_front + 1) % queLength]; }
    T& back() {return que[idx_back]; }
    const T& front() const { return que[(idx_front + 1) % queLength]; }
    const T& back() const {return que[idx_back]; }
    void push(T val) {
        if ((idx_back + 1) % queLength == idx_front) {
            resize();
        }
        idx_back = (idx_back + 1) % queLength;
        que[idx_back] = val;
    }
    void pop() {
        if (idx_front == idx_back) {
            throw domain_error("队列不能为空！");
        }
        idx_front = (idx_front + 1) % queLength;
        que[idx_front].~T();
    }
};

template<typename T>
struct TreeNode
{
    T val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(T v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(v), left(l), right(r) {}
};

template<typename T>
class BinaryTree
{
private:
    TreeNode<T>* root;
    int treeSize = 0;
    void pre_dfs(TreeNode<T>* node) {
        if (!node) return;
        cout << node->val << " ";
        pre_dfs(node->left);
        pre_dfs(node->right);
    }
    // void in_dfs(TreeNode<T>* node) {
    //     if (!node) return;
    //     in_dfs(node->left);
    //     cout << node->val << " ";
    //     in_dfs(node->right);
    // }
    // void post_dfs(TreeNode<T>* node) {
    //     if (!node) return;
    //     post_dfs(node->left);
    //     post_dfs(node->right);
    //     cout << node->val << " ";
    // }
    int height(TreeNode<T>* node) {
        if (!node) return 0;
        return max(height(node->left), height(node->right)) + 1;
    }
    int quantity(TreeNode<T>* node) {
        my_queue<TreeNode<T>*> q;
        q.push(node);
        int cnt = 1;
        while (!q.empty()) {
            TreeNode<T>* cur = q.front();
            q.pop();
            if (cur->left) {
                q.push(cur->left);
                cnt++;
            }
            if (cur->right) {
                q.push(cur->right);
                cnt++;
            }
        }
        return cnt;
    }
    // TreeNode<T>* find(TreeNode<T>* node, int id) {
    //     if (!node) return nullptr;
    //     if (node->val == id) return node;
    //     if (find(node->left, id)) return find(node->left, id);
    //     else return find(node->right, id);
    // }
    void release(TreeNode<T>* node) {
        if (!node) return;
        if (node->left) release(node->left);
        if (node->right) release(node->right);
        delete node;
    }
public:
    BinaryTree(TreeNode<T>* _root, int _treeSize) : root(_root), treeSize(_treeSize) {}
    BinaryTree(int n) : treeSize(n) {
        root = new TreeNode<T>(1);
        TreeNode<T>** arr = new TreeNode<T>*[n + 1];
        int l, r;
        arr[1] = root;
        for (int i = 1; i <= n; i++) {
            cin >> l >> r;
            if (l != -1) {
                arr[l] = new TreeNode<T>(l);
                arr[i]->left = arr[l];
            }
            if (r != -1) {
                arr[r] = new TreeNode<T>(r);
                arr[i]->right = arr[r];
            }
        }     
    }
    ~BinaryTree() {
        release(root);
    }
    void layer_order();
    void pre_order() { pre_dfs(root); cout << "\n"; }
    // void in_order() { in_dfs(root); cout << "\n"; }
    // void post_order() { post_dfs(root); cout << "\n"; }
    void in_order();
    void post_order();
    void all_height();
    void all_quantity();
};

// 层次遍历
template<typename T>
void BinaryTree<T>::layer_order() {
    my_queue<TreeNode<T>*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode<T>* cur = q.front();
        q.pop();
        cout << cur->val << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::in_order() {
    TreeNode<T>* node = root;
    my_stack<TreeNode<T>*> stk;
    // TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        // last_visited = peek;
        cout << peek->val << " ";
        // && peek->right != last_visited
        if (peek->right) {
            node = peek->right;
        }
        stk.pop();
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::post_order() {
    TreeNode<T>* node = root;
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            cout << peek->val << " ";
            last_visited = peek;
            stk.pop();
        }
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::all_height() {
    int* h = new int [treeSize + 1] {};
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* node = root;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            if (peek->left && peek->right) h[peek->val] = max(h[peek->left->val], h[peek->right->val]) + 1;
            else if (peek->left) h[peek->val] = h[peek->left->val] + 1;
            else if (peek->right) h[peek->val] = h[peek->right->val] + 1;
            else h[peek->val] = 1;
            last_visited = peek;
            stk.pop();
        }
    }

    for (int i = 1; i <= treeSize; i++) {
        cout << h[i] << " ";
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::all_quantity() {
    int* q = new int [treeSize + 1] {};
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* node = root;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            if (peek->left && peek->right) q[peek->val] = q[peek->left->val] + q[peek->right->val] + 1;
            else if (peek->left) q[peek->val] = q[peek->left->val] + 1;
            else if (peek->right) q[peek->val] = q[peek->right->val] + 1;
            else q[peek->val] = 1;
            last_visited = peek;
            stk.pop();
        }
    }

    for (int i = 1; i <= treeSize; i++) {
        cout << q[i] << " ";
    }
    cout << "\n";
}

// 1. 根据前序遍历和中序遍历先建树后遍历
TreeNode<int>* buildTree(int* pre_order, int* in_order, int n) {
    if (n == 0) return nullptr;
    TreeNode<int>* root = new TreeNode<int>(pre_order[0]);
    my_stack<TreeNode<int>*> stk;
    stk.push(root);
    int inorder_index = 0;
    for (int i = 1; i < n; i++) {
        TreeNode<int>* node = new TreeNode<int>(pre_order[i]);
        TreeNode<int>* peek = stk.top();
        if (peek->val != in_order[inorder_index]) {
            peek->left = node;
        } else {
            while (!stk.empty() && stk.top()->val == in_order[inorder_index]) {
                peek = stk.top();
                stk.pop();
                inorder_index++;
            }
            peek->right = node;
        }
        stk.push(node);
    }
    return root;
}

int main() {
    int n = 0;
    cin >> n;
    int* pre_order = new int[n] {};
    int* in_order = new int[n] {};
    for (int i = 0; i < n; i++) {
        cin >> pre_order[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> in_order[i];
    }
    TreeNode<int>* root = buildTree(pre_order, in_order, n);
    BinaryTree<int> tree(root, n);
    tree.post_order();
}