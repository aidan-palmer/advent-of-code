#include <bits/stdc++.h>

using namespace std;


vector<vector<bool>> grid;

int count_squares() {
    int count = 0;
    int n = grid.size();
    int m = grid[0].size();
    int i, j, k, dist;

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (grid[i][j]) {
                for (k = j + 1; k < m; k++) {
                    if (grid[i][k]) {
                        dist = k - j;
                        if (i + dist < n && grid[i + dist][j] && grid[i + dist][k]) {
                            count++;
                        }
                    }
                }
            }
            
        } 
    }
    return count;
}


int main(int argc, char **argv) {
    if (argc != 2) {
        cerr << "Incorrect usage\n";
        return 1;
    }
    fstream file(argv[1]);
    if (!file) {
        cerr << "Error: file not found.\n";
        return 2;
    }
    string line;

    while (getline(file, line)) {
        vector<bool> g;
        for (char& c : line) {
            if (c == '#') {
                g.push_back(true);
            } else {
                g.push_back(false);
            }
        }
        grid.push_back(g);
    }
    cout << count_squares() << endl;
    return 0;
}
