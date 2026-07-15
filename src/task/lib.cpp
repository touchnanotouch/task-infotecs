#include <algorithm>

#include "lib.h"


void sort_and_replace(std::string& str) {
    std::sort(str.begin(), str.end(), std::greater<char>());

    std::string result;
    result.reserve(str.size() * 2);

    for (char c : str) {
        if ((c - '0') % 2 == 0) {
            result += "KB";
        } else {
            result += c;
        }
    }

    str = result;
}


int sum_digits(const std::string& str) {
    int sum = 0;

    for (char c : str) {
        if (c >= '0' && c <= '9') {
            sum += c - '0';
        }
    }

    return sum;
}


bool check_divisible(const std::string& str) {
    if (str.size() <= 2) {
        return false;
    }

    int value = std::stoi(str);

    return value % 32 == 0;
}
