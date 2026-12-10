#include <iostream>
#include <fstream>
#include <string>
#include <string_view>
#include <stdexcept>
#include <vector>
#include <unordered_map>

constexpr std::string_view blocks_right = "#|FL";
constexpr std::string_view blocks_left = "#|7J";
constexpr std::string_view blocks_up = "#-LJ";
constexpr std::string_view blocks_down = "#-F7";

constexpr std::string_view connects_right = "-FL";
constexpr std::string_view connects_left = "-7J";
constexpr std::string_view connects_up = "|LJ";
constexpr std::string_view connects_down = "|F7";

constexpr std::string_view shapes = "|-F7LJ";

const std::unordered_map<char, size_t> trace_miliseconds = {
    {'#', 0},
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}
};


void readCircuitFromFile(const std::string &file_name, std::vector<std::vector<char>> &grid){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            std::vector<char> row;
            for(const char c: line) row.push_back(c);
            grid.push_back(row);
        }
        file.close();
    }else throw std::invalid_argument("Couldn't find the file.");
    return;
}


char deduceTrace(const std::vector<std::vector<char>> &grid, size_t i, size_t j){
    size_t N{ grid.size() }, M{ grid[0].size() };
    bool can_up{ i>0 }, can_down{ i+1<N }, can_left{ j>0 }, can_right{ j+1<M };
    bool must_up{}, must_down{}, must_left{}, must_right{};

    if(can_up){
        char neighbor = grid[i-1][j];
        can_up = blocks_up.find(neighbor)==std::string_view::npos;
        must_up = connects_down.find(neighbor)!=std::string_view::npos;
    }
    if(can_down){
        char neighbor = grid[i+1][j];
        can_down = blocks_down.find(neighbor)==std::string_view::npos;
        must_down = connects_up.find(neighbor)!=std::string_view::npos;
    }
    if(can_left){
        char neighbor = grid[i][j-1];
        can_left = blocks_left.find(neighbor)==std::string_view::npos;
        must_left = connects_right.find(neighbor)!=std::string_view::npos;
    }
    if(can_right){
        char neighbor = grid[i][j+1];
        can_right = blocks_right.find(neighbor)==std::string_view::npos;
        must_right = connects_left.find(neighbor)!=std::string_view::npos;
    }
    size_t candidates{};
    char deduced{'.'};

    for(const char shape: shapes){
        bool up{ connects_up.find(shape)!=std::string_view::npos };
        bool down{ connects_down.find(shape)!=std::string_view::npos };
        bool left{ connects_left.find(shape)!=std::string_view::npos };
        bool right{ connects_right.find(shape)!=std::string_view::npos };
        if(up && !can_up) continue;
        if(down && !can_down) continue;
        if(left && !can_left) continue;
        if(right && !can_right) continue;
        if(must_up && !up) continue;
        if(must_down && !down) continue;
        if(must_left && !left) continue;
        if(must_right && !right) continue;
        ++candidates;
        deduced = shape;
    }
    return candidates==1 ? deduced: '.';
}


void repairCircuit(std::vector<std::vector<char>> &grid){
    size_t N{ grid.size() }, M{ grid[0].size() };
    bool changed{ true };
    while(changed){
        changed = false;
        for(size_t i{}; i<N; ++i){
            for(size_t j{}; j<M; ++j){
                if(grid[i][j]!='.') continue;
                char deduced{ deduceTrace(grid, i, j) };
                if(deduced=='.') continue;
                grid[i][j] = deduced;
                changed = true;
            }
        }
    }
    return;
}


size_t computePrintingTime(std::vector<std::vector<char>> &grid){
    size_t time{}, N{ grid.size() }, M{ grid[0].size() };
    repairCircuit(grid);
    for(size_t i{}; i<N; ++i){
        for(size_t j{}; j<M; ++j){
            char &elem = grid[i][j];
            if(elem=='.') continue;
            time += trace_miliseconds.at(elem) * (i+1+1000*j);
        }
    }
    return time;
}


int main(){
    std::vector<std::vector<char>> grid;
    readCircuitFromFile("input", grid);

    size_t time{ computePrintingTime(grid) };
    std::cout << "The printing time of the repaired board is: " << time << " microseconds\n";
    return 0;
}