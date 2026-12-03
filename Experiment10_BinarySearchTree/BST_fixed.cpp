// 带索引的二叉搜索树
#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
struct TreeNode {
    T val;
    int leftSize = 0; // leftSize: 左子树的节点数目
    TreeNode<T>* left;
    TreeNode<T>* right;
    TreeNode(T v = 0, int lsz = 0, TreeNode<T>* l = nullptr, TreeNode<T>* r = nullptr) : val(v), leftSize(lsz), left(l), right(r) {}
};

template <typename T>
class BinarySearchTree
{
private:
    TreeNode<T>* root;
    int treeSize;
    void in_dfs(TreeNode<T>* node) {
        if (!node) return;
        in_dfs(node->left);
        cout << node->val << " ";   
        in_dfs(node->right);
    }
public:
    BinarySearchTree() : root(nullptr), treeSize(0) {}
    ~BinarySearchTree() { release(root); treeSize = 0; }
    bool find(T val, int& res);
    int insert(T val);
    int erase(T val);
    bool find_rank(int k, int& res);
    int erase_rank(int k);
    void release(TreeNode<T>* node) {
        if (!node) return;
        if (node->left) release(node->left);
        if (node->right) release(node->right);
        delete node;
    }
    void output() {
        in_dfs(root);
    }
};

template <typename T>
bool BinarySearchTree<T>::find(T val, int& res) {
    TreeNode<T>* cur = root;
    res = val;
    while (cur && cur->val != val) {
        res ^= cur->val;
        if (cur->val < val) {
            cur = cur->right;
        } else {
            cur = cur->left;
        }
    }
    if (!cur) {
        res = 0;
        return false;
    } else {
        return true;
    }
}

template <typename T>
int BinarySearchTree<T>::insert(T val) {
    // 插入元素已存在
    int res = 0;
    if (find(val, res)) return 0;
    // 根节点为空
    if (!root) { root = new TreeNode<T>(val, 0); treeSize++; return 0; }
    TreeNode<T>* pa = nullptr;
    TreeNode<T>* cur = root;
    res = 0;
    while (cur) {
        pa = cur;
        res ^= cur->val;
        if (cur->val < val) {
            cur = cur->right;
        } else {
            cur->leftSize++;
            cur = cur->left;
        }
    }
    if (pa->val < val) {
        pa->right = new TreeNode<T>(val, 0);
    } else {
        pa->left = new TreeNode<T>(val, 0);
    }
    treeSize++;
    return res;
}

// 情况比我想得要复杂得多
template <typename T>
int BinarySearchTree<T>::erase(T val) {
    // 该元素不存在
    int res = 0;
    if (!find(val, res)) return 0;
    TreeNode<T>* pa = nullptr;
    TreeNode<T>* cur = root;
    res = val;
    while (cur && cur->val != val) {
        pa = cur;
        res ^= cur->val;
        if (cur->val < val) {
            cur = cur->right;
        } else {
            cur->leftSize--;
            cur = cur->left;
        }
    }
    // 情况1
    if (cur->left && cur->right) {
        // 寻找右子树中最小的孩子
        TreeNode<T>* pa_right = cur;
        TreeNode<T>* min_right = cur->right;
        while (min_right->left) {
            pa_right = min_right;
            min_right->leftSize--;
            min_right = min_right->left;
        }
        cur->val = min_right->val;
        if (pa_right->left == min_right) {
            pa_right->left = min_right->right;
        }
        else {
            pa_right->right = min_right->right;
        }
        delete min_right;
    } 
    // 情况2
    else if (cur->left) {
        if (!pa) root = cur->left;
        else {
            if (pa->left == cur) pa->left = cur->left;
            else pa->right = cur->left;
        }
        delete cur;
    }
    else if (cur->right) {
        if (!pa) root = cur->right;
        else {
            if (pa->left == cur) pa->left = cur->right;
            else pa->right = cur->right;
        }
        delete cur;
    }
    // 情况3
    else {
        if (!pa) cur = nullptr;
        else if (pa->left == cur) pa->left = nullptr;
        else pa->right = nullptr;
        delete cur;
    }
    treeSize--;
    return res;
}

// 查询第k个元素
template <typename T>
bool BinarySearchTree<T>::find_rank(int k, int& res) {
    if (k <= 0 || k > treeSize) return false;
    k = k - 1;
    TreeNode<T>* cur = root;
    res = 0;
    while (k >= 0) {
        res ^= cur->val;
        if (cur->leftSize == k) {
            break;
        } else if (cur->leftSize > k) {
            cur = cur->left;
        } else {
            k = k - (cur->leftSize + 1);
            cur = cur->right;
        }
    }
    return true;
}

template <typename T>
int BinarySearchTree<T>::erase_rank(int k) {
    if (k <= 0 || k > treeSize) return 0;
    k = k - 1;
    TreeNode<T>* pa = nullptr;
    TreeNode<T>* cur = root;
    int res = 0;
    while (k >= 0) {
        res ^= cur->val;
        if (cur->leftSize == k) {
            break;
        } else if (cur->leftSize > k) {
            pa = cur;
            cur->leftSize--;
            cur = cur->left;
        } else {
            pa = cur;
            k = k - (cur->leftSize + 1);
            cur = cur->right;
        }
    }
    // 情况1
    if (cur->left && cur->right) {
        TreeNode<T>* pa_right = cur;
        TreeNode<T>* min_right = cur->right;
        while (min_right->left) {
            pa_right = min_right;
            min_right->leftSize--;
            min_right = min_right->left;
        }
        cur->val = min_right->val;
        if (pa_right->left == min_right) {
            pa_right->left = min_right->right;
        }
        else {
            pa_right->right = min_right->right;
        }
        delete min_right;
    }
    // 情况2
    else if (cur->left) {
        if (!pa) root = cur->left;
        else {
            if (pa->left == cur) pa->left = cur->left;
            else pa->right = cur->left;
        }
        delete cur;
    } else if (cur->right) {
        if (!pa) root = cur->right;
        else {
            if (pa->left == cur) pa->left = cur->right;
            else pa->right = cur->right;
        }
        delete cur;
    }
    // 情况3
    else {
        if (!pa) cur = nullptr;
        else if (pa->left == cur) pa->left = nullptr;
        else pa->right = nullptr;
        delete cur;
    }
    treeSize--;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m = 0;
    cin >> m;
    BinarySearchTree<int> bst;
    int a, b;
    int* ans = new int[m] {};
    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        switch(a) {
            case 0:
            ans[i] = bst.insert(b); break;
            case 1:
            bst.find(b, ans[i]); break;
            case 2:
            ans[i] = bst.erase(b); break;
            case 3:
            bst.find_rank(b, ans[i]); break;
            case 4:
            ans[i] = bst.erase_rank(b); break;
        }
    }

    for (int i = 0; i < m; i++) {
        cout << ans[i] << "\n";
    }
    bst.output();
    return 0;
}