#include <iostream>
#include <vector>
#include <algorithm> 

using namespace std;

const int ROWS = 5;
const int COLS = 5;

int rightWeight[ROWS][COLS - 1] = {
    {5, 1, 8, 2},
    {6, 15, 3, 7},
    {1, 10, 3, 5},
    {4, 2, 9, 6},
    {3, 8, 2, 10}
};
int downWeight[ROWS - 1][COLS] = {
    {3, 10, 4, 2, 7},
    {5, 3, 10, 3, 6},
    {1, 4, 9, 2, 5},
    {7, 2, 8, 3, 6}
};

void printPath(const vector<pair<int, int>>& p) {
    for (size_t i = 0; i < p.size(); ++i) {
        cout << "(" << p[i].second << ", " << p[i].first << ")";
        if (i < p.size() - 1) {
            cout << " -> ";
        }
    }
    cout << endl;
}

// Greedy
void greedy() {
    vector<pair<int, int>> path;
    int r = 0, c = 0;
    long cost = 0;
    path.push_back({ r, c });

    while (r < ROWS - 1 || c < COLS - 1) {
        if (r == ROWS - 1) {
            cost += rightWeight[r][c];
            c++;
        }
        else if (c == COLS - 1) {
            cost += downWeight[r][c];
            r++;
        }
        else {
            if (downWeight[r][c] > rightWeight[r][c]) {
                cost += downWeight[r][c];
                r++;
            }
            else {
                cost += rightWeight[r][c];
                c++;
            }
        }
        path.push_back({ r, c });
    }
    cout << "[Greedy]" << "\n";
    cout << "최대 비용: " << cost << "\n";
    cout << "경로: ";
    printPath(path);
}

// Exhaustive (DFS)
 long maxCost = -1; 
vector<pair<int, int>> bestPath;

void dfs(int r, int c, long currentCost, vector<pair<int, int>>& currentPath) {
    currentPath.push_back({ r, c });

    if (r == ROWS - 1 && c == COLS - 1) {
        if (currentCost > maxCost) {
            maxCost = currentCost;
            bestPath = currentPath;
        }
        currentPath.pop_back(); 
        return;
    }

    if (c < COLS - 1) {
        dfs(r, c + 1, currentCost + rightWeight[r][c], currentPath);
    }
    if (r < ROWS - 1) {
        dfs(r + 1, c, currentCost + downWeight[r][c], currentPath);
    }

    currentPath.pop_back(); 
}

void exhaustive() {
    maxCost = -1;
    bestPath.clear();
    vector<pair<int, int>> currentPath;
    dfs(0, 0, 0, currentPath);

    cout << "\n[Exhaustive]" << "\n";
    cout << "최대 비용: " << maxCost << "\n";
    cout << "경로: ";
    printPath(bestPath);
}

int main() {
    greedy();
    exhaustive();

    return 0;
}