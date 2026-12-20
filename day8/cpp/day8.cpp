#include <iostream>
#include <string>

using namespace std;

int main() {
    string label;
    string password;
    int start, length;

    cin >> label >> password;
    cin >> label >> label >> start;
    cin >> label >> label >> length;

    int current_length = password.size();

    password.resize(start + length);

    for (int N = 1; current_length < start + length - 1; ++N) {
        for (int k = 0; current_length < start + length - 1 && k < N; ++k) {
            password[current_length++] = password[2 * N - 2 - k];
        }
    }

    cout << password.substr(start - 1, length) << endl;

    return 0;
}
