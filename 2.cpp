#include <iostream>
#include <string>

using namespace std;

struct TreeNode {
    string val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string v) {
        val = v;
        left = nullptr;
        right = nullptr;
    }
};

void inOrder(TreeNode* root) {
    if (root == nullptr) return;
    bool isOp = (root->left != nullptr);
    if (isOp) cout << "(";
    inOrder(root->left);
    cout << root->val;
    inOrder(root->right);
    if (isOp) cout << ")";
}

void postOrder(TreeNode* root) {
    if (root == nullptr) return;
    postOrder(root->left);
    postOrder(root->right);
    cout << root->val << " ";
}

int calc(TreeNode* root) {
    if (root->left == nullptr && root->right == nullptr) {
        return stoi(root->val);
    }
    int L = calc(root->left);
    int R = calc(root->right);

    if (root->val == "+") return L + R;
    if (root->val == "-") return L - R;
    if (root->val == "*") return L * R;
    return 0;
}

int main() {
    // Дерево для виразу (3 + (2 - 1)) * (7 + 6)
    TreeNode* root = new TreeNode("*");

    // Ліва дужка: 3 + (2 - 1)
    root->left = new TreeNode("+");
    root->left->left = new TreeNode("3");
    root->left->right = new TreeNode("-");
    root->left->right->left = new TreeNode("2");
    root->left->right->right = new TreeNode("1");

    // Права дужка: 7 + 6
    root->right = new TreeNode("+");
    root->right->left = new TreeNode("7");
    root->right->right = new TreeNode("6");

    cout << "Вираз у ЗПН:    ";
    postOrder(root);

    cout << "\nІнфіксний запис: ";
    inOrder(root);

    cout << "\nРезультат:       " << calc(root) << "\n";

    return 0;
}
