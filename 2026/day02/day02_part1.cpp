#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <map>

// Using map just so the program is easier to change if the mapping changes later -
//  will have more or less members. Using switch..case would work too, but changes would
//  be more challenging.
std::map<char, unsigned short> dict = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};

// Prototypes
unsigned int distance_traveled(const unsigned short& from, const unsigned short& to);

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << "<input-file>" << std::endl;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "Cannot open " << argv[1] << std::endl;
        return 1;
    }

    unsigned int total_distance = 0;
    unsigned short prev = 1;
    unsigned short curr = 1;
    // Read the file char by char and translate to positions
    char ch;
    while(in.get(ch)) {

        // ignore new lines
        if (ch == '\n' || ch == '\r') continue;

        // convert to pos - 1 - 6 using the map
        std::map<char, unsigned short>::iterator iter = dict.find(ch);

        // if not found, something is wrong
        if(iter == dict.end()) {
            std::cerr << "Character \'" << ch
                << "\' from program was not found in the waypoint list."
                << std::endl;
            return 2;
        }

        curr = iter->second;
        total_distance += distance_traveled(prev, curr);

        prev = curr;
    }

    std::cout << "Total distance traveled: " << total_distance << std::endl;
}

unsigned int distance_traveled(const unsigned short& from, const unsigned short& to) {
    const auto waypoint_count = dict.size();
    if(to <= from) {
        return (waypoint_count - from) + to;
    }

    return to - from;
}
