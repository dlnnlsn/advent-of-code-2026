#include <iostream>

using namespace std;

// There is probably a more efficient algorithm, but the inputs have been quite small

bool possible_instruction_list_length(const string& barcode, int list_length) {
    for (int offset = 0; offset < list_length; ++offset) {
        char colour = '?';
        for (int index = offset; index < barcode.size(); index += list_length) {
            if (colour == '?') {
                colour = barcode[index];
                continue;
            }
            if (barcode[index] == '?') {
                continue;
            }
            if (barcode[index] != colour) {
                return false;
            }
        }
    }
    return true;
}

int minimum_instruction_list_length(const string& barcode) {
    for (int list_length = 1; list_length <= barcode.size(); ++list_length) {
        if (possible_instruction_list_length(barcode, list_length)) {
            return list_length;
        }
    }
    // The entire length of the barcode is always valid,
    // so that *should* have been discovered in the loop above
    return barcode.size();
}

int main() {

    int total_list_length = 0;
    
    string barcode;
    while (cin >> barcode) {
        total_list_length += minimum_instruction_list_length(barcode);
    }

    cout << total_list_length << endl;

    return 0;
}
