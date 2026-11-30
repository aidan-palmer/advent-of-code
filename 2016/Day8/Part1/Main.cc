#include <bits/stdc++.h>

using namespace std;

#define WIDTH 50
#define HEIGHT 6

vector<vector<bool>> display(HEIGHT, vector<bool>(WIDTH, false));

struct Operation {
    string op_type;
    int a;
    int b;
};

/*
void init_display() {
    for (int row = 0; row < HEIGHT; row++) {
        vector<bool> r;
        for (int col = 0; col < WIDTH; col++) {
            r.push_back(false);
        }
    }
}*/

void create_rect(int width, int height) {

}

void rotate_row(int row, int dist) {

}

void rotate_col(int col, int dist) {

}

Operation parse_op(const vector<string>& op) {

}

void exec_op(Operation op) {

}

int count_pixels() {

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
    string token;
    while (getline(file, line)) {
        stringstream stream(line);
        vector<string> tokens;

        while (getline(stream, token, ' ')) {
            tokens.push_back(token);
        }
        Operation op = parse_op(tokens);
        exec_op(op);
    }
    cout << count_pixels() << endl;
    return 0;
}
