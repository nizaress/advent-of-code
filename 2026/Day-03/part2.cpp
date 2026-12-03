#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <utility>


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


unsigned long countSquares(std::vector<std::vector<char>> &map, long M, long N){
    unsigned long square_count{};
    
    for(long i{}; i<M; ++i){
        for(long j{}; j<N; ++j){
            if(map[i][j] == '#'){
                long k{i}, l{j+1};
                std::set<std::pair<long,long>> blocked_points;

                while(k<M){
                    while(l<N){
                        if(map[k][l] == '#'){
                            long vert_disp = k-i, horiz_disp = l-j;

                            // Up left corner
                            if(horiz_disp<0 && (j+vert_disp)<N && (k-horiz_disp)<M && blocked_points.find({k, l})==blocked_points.end()){
                                if(map[i-horiz_disp][j+vert_disp]=='#' && map[k-horiz_disp][l+vert_disp]=='#'){
                                    blocked_points.insert({i-horiz_disp, j+vert_disp});
                                    blocked_points.insert({k, l});
                                    ++square_count;
                                    //std::cout << "Square: " << i << "," << j << " " << k << "," << l << " " << i-horiz_disp << "," << j+vert_disp << " " << k-horiz_disp << "," << l+vert_disp << " " << std::endl;
                                    ++l;
                                    continue;
                                }
                            }

                            // Up right corner
                            else if(horiz_disp>0 && (j-vert_disp)>=0 && (k+horiz_disp)<M && blocked_points.find({k, l})==blocked_points.end()){
                                if(map[i+horiz_disp][j-vert_disp]=='#' && map[k+horiz_disp][l-vert_disp]=='#'){
                                    blocked_points.insert({i+horiz_disp, j-vert_disp});
                                    blocked_points.insert({k, l});
                                    ++square_count;
                                    //std::cout << "Square: " << i << "," << j << " " << k << "," << l << " " << i+horiz_disp << "," << j-vert_disp << " " << k+horiz_disp << "," << l-vert_disp << " " << std::endl;
                                    ++l;
                                    continue;
                                }
                            }
                        }
                        ++l;
                    }
                    ++k;
                    l = 0;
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
    long M { long(map.size()) };
    long N { long(map[0].size()) };

    // Solution
    unsigned long squares { countSquares(map,M,N) };
    std::cout << "The number of squares in the map is: " << squares << std::endl;
    return 0;
}