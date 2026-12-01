#include <bits/stdc++.h>

using namespace std;


int ids_product(const vector<int>& v) {
    int prod = 1;
    int n = v.size();
    for (int i = n - 1; i > n - 4; i--) {
        prod *= v[i];
    }
    return prod;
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
    int id;
    map<int, int> common;

    while (getline(file, line)) {
        id = stoi(line);
        common[id]++;
    }
    vector<int> sorted;
    for (const auto& p : common) {
        if (sorted.empty()) {
            sorted.push_back(p.first);
        } else {
            int index = 0;
            for (int i = sorted.size() - 1; i >= 0; i--) {
                if (p.second > common[sorted[i]]) {
                    index = i + 1;
                    break;
                }
            }
            sorted.insert(sorted.begin() + index, p.first);
        }
    }
    cout << ids_product(sorted) << endl;
    return 0;
}
