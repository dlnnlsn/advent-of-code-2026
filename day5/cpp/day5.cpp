#include <cstdio>
#include <unordered_set>
#include <vector>

using namespace std;

enum OperationType {
    APPEND_DIGIT,
    MULTIPLY,
    DIVIDE,
    REPLACE_DIGIT,
    OCTAL,
    BACKSPACE,
};

struct Operation {
    OperationType type;
    int argument1;
    int argument2;
};

int convert_to_octal(int value) {
    int place_value = 1;
    int octal = 0;

    while (value > 0) {
        octal += (place_value * (value % 8));
        place_value *= 10;
        value /= 8;
    }

    return octal;
}

int replace_digit(int value, int from_digit, int to_digit) {
    int place_value = 1;
    int new_value = 0;

    if (value == 0) {
        if (from_digit == 0) {
            return to_digit;
        }
        else {
            return 0;
        }
    }

    while (value > 0) {
        int digit = value % 10;
        if (digit == from_digit) {
            digit = to_digit;
        }
        new_value += place_value * digit;
        place_value *= 10;
        value /= 10;
    }

    return new_value;
}

int apply_operation(const Operation& operation, int value) {
    switch (operation.type) {
        case OperationType::APPEND_DIGIT:
            return 10 * value + operation.argument1;
        case OperationType::MULTIPLY:
            return value * operation.argument1;
        case OperationType::DIVIDE:
            return value / operation.argument1;
        case OperationType::REPLACE_DIGIT:
            return replace_digit(value, operation.argument1, operation.argument2);
        case OperationType::OCTAL:
            return convert_to_octal(value);
        case OperationType::BACKSPACE:
            return value / 10;
    }
    return 0;
}

class ValueCounter {
private:
    unordered_set<int> values;
    int total = 0;
public:
    void add_value(int value) {
        if (values.count(value) == 0) {
            values.insert(value);
            total += value;
        }
    } 

    int get_total() {
        return total;
    }
};

int main() {

    vector<Operation> operations;

    int argument1, argument2;
    char operation_type;

    while (scanf("%c", &operation_type) == 1) {
        if (operation_type != '[') {
            continue;
        }
        if (scanf("%d", &argument1) == 1) {
            if (scanf("->%d]", &argument2) == 1) {
                operations.emplace_back(OperationType::REPLACE_DIGIT, argument1, argument2);
            }
            else {
                operations.emplace_back(OperationType::APPEND_DIGIT, argument1, 0);
                scanf("]");
            }
        }
        else if (scanf("*%d]", &argument1)) {
            operations.emplace_back(OperationType::MULTIPLY, argument1, 0);
        }
        else if (scanf("/%d]", &argument1)) {
            operations.emplace_back(OperationType::DIVIDE, argument1, 0);
        }
        else if (scanf("%c", &operation_type) == 1) {
            if (operation_type == 'o') {
                operations.emplace_back(OperationType::OCTAL, 0, 0);
                scanf("ct]");
            }
            else if (operation_type == 'b') {
                operations.emplace_back(OperationType::BACKSPACE, 0, 0);
                scanf("ksp]");
            }
        } 
    }

    ValueCounter obtainable_values;

    for (const Operation& operation1 : operations) {
        int value1 = apply_operation(operation1, 0);
        obtainable_values.add_value(value1);
        for (const Operation& operation2 : operations) {
            int value2 = apply_operation(operation2, value1);
            obtainable_values.add_value(value2);
            for (const Operation& operation3 : operations) {
                int value3 = apply_operation(operation3, value2);
                obtainable_values.add_value(value3);
            }
        }
    }

    printf("%d\n", obtainable_values.get_total());

    return 0;
}
