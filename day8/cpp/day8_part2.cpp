#include <cmath>
#include <iostream>
#include <string>

using namespace std;

char get_password_character(const string& password, long long int index) {
    while (index > password.length()) {
        long long int N = (-1.0 + sqrt(8*(double)index - 8*password.size() + 1.0)) / 2;
        long long int block_end = password.size() + N * (N + 1) / 2;
        index -= block_end;
        if (index == 0) {
            index = N;
            continue;
        }
        index = 2 * N + 2 -  index;
    }

    return password[index - 1];
}

int main() {

    string label, password;
    long long int start; int length;

    cin >> label >> password;
    cin >> label >> label >> start;
    cin >> label >> label >> length;

    start += 100000000000000;

    for (long long int index = start; index < start + length; ++index) {
        cout << get_password_character(password, index);
    }
    cout << endl;

    return 0;
}

