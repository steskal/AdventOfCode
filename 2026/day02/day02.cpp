#include <fstream>
#include <iostream>
#include <map>

// Using map just so the program is easier to change if the mapping changes later -
//  will have more or less members. Using switch..case would work too, but changes would
//  be more challenging.
std::map<char, unsigned short> dict = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};

// Prototypes
unsigned int distance_traveled(const unsigned short& from, const unsigned short& to);
int get_idx_for_max_distance(const std::map<unsigned short, int>& distances, const unsigned short& curr);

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

    // Adding for Part 2
    std::map<unsigned short, int> occurrences;
    occurrences.insert({1, 0}); //Jus making sure 1 is used as starting point
    unsigned int part2_distance = 0;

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
        occurrences[iter->second]++;
        prev = curr;
    }

    // Calculate Part 2
    unsigned short curr_idx = 1;
    bool first_pass = true;

    while(occurrences.size() > 1) {
    //for(unsigned short loop = 0; loop < occurrences.size; loop++))

        // lets check if this is first pass only starts on 1 or goes through it multiple times
        auto it = occurrences.begin();
        if(first_pass) {
            part2_distance = distance_traveled(1, it->first);
            first_pass = false;
        }

        // Find the next waypoint that is the furthest away from the current one
        int furthest_away = get_idx_for_max_distance(occurrences, curr_idx);

        if( furthest_away < 0) {
            // This should be a better error message in real life
            std::cerr << "Couldn't find path from " << curr_idx << " to another path point." << std::endl;
            return -3;
        }

        // Add the distance to the next waypoint + occurrences-1 * 6 for this waypoint
        part2_distance += distance_traveled(curr_idx, furthest_away) + (6 * (occurrences.at(curr_idx) - 1));

        // Get rid of the pair for current waypoint in the occurrences and move the further index to
        // current. The function get_idx_for_max_distance() wouldn't work properly without this step.
        it = occurrences.find(curr_idx);
        occurrences.erase(it);
        curr_idx = furthest_away;

    }

    // Should be one element in the
    part2_distance += 6 * (occurrences.at(curr_idx) - 1);


    // Output results
    std::cout << "Part 1: Total distance traveled: " << total_distance << std::endl;
    std::cout << "Part 2: Max distance possible: " << part2_distance << std::endl;
}

unsigned int distance_traveled(const unsigned short& from, const unsigned short& to) {

    const auto waypoint_count = dict.size();
    if(to <= from) {
        return (waypoint_count - from) + to;
    }

    return to - from;
}

// The name of the function is somewhat misleading, as it relies on other code
// before calls to really ge the max distance.
//
// This requires map with at least 2 elements otherwise ir returns -1
// This utilizes the fact that map is ordered (asc) in robot always starts on
// the first element.
// The first pass ( robot in 1) should return the last element as it is the greatest
// distance possible.
// Each following pass the curr is should be pointing to the last instance,
// so the largest possible distance should be to the second to last waypoint.
// This relies on getting rid of the last element before calling this again.
int get_idx_for_max_distance(const std::map<unsigned short, int>& distances,
    const unsigned short& curr) {

        if(distances.size() <2) return -1;

        if (curr == 1) { // You start at the 1, then you point
            auto it = distances.rbegin();
            return it->first;
        }

        auto it = std::next(distances.rbegin());
        return it->first;
}
