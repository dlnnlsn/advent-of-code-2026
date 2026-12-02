#include <cstdio>

using namespace std;

constexpr int colour_index(const char colour) {
    switch (colour) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

int main() {

    long long int total_distance = 0;
    
    int current_index = 0;

    for (char next_colour; (next_colour = getchar()) != EOF;) {
        int next_index = colour_index(next_colour);
        if (next_index == -1) continue;

        int distance = next_index - current_index;
        if (distance <= 0) distance += 6;
        total_distance += distance;

        current_index = next_index;
    }

    printf("%lld\n", total_distance);

    return 0;
}
