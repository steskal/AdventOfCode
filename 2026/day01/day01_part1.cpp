/// Advent of Code 2026
/// Day 01 - Part 1

#include<fstream>
#include<iostream>
#include<map>
#include <utility>
#include<algorithm>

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

    // Get 3 highest counts in the map
    std::vector<std::pair<int,int>> top_chart;
    for(std::pair<int, int> id_count : id_counts) {
        top_chart.push_back(id_count);
        if(top_chart.size() > 3) {
            // [] indicates lambda function - auto can deduce the data type from the provided elements for comparison
            std::sort(top_chart.begin(), top_chart.end(),
                [] (const auto& a, const auto& b){
                    return a.second > b.second;
                } );
            top_chart.pop_back();
        }
    }

    if(top_chart.size() != 3) {
        std::cerr<<"Err: Top chart is: "<< top_chart.size()<<std::endl;
        return 1;
    }

    // calculate the multiplication
    int mult = 1;

    for(std::pair<int, int> score : top_chart) {
        mult *= score.first;
    }

    std::cout << "Mult is: " << mult << std::endl;
}
