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
    int part1_code_step_count = 0;

    // This code is expecting unix style new line in the file and no whitespace characters
    // in the input line. So I'm not checking for \r or spaces, etc. to clean the string.
    // The expectationis the inpt is proeprly foratted, fits pattern and does not contain errors.
    while(std::getline(in, bar_code)) {
        if(bar_code.empty()) continue; // Don't process empty lines
        std::string min_pattern = find_minimal_wildcard_pattern(bar_code);\
        part1_code_step_count += min_pattern.size();
        //std::cout << bar_code << " : " << min_pattern << std::endl;
    }

    // Results
    std::cout << "Part 1: " << part1_code_step_count << std::endl;
}

std::string find_minimal_wildcard_pattern(const std::string& input) {

    std::string pattern;

    if(input.find_first_not_of('?') == std::string::npos) return "r";

    int n = input.size();

    for(int k = 1; k < n; k++) {
        pattern = std::string(k, '?'); // Create string of k * '?'
        bool is_valid = true;

        // check pattern against all it's slots in the input (i MOD k)
        for(int i = 0; i < n; i++) {
            char ch = input.at(i);
            if(ch != '?') {
                int ch_slot = i % k;

                if(pattern.at(ch_slot) == '?') {
                    pattern.at(ch_slot) = ch;
                } else if(pattern.at(ch_slot) != ch){
                    is_valid = false;
                    break;
                }
            }
        }
        if(is_valid && pattern.find_first_not_of('?') != std::string::npos) {
            return pattern;
        }
    }
    return input;
}
