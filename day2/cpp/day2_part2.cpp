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
            return 6;
    }
}

int main() {

    int colour_counts[7] = {};

    for (char next_colour; (next_colour = getchar()) != EOF;) {
        int next_index = colour_index(next_colour);
        colour_counts[next_index]++;
    }

    long long int total_distance = 6ll * colour_counts[0];

    int distance_to_next_colour = 5; // Just in case one of the colours is missing

    for (int next_colour = 5; next_colour > 0; --next_colour) {
        if (colour_counts[next_colour] == 0) {
            --distance_to_next_colour;
            continue;
        }
        total_distance += distance_to_next_colour;
        distance_to_next_colour = 5;
        total_distance += 6ll * (colour_counts[next_colour] - 1);
    }

    printf("%lld\n", total_distance);

    return 0;
}
