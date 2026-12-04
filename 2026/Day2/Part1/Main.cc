#include <bits/stdc++.h>

using namespace std;

string pattern = "roygbv";
string waypoints = pattern;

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
    string program;

    while (getline(file, line)) {
        program = line;
        if (program.size() * pattern.size() > waypoints.size()) {
            int n = program.size() * pattern.size() - waypoints.size();
            for (int i = 0; i < n; i++) {
                waypoints += pattern;
            }
        }
        int index = 0;
        for (const char& c : program) {
            int next = find_next_waypoint(index + 1, c);
            index = next;
        }
        cout << index << endl;
    }
    return 0;
}
