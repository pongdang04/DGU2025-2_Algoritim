#include<iostream>
#include<vector>

using namespace std;

int main() {
	int length, minIndex, tmpSwap;
	cout << "Enter length of the array: ";
	cin >> length;
	vector<int> inputV(length, 0);

	//input of the elements
	cout << "0. ";
	for (int i = 0; i < length; i++) {
		cin >> inputV[i];
	}
	
	for (int i = 0; i < length-1; i++) {
		minIndex = i;
		//get minIndex inside this boudary
		for (int j = i + 1; j < length; j++) {
			if (inputV[minIndex] > inputV[j]) {
				minIndex = j;
			}
		}
		//swap first value of the boundary <-> value of minIndex 
		if (minIndex != i) {
			tmpSwap = inputV[i];
			inputV[i] = inputV[minIndex];
			inputV[minIndex] = tmpSwap;
		}

		//print result after current traversal
		cout << i +1 << ". ";
		for (int j = 0; j < length; j++) {
			cout << inputV[j] << " ";
		}
		cout << "\n";
	}
}