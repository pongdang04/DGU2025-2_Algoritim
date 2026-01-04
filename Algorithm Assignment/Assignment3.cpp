#include<iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

//swap two elements
void Swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

//divide array
int Partition(int A[], int Left, int Right) {
    //standrad value
    int PartElem = Left;
    int Value = A[PartElem];

    while (true) {
        //move untill Left && Right gets incorrect value
        while (A[++Left] >Value);
        while (A[--Right]<Value);

        if (Left < Right)
            Swap(&A[Left], &A[Right]);
        else// it the searching is done
            break;
    }
    //swap standard element with right one
    Swap(&A[PartElem], &A[Right]);
    //return the location of the standard element
    return Right;
}

void PrintArray(int A[], int size, int step) {
    cout << step << ": ";
    for (int i = 0; i < size; ++i)
        cout << A[i] << " ";
    cout << endl;
}

void QuickSort(int A[], int Left, int Right, int size, int& step) {
    if (Right > Left) {
        int k = Partition(A, Left, Right + 1);
        step++;
        PrintArray(A, size, step);
        QuickSort(A, Left, k - 1, size, step);
        QuickSort(A, k + 1, Right, size, step);
    }
}

int main() {
    const int N = 10;
    int A[N];
    srand((unsigned int)time(0));

    //10 random values
    for (int i = 0; i < N; ++i)
        A[i] = rand() % 10000+1;

    //reset step
    int step = 0;
    PrintArray(A, N, step);

    QuickSort(A, 0, N - 1, N, step);
    return 0;
}