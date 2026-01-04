#include <iostream>
#include <queue>
#include <cmath>
#include <iomanip>
using namespace std;

// 노드
struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int key) {
    Node* newNode = new Node(key);
    // 빈트리
    if (!root) return newNode;

    Node* parent = nullptr;
    Node* current = root;
	// 삽입 위치
    while (current) {
        parent = current;
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }

    //부모를 찾은 이후 -> 값에 비교해서 자식으로 들어가기
    if (key < parent->key)
        parent->left = newNode;
    else
        parent->right = newNode;

    return root;
}

// 탐색
Node* search(Node* root, int key) {
    Node* current = root;
    while (current) {
        if (current->key == key)
            return current;
        else if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }
    return nullptr;
}

// min (삭제용)
Node* findMin(Node* node) {
    if (!node) return nullptr;
    while (node->left)
        node = node->left;
    return node;
}

// 삭제
Node* deleteNode(Node* root, int key) {
    Node* parent = nullptr;
    Node* current = root;

    // 삭제할 노드 탐색
    while (current && current->key != key) {
        parent = current;
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }
    if (!current) return root; // 못찾음

    // 1. 자식x
    if (!current->left && !current->right) {
        if (!parent) { // 루트 
            delete current;
            return nullptr;
        }
        if (parent->left == current) parent->left = nullptr;
        else parent->right = nullptr;
        delete current;
    }
    // 2. 자식이 하나인 경우
    else if (!current->left || !current->right) {
        Node* child = current->left ? current->left : current->right;
        if (!parent) { // 루트 
            delete current;
            return child;
        }
        if (parent->left == current) parent->left = child;
        else parent->right = child;
        delete current;
    }
    // 3. 자식이 둘 다 있는 경우
    else {
		// 오른쪽에서 min 찾기
        Node* succParent = current;
        Node* succ = current->right;
        while (succ->left) {
            succParent = succ;
            succ = succ->left;
        }
        current->key = succ->key;
        // 삭제
        if (succParent->left == succ)
            succParent->left = succ->right;
        else
            succParent->right = succ->right;
        delete succ;
    }
    return root;
}

// 트리 높이(for 출력)
int getHeight(Node* root) {
    if (!root) return 0;
    int height = 0;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        while (levelSize--) {
            Node* cur = q.front(); q.pop();
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        height++;
    }
    return height;
}

// 출력
void printTreeSide(Node* root) {
    if (!root) return;
    struct Item { Node* node; int depth; };
    queue<Item> q;
    q.push({ root, 0 });
    int prevDepth = -1;
    while (!q.empty()) {
        Item cur = q.front(); q.pop();
        if (cur.depth != prevDepth) {
            cout << endl;
            for (int i = 0; i < cur.depth; i++) cout << "    ";
            prevDepth = cur.depth;
        }
        cout << cur.node->key << " ";
        if (cur.node->left) q.push({ cur.node->left, cur.depth + 1 });
        if (cur.node->right) q.push({ cur.node->right, cur.depth + 1 });
    }
}

void printTreeShape(Node* root) {
    if (!root) {
        cout << "트리가 비어 있습니다.\n";
        return;
    }
    int height = getHeight(root);
    int maxWidth = pow(2, height) * 2;
    queue<Node*> q;
    q.push(root);

    for (int level = 1; level < height; level++) {
        int levelSize = q.size();
        int spaces = maxWidth / pow(2, level + 1);

        cout << setw(spaces);

        for (int i = 0; i < levelSize; i++) {
            Node* node = q.front();
            q.pop();

            if (node) {
                cout << node->key;
                q.push(node->left);
                q.push(node->right);
            }
            else {
                cout << " ";
                q.push(nullptr);
                q.push(nullptr);
            }
            cout << setw(spaces * 2);
        }
        cout << endl;
    }
}

// 해제
void freeTree(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* node = q.front(); q.pop();
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
        delete node;
    }
}

int main() {
    int insertData[] = { 26, 12, 8, 10, 22, 16, 14, 18, 20, 15 };
    int n = sizeof(insertData) / sizeof(insertData[0]);
    Node* root = nullptr;

    // 삽입
    for (int i = 0; i < n; i++)
        root = insert(root, insertData[i]);

    cout << "T1 :\n";
    printTreeShape(root);
    cout << endl;

    // 16 탐색
    Node* target = search(root, 16);
    if (target) {
        cout << "16 탐색 결과:\n";
        cout << "left : ";
        if (target->left) cout << target->left->key << endl;
        else cout << "없음" << endl;

        cout << "right : ";
        if (target->right) cout << target->right->key << endl;
        else cout << "없음" << endl;
    }
    cout << endl;

    // 12삭제 
    root = deleteNode(root, 12);
    cout << "노드 12 삭제\nT1:\n";
    printTreeShape(root);
    cout << endl;

	// 16 탐색
    target = search(root, 16);
    if (target) {
        cout << "삭제 후 16 탐색 결과:\n";
        cout << "left : ";
        if (target->left) cout << target->left->key << endl;
        else cout << "없음" << endl;

        cout << "right: ";
        if (target->right) cout << target->right->key << endl;
        else cout << "없음" << endl;
    }

    cout << "\n\n========================\n\n\n";

    Node* T2root = nullptr;
    for (int i = 1; i < 10; i++)
        T2root = insert(T2root,i*2);
    cout << "최악의 시간복잡도를 가지는 T2 :\n";
    printTreeSide(T2root);

    cout << endl;
    //free
    freeTree(root);

    return 0;
}
