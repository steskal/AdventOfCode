/// Advent of Code 2026
/// Day 01 - Part 1

#include<fstream>
#include<iostream>
#include<map>
#include <utility>
#include<algorithm>

int mult_chart(std::vector<std::pair<int, int>>& input);

int main(int argc, char* argv[]) {

    // Expect exactly one parameter
    if(argc < 2) {
        std::cerr << "usage:" << argv[0] <<" <input file>" << std::endl;
    }

    // Verify you can read the file
    std::ifstream in(argv[1]);
        if (!in) {
            std::cerr << "cannot open " << argv[1] << '\n';
            return 1;
    }

    // Read the file to map
    std::map<int, int> id_counts;
    int id;
    while(in >> id) {
        ++id_counts[id];
    }

    // Get 3 highest and lowest counts in the map
    std::vector<std::pair<int, int>> top_chart;
    std::vector<std::pair<int, int>> losers;
    for(std::pair<int, int> id_count : id_counts) {
        top_chart.push_back(id_count);
        losers.push_back(id_count);

        // Part 1 - highest
        if(top_chart.size() > 3) {
            // [] indicates lambda function - auto can deduce the data type from the provided elements for comparison
            std::sort(top_chart.begin(), top_chart.end(),
                [] (const auto& a, const auto& b){
                    return a.second > b.second;
                } );
            top_chart.pop_back();
        }

        // Part 2 - lowest
        if(losers.size() > 3) {
            std::sort(losers.begin(), losers.end(),
                [] (const auto& a, const auto& b) {
                    return a.second < b.second;
                } );
            losers.pop_back();
        }
    }

    // Verify both vectors - top_char and losers - have exactly 3 members
    if(top_chart.size() != 3) {
        std::cerr<<"Err: Top chart is: "<< top_chart.size()<<std::endl;
        return 1;
    }

    if(losers.size() != 3) {
        std::cerr << "Err: Losers chart is: " << losers.size() << std::endl;
    }

    // calculate the multiplication - Part 1
    int mult = mult_chart(top_chart);
    // Calculate multiplication - Part 2
    int mult_los = mult_chart(losers);

    std::cout << "Part 1: Product of top 3 is: " << mult << std::endl;
    std::cout << "Part 2: Product of bottom 3 is: " << mult_los << std::endl;
}

int mult_chart(std::vector<std::pair<int, int>>& input) {
    int result = 1;
    for(std::pair<int, int> score : input) {
        result *= score.first;
    }
    return result;
}
