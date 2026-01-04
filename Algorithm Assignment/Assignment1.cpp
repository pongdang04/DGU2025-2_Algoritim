#include<iostream>
#include<vector>
using namespace std;

void GreedyChange(int amount, const vector<int>& coins, vector<int>& result) {
    while(amount>0)
		for (int i = coins.size() - 1; i >= 0; i--) {
			if (amount >= coins[i]) {
				amount -= coins[i];
				result[i]++;
				break;
			}
		}
}

void BetterGreedyChange(int amount, const vector<int>& coins, vector<int>& result) {
    int remain = amount;
    for (int i = coins.size() - 1; i >= 0; i--) {
        result[i] = remain / coins[i];
        remain = remain % coins[i];
    }
}

int main() {
    int M1, M2, coinLength;
    vector<int> coins(5);
    coins[0] = 1;
    coins[1] = 5;
    coins[2] = 10;
    coins[3] = 20;
    coins[4] = 25;

    vector<int> result1(5);
    vector<int> result2(5);
    M2= 37;
    M1= 40;
    coinLength = 5;

    // default setting
    for (int i = 0; i < coinLength; i++) {
        result1[i] = 0;
        result2[i] = 0;
    }

	GreedyChange(M1, coins, result1);
    
    BetterGreedyChange(M2, coins, result2);
	cout << "GreedyChange result: ";
	for (int i = 0; i < coinLength; i++) {
		cout << result1[i] << " ";
	}
    cout << "BetterGreedyChange result: ";
    for (int i = 0; i < coinLength; i++) {
        cout << result2[i] << " ";
    }
    cout << endl;
}
