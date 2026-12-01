#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::size_t> KMPFailureFunction(const std::string& pattern) {
    const std::size_t len = pattern.size();
    std::vector<std::size_t> table(len, 0);

    if (len == 0) {
        return table;
    }

    std::size_t pos = 1;      
    std::size_t matched = 0;  

    while (pos < len) {
        if (pattern[matched] == pattern[pos]) {
            table[pos] = matched + 1;
            ++pos;
            ++matched;
        } else if (matched > 0) {
            matched = table[matched - 1];
        } else {
            table[pos] = 0;
            ++pos;
        }
    }

    return table;
}

long long KMPMatch(const std::string& text, const std::string& pattern) {
    const std::size_t textLen = text.size();
    const std::size_t patLen = pattern.size();

    if (patLen == 0) {
        return 0;
    }
    if (patLen > textLen) {
        return -1;
    }

    const std::vector<std::size_t> table = KMPFailureFunction(pattern);

    std::size_t t = 0;  
    std::size_t p = 0;  

    while (t < textLen) {
        if (pattern[p] == text[t]) {
            if (p == patLen - 1) {
                return static_cast<long long>(t - patLen + 1);
            }
            ++t;
            ++p;
        } else if (p > 0) {
            p = table[p - 1];
        } else {
            ++t;
        }
    }

    return -1;
}

int main() {
    std::string pattern;
    std::string text;

    std::cout << "Enter the pattern: ";
    if (!std::getline(std::cin, pattern)) {
        std::cerr << "Error: Unable to read the pattern.\n";
        return 1;
    }
    if (pattern.empty()) {
        std::cerr << "Error: Pattern cannot be empty.\n";
        return 1;
    }

    std::cout << "Enter the text: ";
    if (!std::getline(std::cin, text)) {
        std::cerr << "Error: Unable to read the text.\n";
        return 1;
    }

    const std::vector<std::size_t> table = KMPFailureFunction(pattern);

    std::size_t largest = pattern.size() - 1;
    for (std::size_t k = 0; k < table.size(); ++k) {
        largest = std::max(largest, table[k]);
    }

    const int digits = static_cast<int>(std::to_string(largest).size());
    const int colWidth = std::max(5, digits + 2);
    const int labelWidth = 18;

    std::cout << "\nFailure Function Table\n";

    std::cout << std::left << std::setw(labelWidth) << "Pattern index i";
    for (std::size_t k = 0; k < pattern.size(); ++k) {
        std::cout << std::right << std::setw(colWidth) << k;
    }
    std::cout << '\n';

    std::cout << std::left << std::setw(labelWidth) << "Failure value f(i)";
    for (std::size_t k = 0; k < table.size(); ++k) {
        std::cout << std::right << std::setw(colWidth) << table[k];
    }
    std::cout << '\n';

    const long long index = KMPMatch(text, pattern);

    std::cout << "\nKMP Pattern Matching Result\n";
    if (index == -1) {
        std::cout << "Pattern not found in the text.\n";
    } else {
        std::cout << "Pattern found in the text.\n";
        std::cout << "Starting index (zero-based): " << index << '\n';
        std::cout << "Starting position (one-based): " << index + 1 << '\n';
    }

    return 0;
}
