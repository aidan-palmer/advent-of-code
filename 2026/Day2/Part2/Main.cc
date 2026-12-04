#include <bits/stdc++.h>

using namespace std;

string pattern = "roygbv";
string waypoints = pattern;

void init_waypoints(const string& program) {
    if (program.size() * pattern.size() > waypoints.size()) {
        int n = program.size() * pattern.size() - waypoints.size();
        for (int i = 0; i < n; i++) {
            waypoints += pattern;
        }
    }
}

int find_next_waypoint(int start, char color) {
    int n = waypoints.size();
    for (int i = start; i < n; i++) {
        if (waypoints[i] == color) {
            return i;
        }
    }
    cerr << "waypoint not found" << endl;
    return -1;
}

int total_distance(const string& program) {
    int index = 0;
    for (const char& c : program) {
        int next = find_next_waypoint(index + 1, c);
        index = next;
    }
    return index;
}

string rearrange_program(const unordered_set<char>& distinct) {
    string best_sequence = "rvbgyo";
    string to_remove;
    for (const char& c : best_sequence) {
        if (!distinct.contains(c)) {
            to_remove.push_back(c);
        }
    }
    for (const char& c : to_remove) {
        erase(best_sequence, c);
    }
    return best_sequence;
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
        init_waypoints(line);
        unordered_map<char, int> freq;
        string program;

        for (const char& c : line) {
            freq[c]++;
        }
        unordered_set<char> distinct;
        for (const auto& p : freq) {
            distinct.insert(p.first);
        }
        string rearranged = rearrange_program(distinct);
        for (const char& c : rearranged) {
            int n = freq[c];
            for (int i = 0; i < n; i++) {
                program.push_back(c);
            }
        }
        cout << total_distance(program) << endl;
    }
    return 0;
}
