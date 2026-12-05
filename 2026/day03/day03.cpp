#include <fstream>
#include <iostream>
#include <string>

void print_vector_strings(const std::vector<std::string>& str_vect);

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

    // Read first line, so I can calculate the required size fo vector
    std::string line;
    if(!std::getline(in, line)) { //if it couldn't read the file, eg is empty
        std::cerr << "Couldnt read a line form the file: " << argv[1] << std::endl;
        return 2;
    }
    if(line.size() <= 0) {
        std::cerr << "First line is empty." << std::endl;
        return 2;
    }

    std::vector<std::string> rows;
    const int width = line.size();
    // rows.size returns bytes, source should be ASCII - 1 byte = 1 char
    // I assume the assignment provides same no of columns as rows -> is square
    rows.reserve(width);
    rows.push_back(line);

    while(std::getline(in, line)) {
        rows.push_back(line);
    }

    unsigned int square_count= 0;
    // Go through the 2 dimensional array
    for(unsigned short row = 0; row < width - 1; row++){ //iterate through rows
        for(unsigned short col = 0; col < width - 1; col++) { //iterate throug each columne

            if(rows[row][col] != '#') continue; // Only if tree is there for possible top left corner

            // Make sure you are not trying square that wont fit rows or columns
            unsigned short int max_sq_size = std::min((width - row), (width - col));

            for(unsigned short sq_size = 1; sq_size < max_sq_size; sq_size++) { // try square sizes

                // If any square corner is not tree, just continue
                if( rows[row][col + sq_size] != '#' ||
                    rows[row + sq_size][col] != '#' ||
                    rows[row + sq_size][col + sq_size] != '#'
                ) continue;
                square_count++;
            }
        }
    }

    std::cout << "Part 1 - Total squares: " << square_count << std::endl;
}

/// Helper function to print vector of strings
void print_vector_strings(const std::vector<std::string>& str_vect) {
    for(std::string str : str_vect) {
        std::cout << str << std::endl;
    }
}
