#include <fstream>
#include <iostream>
#include <string>

using point = std::pair<unsigned short, unsigned short> ;

void print_vector_strings(const std::vector<std::string>& str_vect);
unsigned int part1_find_squares(const std::vector<std::string>& rows, const unsigned short& width,
    unsigned short tl_row, unsigned short tl_col);
unsigned int count_squares_from_tl_corner(const std::vector<std::string>& rows,
    const unsigned short& width, unsigned short tl_row, unsigned short tl_col);
bool is_square(const std::vector<std::string>& rows, point corner_a, point corner_b);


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
    const unsigned short width = line.size();
    // rows.size returns bytes, source should be ASCII - 1 byte = 1 char
    // I assume the assignment provides same no of columns as rows -> is square
    rows.reserve(width);
    rows.push_back(line);

    while(std::getline(in, line)) {
        rows.push_back(line);
    }

    unsigned int part1_square_count = 0;
    unsigned int part2_square_count = 0;
    // Go through the 2 dimensional array
    for(unsigned short row = 0; row < width - 1; row++){ //iterate through rows
        for(unsigned short col = 0; col < width - 1; col++) { //iterate throug each columne

            if(rows[row][col] != '#') continue; // Only if tree is there for possible top left corner

            part1_square_count += part1_find_squares(rows, width, row, col);
            part2_square_count += count_squares_from_tl_corner(rows, width, row, col);
        }
    }

    std::cout << "Part 1 - Total squares: " << part1_square_count << std::endl;
    std::cout << "Part 2 - Total non-aligned squares: " << part2_square_count << std::endl;
}

unsigned int part1_find_squares(const std::vector<std::string>& rows, const unsigned short& width, unsigned short
    tl_row, unsigned short tl_col) {

        unsigned int square_count = 0;
        // Make sure you are not trying square that wont fit rows or columns
        unsigned short int max_sq_size = std::min((width - tl_row), (width - tl_col));

        for(unsigned short sq_size = 1; sq_size < max_sq_size; sq_size++) { // try square sizes

            // If any square corner is not tree, just continue
            if( rows[tl_row][tl_col + sq_size] != '#' ||
                rows[tl_row + sq_size][tl_col] != '#' ||
                rows[tl_row + sq_size][tl_col + sq_size] != '#'
            ) continue;
            square_count++;
        }

        return square_count;
}


unsigned int count_squares_from_tl_corner(const std::vector<std::string>& rows,
    const unsigned short& width, unsigned short tl_row, unsigned short tl_col) {

        unsigned int square_count = 0;
        // Make sure you are not trying square that wont fit rows or columns
        unsigned short max_col_off = width - tl_col;
        unsigned short max_row_off = width - tl_row;

        // find second nodes
        for(unsigned short col_step = 0; col_step < max_col_off; col_step++) {
            for(unsigned short row_step = 0; row_step < max_row_off; row_step++) {

                if(col_step == 0 && row_step == 0) continue; // still the top left corner

                unsigned short curr_row = tl_row + row_step;
                unsigned short curr_col = tl_col + col_step;

                if(rows[curr_row][curr_col] == '#') {
                    if (is_square(rows, point{tl_row, tl_col}, point{curr_row, curr_col})) {
                        square_count++;
                    }
                }
            }
        }

        return square_count;
}

bool is_square(const std::vector<std::string>& rows, point corner_a, point corner_b) {
        // Calculate the vector assuming the points are tl and tr corners.
        point delta = {corner_b.first - corner_a.first, corner_b.second - corner_a.second};

        // double check you are not goint to get out of bounds
        int size = rows.size();
        int check_bl_r = corner_a.first + delta.second;
        int check_bl_c = corner_a.second - delta.first;
        int check_br_r = corner_b.first + delta.second;
        int check_br_c = corner_b.second - delta.first;


        if(check_bl_r > size - 1 || check_bl_c < 0 || check_br_r > size - 1 || check_br_c <0
            || check_br_c > size - 1)
            return false; // Square would be out of bounds
        if(check_bl_r < corner_a.first ||
            (check_bl_r == corner_a.first && check_bl_c < corner_a.second))
            return false; // we should have already found this one as the squre is rotated more
                          // than 90º clockwise - meaning the calculated bottom left corner
                          // has alredy been a top left corner for previous square
        if(rows[check_bl_r][check_bl_c] != '#' || rows[check_br_r][check_br_c] != '#')
            return false; // No three in bl corner

        return true;
}

/// Helper function to print vector of strings
void print_vector_strings(const std::vector<std::string>& str_vect) {
    for(std::string str : str_vect) {
        std::cout << str << std::endl;
    }
}
