#include <fstream>
#include <iostream>
#include <string>

std::string find_minimal_wildcard_pattern(const std::string& input);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <input-file>\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << '\n';
        return 1;
    }

    std::string bar_code;
    std::string part2_bar_code;
    int part1_code_step_count = 0;

    // This code is expecting unix style new line in the file and no whitespace characters
    // in the input line. So I'm not checking for \r or spaces, etc. to clean the string.
    // The expectationis the inpt is proeprly foratted, fits pattern and does not contain errors.
    while(std::getline(in, bar_code)) {
        if(bar_code.empty()) continue; // Don't process empty lines
        std::string min_pattern = find_minimal_wildcard_pattern(bar_code);\
        part1_code_step_count += min_pattern.size();

        // Part 2
        part2_bar_code.append(bar_code);
    }

    // Part 2 calculation
    std::string  part2_pattern = find_minimal_wildcard_pattern(part2_bar_code);
    int  part2_code_step_count = part2_pattern.size();

    // Results
    std::cout << "Part 1: " << part1_code_step_count << std::endl;
    std::cout << "Part 2: " << part2_code_step_count << std::endl;
}

std::string find_minimal_wildcard_pattern(const std::string& input) {

    std::string pattern;

    // If input is all ? - just 1 string pattern matches - return anything
    if(input.find_first_not_of('?') == std::string::npos) return "r";

    int n = input.size();

    for(int k = 1; k < n; k++) { // Try different size pattersn from 1... string size
        pattern = std::string(k, '?'); // Create string of k * '?'
        bool is_valid = true;

        // check pattern against all it's slots in the input (i MOD k)
        for(int i = 0; i < n; i++) {
            char ch = input.at(i);
            if(ch != '?') {
                int ch_slot = i % k; // Get position of the checked char in pattern

                if(pattern.at(ch_slot) == '?') { // If the position in the pattern is still ?
                    pattern.at(ch_slot) = ch;
                } else if(pattern.at(ch_slot) != ch){ // If the char doesn't match the char
                                                      // on the correct position of the pattern
                    is_valid = false;
                    break;
                }
            }
        }
        // If the pattern ends up having at least one cahr. The case of the input being all ?
        // has alredy been handled, so no need to check here.
        if(is_valid && pattern.find_first_not_of('?') != std::string::npos) {
            return pattern;
        }
    }
    return input;
}
