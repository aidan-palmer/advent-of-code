#include <bits/stdc++.h>

using namespace std;


// Find all indices of a char within a string
vector<int> find_all_chars(const string& s, const char& c) {
    vector<int> indices;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == c) {
            indices.push_back(i);
        }
    }
    return indices;
}


vector<string> extract_hypernets(const string& line,
    const vector<int>& open, const vector<int>& close) {
        int n = open.size();
        vector<string> hypernets;

        for (int i = 0; i < n; i++) {
            int start = open[i] + 1;
            int len = close[i] - start;
            string hnet = line.substr(start, len);
            hypernets.push_back(hnet);
        }
        return hypernets;
    }

vector<string> extract_non_hypernets(const string& line,
    const vector<int>& open, const vector<int>& close) {
        int n = open.size();
        vector<string> nhs;
        string first = line.substr(0, open[0]);
        nhs.push_back(first);
        int start, len, i;

        for (i = 0; i < n; i++) {
            start = close[i] + 1;
            if (start < line.size()) {
                if (i + 1 < n) {
                    len = open[i + 1] - start;
                    nhs.push_back(line.substr(start, len));
                } else {
                    nhs.push_back(line.substr(start));
                }
            }
        }
        return nhs;
    }


bool is_abba(const string& s) {
    int n = s.size();
    if (n != 4) {
        return false;
    }
    string first = s.substr(0, 2);
    string second = s.substr(2);
    if (first[0] == first[1]) {
        return false;
    }
    string rev = {second[1], second[0]};
    return first == rev;
}


bool has_abba(const string& s) {
    int n = s.size();
    if (n < 4) {
        return false;
    }
    for (int i = 0; i < n - 3; i++) {
        string sub = s.substr(i, 4);
        if (is_abba(sub)) {
            return true;
        }
    }
    return false;
}


bool supports_tls(
    const vector<string>& hypernets,
    const vector<string>& non_hypernets
) {
    for (const string& h : hypernets) {
        if (has_abba(h)) {
            return false;
        }
    }
    for (const string& nh : non_hypernets) {
        if (has_abba(nh)) {
            return true;
        }
    }
    return false;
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
    int ip_count = 0;

    while (getline(file, line)) {
        vector<int> open = find_all_chars(line, '[');
        vector<int> close = find_all_chars(line, ']');
        vector<string> hypernets = extract_hypernets(line, open, close);
        vector<string> non_hypernets = extract_non_hypernets(line, open, close);

        if (supports_tls(hypernets, non_hypernets)) {
            ip_count++;
        }
    }
    cout << ip_count << endl;
    return 0;
}