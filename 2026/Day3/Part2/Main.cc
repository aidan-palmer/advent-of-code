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

int count_squares_offset() {
    int count = 0;
    int n = grid.size();
    int m = grid[0].size();
    int i, j, k, l;

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (grid[i][j]) {
                for (k = i + 1; k < n; k++) {
                    for (l = j + 1; l < m; l++) {
                        if (grid[k][l]) {
                            int x_dist = l - j;
                            int y_dist = k - i;
                            int a_row = k + x_dist;
                            int a_col = l - y_dist;
                            int b_row = k - x_dist;
                            int b_col = l - (x_dist + y_dist);

                            if ((a_row < n && a_col >= 0 && b_row >= 0 && b_col >= 0) &&
                                (grid[a_row][a_col] && grid[b_row][b_col])) {
                                    count++;
                                }
                        }
                    }
                }
            }    
        } 
    }
    return count;
    // Doesn't work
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
    int square_count = count_squares();
    square_count += count_squares_offset();
    cout << square_count << endl;
    return 0;
}
