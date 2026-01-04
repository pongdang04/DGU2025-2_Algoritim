#include <iostream>
#include <iomanip>
#include <queue>
#include <string>
#include <vector>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node* left, * right, * parent;

    Node(int data) {
        this->data = data;
        color = RED;
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
public:
    Node* root;
    RedBlackTree() { root = nullptr; }

    // ---- Left rotation ----
    void rotateLeft(Node*& root, Node*& x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nullptr)
            y->left->parent = x;

        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    // ---- Right rotation ----
    void rotateRight(Node*& root, Node*& x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
            y->right->parent = x;

        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->right = x;
        x->parent = y;
    }

    // ---- Fix Insert ----
    void fixInsert(Node*& root, Node*& pt) {
        Node* parent_pt = nullptr;
        Node* grand_parent_pt = nullptr;

        while ((pt != root) && (pt->color == RED) &&
            (pt->parent->color == RED)) {

            cout << "문제: 적색 노드의 부모도 적색입니다." << endl;

            parent_pt = pt->parent;
            grand_parent_pt = pt->parent->parent;
            if (parent_pt == grand_parent_pt->left) {
                Node* uncle_pt = grand_parent_pt->right;

                if (uncle_pt != nullptr && uncle_pt->color == RED) {
                    cout << "parent=left, uncle=red\n";
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    if (pt == parent_pt->right) {
                        cout << "parent=left, uncle=black, right\n"
                            << "rotate left on parent\n";
                        rotateLeft(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }
                    cout << "parent=left, uncle=black, left\n"
                        << "rotate right on grandparent\n";
                    rotateRight(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
            else {
                Node* uncle_pt = grand_parent_pt->left;
                if (uncle_pt != nullptr && uncle_pt->color == RED) {
                    cout << "parent=right, uncle=red\n";
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    if (pt == parent_pt->left) {
                        cout << "parent=right, uncle=black, left\n"
                            << "rotate right on parent\n";
                        rotateRight(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }
                    cout << "parent=right, uncle=black, right\n"
                        << "rotate left on grandparent\n";
                    rotateLeft(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
        }

        root->color = BLACK;
    }

    // ---- Simple BST insert ----
    Node* BSTInsert(Node* root, Node* pt) {
        if (root == nullptr)
            return pt;

        if (pt->data < root->data) {
            root->left = BSTInsert(root->left, pt);
            root->left->parent = root;
        }
        else if (pt->data > root->data) {
            root->right = BSTInsert(root->right, pt);
            root->right->parent = root;
        }
        return root;
    }

    void insert(int data) {
        Node* pt = new Node(data);
        root = BSTInsert(root, pt);
        fixInsert(root, pt);
    }

    // ---- Visual print ----
    void printVisual(Node* root, int space, int height = 10) {
        if (root == nullptr)
            return;
        space += height;
        printVisual(root->right, space);
        cout << endl;
        for (int i = height; i < space; i++)
            cout << " ";
        string color = (root->color == RED) ? "R" : "B";
        cout << root->data << "(" << color << ")" << endl;
        printVisual(root->left, space);
    }

    void printTree() {
        cout << "\n=====================\n";
        printVisual(root, 0);
        cout << "\n=====================\n";
    }

    // ---- Error Checking ----
    void checkViolations(Node* node) {
        if (node == nullptr) return;

        // (1) Root must be black
        if (node == root && node->color == RED) {
            cout << "오류: 루트가 적색입니다. (노드값 = " << node->data << ")\n";
        }

        // (2) Red node cannot have red children
        if (node->color == RED) {
            if (node->left && node->left->color == RED)
                cout << "오류: 적색 노드(" << node->data << ")의 왼쪽 자식("
                << node->left->data << ")도 적색입니다.\n";
            if (node->right && node->right->color == RED)
                cout << "오류: 적색 노드(" << node->data << ")의 오른쪽 자식("
                << node->right->data << ")도 적색입니다.\n";
        }

        checkViolations(node->left);
        checkViolations(node->right);
    }
};

int main() {
    RedBlackTree tree;
    vector<int> arr = { 20, 15, 14, 12, 13, 1, 17, 18 };
    for (int a : arr) {
        cout << "\n>>> 삽입: " << a << endl;
        tree.insert(a);

        // 위반 검사
        tree.checkViolations(tree.root);

        // 트리 출력
        tree.printTree();
    }
    return 0;
}
