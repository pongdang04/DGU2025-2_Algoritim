#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cstdlib>
#include <ctime>
#include <set>

using namespace std;

// 랜덤  문자열 생성
string generateRandomSequence(int length) {
    string sequence = "";
    string bases = "ACGT";
    int randnum;
    for (int i = 0; i < length; i++) {
        randnum = rand() % 4;
        sequence += bases[randnum];
    }

    return sequence;
}

// 문자열에서 18개 추출
string extractSubsequence(const string& sequence, int startPos) {
    return sequence.substr(startPos, 18);
}

// 2개의 미스매치 임의 발생
string createMismatch(string original) {
    string mutated = original;
    string bases = "ACGT";

    vector<int> positions;
    for (int i = 0; i < original.length(); i++) {
        positions.push_back(i);
    }

    for (int i = 0; i < 2; i++) {
        int randomIndex = rand() % positions.size();
        int pos = positions[randomIndex];
        positions.erase(positions.begin() + randomIndex);

        char originalBase = mutated[pos];
        char newBase;
        do {
            newBase = bases[rand() % 4];
        } while (newBase == originalBase);

        mutated[pos] = newBase;

        cout << "  Mismatch at position " << pos << ": " << originalBase << " -> " << newBase << endl;
    }

    return mutated;
}

// Phone Book 
map<string, vector<int>> createPhoneBook(const string& reference, int seedLength) {
    map<string, vector<int>> phoneBook;
    int refLen = reference.length();

    for (int i = 0; i <= refLen - seedLength; i++) {
        string seed = reference.substr(i, seedLength);
        phoneBook[seed].push_back(i);
    }

    return phoneBook;
}

// 두 문자열 간의 미스매치 개수 계산
int countMismatches(const string& str1, int start1, const string& str2, int start2, int length) {
    int mismatches = 0;
    for (int i = 0; i < length; i++) {
        if (start1 + i >= str1.length() || start2 + i >= str2.length()) {
            mismatches++;
            continue;
        }
        if (str1[start1 + i] != str2[start2 + i]) {
            mismatches++;
        }
    }
    return mismatches;
}

// Trivial Matching 
pair<int, int> trivialMatchWithMismatch(const string& reference, const string& goal, int maxMismatch = 2) {
    int comparisonCount = 0;
    int matchPosition = -1;
    int refLen = reference.length();
    int goalLen = goal.length();

    for (int i = 0; i <= refLen - goalLen; i++) {
        int mismatchCount = 0;

        // 각 위치에서 미스매치 개수 세기
        for (int j = 0; j < goalLen; j++) {
            comparisonCount++;
            if (reference[i + j] != goal[j]) {
                mismatchCount++;
                // 미스매치가 허용 범위를 초과하면 조기 종료
                if (mismatchCount > maxMismatch) {
                    break;
                }
            }
        }

        // 미스매치가 허용 범위 내면 매칭 성공
        if (mismatchCount <= maxMismatch) {
            matchPosition = i;
            break; // 첫 번째 매칭을 찾으면 종료
        }
    }

    return { matchPosition, comparisonCount };
}

pair<int, int> perfectMatch(const string& reference, const string& goal,
    const map<string, vector<int>>& phoneBook,
    int seedLength, int maxMismatch = 2) {
    int comparisonCount = 0;
    int matchPosition = -1;
    int goalLen = goal.length();

    // Goal을 3등분
    int part1Start = 0;
    int part2Start = seedLength;
    int part3Start = seedLength * 2;

    string seed1 = goal.substr(part1Start, seedLength);
    string seed2 = goal.substr(part2Start, seedLength);
    string seed3 = goal.substr(part3Start, seedLength);

    // 각 seed에 대해 phone book에서 검색
    set<int> candidatePositions;

    // Seed 1 
    if (phoneBook.find(seed1) != phoneBook.end()) {
        for (int pos : phoneBook.at(seed1)) {
            candidatePositions.insert(pos - part1Start);
        }
    }

    // Seed 2 
    if (phoneBook.find(seed2) != phoneBook.end()) {
        for (int pos : phoneBook.at(seed2)) {
            candidatePositions.insert(pos - part2Start);
        }
    }

    // Seed 3 
    if (phoneBook.find(seed3) != phoneBook.end()) {
        for (int pos : phoneBook.at(seed3)) {
            candidatePositions.insert(pos - part3Start);
        }
    }

    for (int pos : candidatePositions) {
        if (pos < 0 || pos + goalLen > reference.length()) {
            continue;
        }

        int mismatchCount = 0;
        for (int i = 0; i < goalLen; i++) {
            comparisonCount++;
            if (reference[pos + i] != goal[i]) {
                mismatchCount++;
                if (mismatchCount > maxMismatch) {
                    break;
                }
            }
        }

        if (mismatchCount <= maxMismatch) {
            matchPosition = pos;
            break;
        }
    }

    return { matchPosition, comparisonCount };
}

int main() {
    srand(time(0));
    // 1. 랜덤10000개 생성
    int referenceLength = 10000;
    int goalLength = 18;
    int seedLength = goalLength / 3; // 6

    cout << "\n[Step 1] Generating random reference sequence " << endl;
    string reference = generateRandomSequence(referenceLength);
    
    // 2. Phone Book 
    cout << "\n[Step 2] Creating Phone Book:" << endl;
    map<string, vector<int>> phoneBook = createPhoneBook(reference, seedLength);

    // 3. 랜덤 위치에서 18개 추출
    int extractPosition = rand() % (referenceLength - goalLength);
    cout << "\n[Step 3] Extracting " << goalLength << " bases"<< endl;
    string original18 = extractSubsequence(reference, extractPosition);
    cout << "Extracted sequence: " << original18 << endl;

    // 4. 2개 미스매치 임의 발생
    cout << "\n[Step 4] Creating 2 mismatches" << endl;
    string goal = createMismatch(original18);
    cout << "Original: " << original18 << endl;
    cout << "Goal:     " << goal << endl;

    // 5. Trivial Matching
    cout << "\n[Step 5-1] Trivial Matching" << endl;
    pair<int, int> trivialResult = trivialMatchWithMismatch(reference, goal, 2);
    cout << "  Match Position: " << trivialResult.first << endl;
    cout << "  Comparison Count: " << trivialResult.second << endl;

    if (trivialResult.first != -1) {
        cout << " Match FOUND!" << endl;

        int actualMismatches = countMismatches(reference, trivialResult.first, goal, 0, goalLength);
        cout << "  Actual mismatches: " << actualMismatches << endl;
    }
    else {
        cout << " Match NOT FOUND" << endl;
    }

    // 6. Perfect Matching 
    cout << "\n[Step 5-2] Perfect Matching" << endl;
    pair<int, int> perfectResult = perfectMatch(reference, goal, phoneBook, seedLength, 2);
    cout << "  Match Position: " << perfectResult.first << endl;
    cout << "  Comparison Count: " << perfectResult.second << endl;

    if (perfectResult.first != -1) {
        cout << "Match FOUND!" << endl;

        int actualMismatches = countMismatches(reference, perfectResult.first, goal, 0, goalLength);
        cout << "  Actual mismatches: " << actualMismatches << endl;
    }
    else {
        cout << "Match NOT FOUND" << endl;
    }

    return 0;
}
