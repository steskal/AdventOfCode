#include <cctype>
#include <cmath>
#include <fstream>
#include <format>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {
    constexpr char delimiter {' '};
    constexpr int MAX_NO_OF_BUTTON_PRESSES {3};
    constexpr int DISPLAY_DIGITS_LIMIT {4};
}

std::vector<std::string> split_buttons(std::string input, char delimiter);
std::vector<std::function<int(int)>> get_actions_from_input(std::string input, char delimiter);
void trim_button(std::string& button);
void print_uint_set(std::set<unsigned int> input);
unsigned int sum_uint_set(std::set<unsigned int> input);
unsigned int part1(std::vector<std::function<int(int)>> actions);
unsigned int part2(std::vector<std::function<int(int)>> actions);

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


    // Expecting only one line in the file! I'm not testing it if it really is. I'll just read
    // the first line
    std::string input;
    std::getline(in, input);
    //std::vector buttons = split_buttons(input, delimiter);

    std::vector actions = get_actions_from_input(input, delimiter);
    // Print result
    std::cout << "Part 1: " << part1(actions) << std::endl;
    std::cout << "Part 2: " << part2(actions) << std::endl;

}

std::vector<std::string> split_buttons(std::string input, char delimiter) {
    std::vector<std::string> buttons;
    std::stringstream ss(input);
    std::string button;

    while(std::getline(ss, button, delimiter)) {
        buttons.push_back(button);
    }

    return buttons;
}

std::vector<std::function<int(int)>> get_actions_from_input(std::string input, char delimiter) {

    std::vector<std::function<int(int)>> actions;
    std::vector buttons = split_buttons(input, delimiter);

    for (std::string button : buttons) {
        trim_button(button);

        // [bksp]
        if(button == "bksp") {
            actions.push_back([](int x) { return x / 10; });
            continue;
        }

        // [oct]
        if(button == "oct") {
            actions.push_back([](int x) {
                std::string octal_str = std::format("{:o}", x);
                return std::stoi(octal_str);
            });
            continue;
        }

        // [A->B]
        if(std::size_t pos = button.find("->") != std::string::npos) {
            // I'm expecting only one digit here at the start and one digit just after ->.
            // Anything else is error input
            char cfirst_digit = button.at(0);
            char csecond_digit = button.at(pos + 2);

            if(std::isdigit(cfirst_digit) && std::isdigit(csecond_digit)) {
                int first_digit = cfirst_digit - '0'; //just convert the char
                int second_digit = csecond_digit - '0';
                actions.push_back([first_digit, second_digit](int x) {

                    if(x == 0 && first_digit == 0) return second_digit;

                    int result = 0;
                    unsigned int position = 0;
                    unsigned int n = x;

                    // start processing the original digit from left
                    while(n > 0) {
                        int digit = n % 10;
                        if(digit == first_digit) digit = second_digit;

                        result += digit * (std::pow(10,position));
                        position++;
                        n /= 10;
                    }
                    return result;
                });

            }else{
                std::cout << "[A->B] - A and B are expected to be digits" << std::endl;
            }
        }

        // [/A]
        if(button.at(0) == '/') {
            // Expecting exactly 1 digit after the / - anything else is wrong input
            char cdev = button.at(1);
            if(std::isdigit(cdev)) {
                int dev = cdev - '0';
                actions.push_back([dev](int x) {
                    int result = x / dev;
                    return result;
                });
            } else {
                std::cout << "[/A] A is expected to be digit" << std::endl;
            }
        }

        // [*A]
        if(button.at(0) == '*') {
            // Expecting exactly 1 digit after the * - anything else is wrong input
            char cmult = button.at(1);
            if(std::isdigit(cmult)) {
                int mult = cmult - '0';
                actions.push_back([mult](int x) {
                    int result = x * mult;
                    return result;
                });
            } else {
                std::cout << "[*A] A is expected to be digit" << std::endl;
            }
        }

        //[A]
        if(button.size() == 1 && std::isdigit(button.at(0))) {
            int digit = button.at(0) - '0';
            actions.push_back([digit](int x) {
                return (x * 10) + digit;
            });
        }
    }

    return actions;
}

void trim_button(std::string& button) {

    if(button.ends_with(']')) button.pop_back();
    if(button.starts_with('[')) button = button.substr(1);
}

unsigned int sum_uint_set(std::set<unsigned int> input) {
    unsigned int result = 0;
    for(auto member : input) {
        result += member;
    }

    return result;
}

// Part 1 logic
unsigned int part1(std::vector<std::function<int(int)>> actions) {
    std::set<unsigned int> part1_possible_numbers;

    std::set<unsigned int> previous_button_results;
    previous_button_results.insert(0); // Microwave starts with zero

    // Go through button combinations ut pt max button presses
    for (int btp = 0; btp < MAX_NO_OF_BUTTON_PRESSES; btp++) {
        std::set<unsigned int> current_results;
        // Go through numbers fro the last run
        for ( auto bt_result : previous_button_results) {
            // Do not check what was already checked before
            if(part1_possible_numbers.size() > 0 && part1_possible_numbers.contains(bt_result)) continue;

            // Try all operations on the number
            for (auto action : actions) {
                current_results.insert(action(bt_result));
            }
        }

        part1_possible_numbers.merge(previous_button_results);
        previous_button_results = std::move(current_results);
    }

    part1_possible_numbers.merge(previous_button_results);

    return sum_uint_set(part1_possible_numbers);
}

// Part 2 logic
unsigned int part2(std::vector<std::function<int(int)>> actions) {

    std::set<unsigned int> part2_possible_numbers;
    std::set<unsigned int> previous_button_results;
    previous_button_results.insert(0); //Micorvawe starts with 0 on the display

    // While there are still numbers found within 5 digits
    while(previous_button_results.size() > 0) {
        std::set<unsigned int> current_results;

        // Go through numbers form the last results
        for ( auto bt_result : previous_button_results) {
            // Do not check what was already checked before
            if(part2_possible_numbers.size() > 0 && part2_possible_numbers.contains(bt_result))
                continue;

            // Try all operations on the number
            for(auto action : actions) {
                unsigned int action_result = action(bt_result);

                // Skip more than 4 digits
                if(action_result / (int) std::pow(10, DISPLAY_DIGITS_LIMIT) > 0) continue;

                current_results.insert(action_result);
            }

        }

        // Move the sets for the next pass
        part2_possible_numbers.merge(previous_button_results);
        previous_button_results = std::move(current_results);
    }

    return sum_uint_set(part2_possible_numbers);
}

// Helper functions

void print_uint_set(std::set<unsigned int> input) {

    std::cout << "Printing set." << std::endl;
    for(auto member : input) {
        std::cout << member << std::endl;
    }
    std::cout << std::endl;
}
