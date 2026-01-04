#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void PrintArray(int A[], int n, int step) {
    cout << step << " ";
    for (int i = 0; i < n; ++i) {
        cout << A[i] << " ";
    }
    cout << endl;
}

void Swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

//힙생성
void MakeHeap(int A[], int Root, int LastNode) {
    int Parent = Root;
    int RootValue = A[Root];
    int LeftSon = 2 * Parent + 1;
    int RightSon = LeftSon + 1;
    int Son;
    while (LeftSon <= LastNode) {
        if (RightSon <= LastNode && A[LeftSon] < A[RightSon])
            Son = RightSon;
        else
            Son = LeftSon;

        if (RootValue < A[Son]) {
            A[Parent] = A[Son];
            Parent = Son;
            LeftSon = 2 * Parent + 1;
            RightSon = LeftSon + 1;
        }
        else {
            break;
        }
    }
    A[Parent] = RootValue;
}

void BuildHeap(int A[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        MakeHeap(A, i, n - 1);
    }
}

void HeapSort(int A[], int n) {
    // 힙 생성
    BuildHeap(A, n);

    //1. 힙 생성 후 출력
    PrintArray(A, n, 1);

    // 정렬
    for (int i = n - 1; i > 0; --i) {
        Swap(&A[0], &A[i]);
        MakeHeap(A, 0, i - 1);
    }

    //2. 정렬 완료 후 출력
    PrintArray(A, n, 2);
}

int main() {
    const int n = 10;
    int A[n];

    srand(static_cast<unsigned int>(time(0)));
    for (int i = 0; i < n; ++i) {
        A[i] = rand() % 10000 + 1;
    }

    // 0. 랜덤값 출력
    PrintArray(A, n, 0);

    // 힙정렬
    HeapSort(A, n);

    return 0;
}
