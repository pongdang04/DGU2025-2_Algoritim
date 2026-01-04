#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

int main() {
    string bwt = "sm$intobriifoca";
    int n = bwt.length();

    cout << "BWT(T) = " << bwt << endl << endl;

    cout << "=== 1. BWT 중복 번호 부여 ===" << endl;
    vector<pair<char, int>> last_col;
    map<char, int> last_count;

    for (int i = 0; i < n; i++) {
        last_count[bwt[i]]++;
        last_col.push_back({ bwt[i], last_count[bwt[i]] });
        cout << bwt[i] << last_count[bwt[i]] << " ";
    }
    cout << endl << endl;

    //2
    cout << "=== 2. 정렬한 first col 생성 ===" << endl;
    vector<pair<char, int>> first_col = last_col;
    sort(first_col.begin(), first_col.end());

    cout << "First Column | Last Column" << endl;
    for (int i = 0; i < n; i++) {
        cout << first_col[i].first << first_col[i].second;
        cout << "           | ";
        cout << last_col[i].first << last_col[i].second << endl;
    }
    cout << endl;

    vector<int> lf_map(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (last_col[i] == first_col[j]) {
                lf_map[i] = j;
                break;
            }
        }
    }

    cout << "=== 3. 복원 ===" << endl;

    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (first_col[i].first == '$') {
            idx = i;
            break;
        }
    }


    string result = "";
    cout << "추적 과정:" << endl;

    for (int step = 0; step < n; step++) {
        cout << step << ": ";
        cout << "First[" << idx << "] = " << first_col[idx].first << first_col[idx].second;
        cout << " -> Last[" << idx << "] = " << last_col[idx].first << last_col[idx].second;

        char ch = last_col[idx].first;
        if (ch != '$') {
            result += ch;
        }

        int next_idx = lf_map[idx];
        cout << " -> 다음 Idx = " << next_idx << endl;
        idx = next_idx;
    }

    cout << endl;
    cout << "=== 최종 결과 ===" << endl;

    reverse(result.begin(), result.end());
    cout << "복원된 문자열: " << result << endl;

    return 0;
}