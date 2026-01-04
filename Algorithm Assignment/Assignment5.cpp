#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int Minimum(int A[], int n) {
    int min = A[0];
    for (int i = 1; i < n; i++) {
        if (min > A[i]) min = A[i];
    }
    return min;
}

int Maximum(int A[], int n) {
    int max = A[0];
    for (int i = 1; i < n; i++) {
        if (max < A[i]) max = A[i];
    }
    return max;
}

void FindMinMax(int A[], int n, int* Minimum, int* Maximum) {
    int min, max;
    *Minimum = A[0];
    *Maximum = A[0];
    int i = 1;
    for (; i < n - 1; i += 2) {
        if (A[i] < A[i + 1]) {
            min = A[i];
            max = A[i + 1];
        }
        else {
            min = A[i + 1];
            max = A[i];
        }
        if (min < *Minimum) *Minimum = min;
        if (max > *Maximum) *Maximum = max;
    }
    // 홀수 개인 경우의 처리
    if (i < n) {
        if (A[i] < *Minimum) *Minimum = A[i];
        if (A[i] > *Maximum) *Maximum = A[i];
    }
}

int main() {
    const int SIZE = 1000;
    int A[SIZE];
    
    //random value 1000개 생성
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < SIZE; ++i) {
        A[i] = rand() % 100000 + 1; 
    }

    // Minimum, Maximum 
    int min1 = Minimum(A, SIZE);
    int max1 = Maximum(A, SIZE);
    cout << "Minimum() 함수로 찾은 최소값: " << min1 << endl;
    cout << "Maximum() 함수로 찾은 최대값: " << max1 << endl;

    // FindMinMax
    int min2, max2;
    FindMinMax(A, SIZE, &min2, &max2);
    cout << "FindMinMax() 함수로 찾은 최소값: " << min2 << endl;
    cout << "FindMinMax() 함수로 찾은 최대값: " << max2 << endl;

    return 0;
}
