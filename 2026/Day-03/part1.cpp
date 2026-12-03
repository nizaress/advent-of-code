#include <iostream>
#include <fstream>
#include <string>
#include <vector>


void getMapFromInput(std::string input_file, std::vector<std::vector<char>> &map){
    std::ifstream file;
    std::string line;

    file.open(input_file);
    while(getline(file, line)){
        std::vector<char> grid_line;
        for(char c: line) grid_line.push_back(c);
        map.push_back(grid_line);
    }

    file.close();
    return;
}


unsigned long countSquares(std::vector<std::vector<char>> &map, unsigned long M, unsigned long N){
    unsigned long square_count{};
    
    for(size_t i{}; i<M; ++i){
        for(size_t j{}; j<N; ++j){
            if(map[i][j] == '#'){

                size_t k{i}, l{j+1};
                while(l<N){
                    if(map[k][l] == '#'){
                        k += (l-j);
                        if(k<M && map[k][l] == '#' && map[k][j] == '#'){
                            ++square_count;
                        }
                    }
                    k = i;
                    ++l;
                }
            }
        }
    }
    return square_count;
}


int main(){
    // Get the grid map from input file
    std::vector<std::vector<char>> map;
    getMapFromInput("input", map);

    // Grid dimensions
    unsigned long M { map.size() };
    unsigned long N { map[0].size() };

    // Solution
    unsigned long squares { countSquares(map,M,N) };
    std::cout << "The number of squares in the map is: " << squares << std::endl;
    return 0;
}