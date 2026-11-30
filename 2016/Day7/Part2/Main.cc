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

bool is_aba_or_bab(const string& s) {
    if (s.size() != 3) {
        return false;
    }
    return s[0] == s[2] && s[0] != s[1];
}

set<string> has_aba_or_bab(const string& s) {
    int n = s.size();
    set<string> abas;
    if (n < 3) {
        return abas;
    }
    for (int i = 0; i < n - 2; i++) {
        string sub = s.substr(i, 3);
        if (is_aba_or_bab(sub)) {
            abas.insert(sub);
        }
    }
    return abas;
}

string reverse_sequence(const string& s) {
    string reversed;
    reversed.push_back(s[1]);
    reversed.push_back(s[0]);
    reversed.push_back(s[1]);
    return reversed;
}

set<string> reverse_all(const set<string>& sequences) {
    set<string> reversed;
    for (const string& s : sequences) {
        reversed.insert(reverse_sequence(s));
    }
    return reversed;
}

bool supports_ssl(
    const vector<string>& hypernets,
    const vector<string>& supernets
) {
    set<string> supernet_set;
    for (const string& sn : supernets) {
        set<string> sa = has_aba_or_bab(sn);
        for (const string& s : sa) {
            supernet_set.insert(s);
        }
    }

    set<string> hypernet_set;
    for (const string& hn : hypernets) {
        set<string> hb = has_aba_or_bab(hn);
        for (const string& s : hb) {
            hypernet_set.insert(s);
        }
    }

    set<string> reversed = reverse_all(hypernet_set);
    for (const string& s : reversed) {
        if (supernet_set.contains(s)) {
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

        if (supports_ssl(hypernets, non_hypernets)) {
            ip_count++;
        }
    }
    cout << ip_count << endl;
    return 0;
}