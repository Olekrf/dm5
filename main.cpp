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


void preOrder(TreeNode* root) {
    if (root == nullptr) return;
    cout << root->val << " ";
    preOrder(root->left);
    preOrder(root->right);
}

void inOrder(TreeNode* root) {
    if (root == nullptr) return;
    bool needBrackets = (root->left != nullptr && root->right != nullptr);
    if (needBrackets) cout << "(";
    inOrder(root->left);
    cout << " " << root->val << " ";
    inOrder(root->right);
    if (needBrackets) cout << ")";
}

void postOrder(TreeNode* root) {
    if (root == nullptr) return;
    postOrder(root->left);
    postOrder(root->right);
    cout << root->val << " ";
}

double calc(TreeNode* root, double n, double m) {
    if (root->val == "n") return n;
    if (root->val == "m") return m;
    if (root->left == nullptr && root->right == nullptr) {
        return stod(root->val);
    }

    double L = calc(root->left, n, m);
    double R = calc(root->right, n, m);

    if (root->val == "+") return L + R;
    if (root->val == "-") return L - R;
    if (root->val == "*") return L * R;
    if (root->val == "/") return L / R;
    return 0;
}

int main() {

    TreeNode* root = new TreeNode("-");

    root->left = new TreeNode("+");
    root->left->left = new TreeNode("n");
    root->left->right = new TreeNode("/");
    root->left->right->left = new TreeNode("m");
    root->left->right->right = new TreeNode("+");
    root->left->right->right->left = new TreeNode("5");
    root->left->right->right->right = new TreeNode("n");

    // Права частина від мінуса: n * 3
    root->right = new TreeNode("*");
    root->right->left = new TreeNode("n");
    root->right->right = new TreeNode("3");

    double n, m;
    cout << "Введіть n та m: ";
    cin >> n >> m;

    cout << "\nПрефіксна форма:  ";
    preOrder(root);

    cout << "\nІнфіксна форма:   ";
    inOrder(root);

    cout << "\nПостфіксна форма: ";
    postOrder(root);

    cout << "\nРезультат:        " << calc(root, n, m) << "\n";

    return 0;
}