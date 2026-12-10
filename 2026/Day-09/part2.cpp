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

constexpr std::string_view blocks[4] = {blocks_up, blocks_down, blocks_left, blocks_right};
constexpr std::string_view connects[4] = {connects_up, connects_down, connects_left, connects_right};
constexpr long delta_i[4] = {-1, 1, 0, 0};
constexpr long delta_j[4] = {0, 0, -1, 1};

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
    } else throw std::invalid_argument("Couldn't find the file.");
    return;
}


std::string possibleTraces(const std::vector<std::vector<char>> &grid, size_t i, size_t j){
    long N{ static_cast<long>(grid.size()) }, M{ static_cast<long>(grid[0].size()) };
    std::string possible;
    for(const char shape: shapes){
        bool valid{ true };
        for(size_t d{}; d<4 && valid; ++d){
            long ni{ static_cast<long>(i)+delta_i[d] }, nj{ static_cast<long>(j)+delta_j[d] };
            bool inside{ ni>=0 && ni<N && nj>=0 && nj<M };
            bool connected{ connects[d].find(shape)!=std::string_view::npos };
            if(!inside){
                if(connected) valid = false;
                continue;
            }
            char neighbor = grid[ni][nj];
            if(connected && blocks[d].find(neighbor)!=std::string_view::npos) valid = false;
            if(!connected && connects[d^1].find(neighbor)!=std::string_view::npos) valid = false;
        }
        if(valid) possible.push_back(shape);
    }
    return possible;
}


bool repairCircuit(std::vector<std::vector<char>> &grid){
    size_t N{ grid.size() }, M{ grid[0].size() };
    bool changed{ true };
    while(changed){
        changed = false;
        for(size_t i{}; i<N; ++i){
            for(size_t j{}; j<M; ++j){
                if(grid[i][j]!='.') continue;
                std::string possible{ possibleTraces(grid, i, j) };
                if(possible.empty()) return false;
                if(possible.size()>1) continue;
                grid[i][j] = possible[0];
                changed = true;
            }
        }
    }
    return true;
}


bool hasBrokenLoop(const std::vector<std::vector<char>> &grid){
    long N{ static_cast<long>(grid.size()) }, M{ static_cast<long>(grid[0].size()) };
    size_t total{};
    for(const auto &row: grid) for(const char c: row) if(c!='#') ++total;
    std::vector<std::vector<bool>> visited(N, std::vector<bool>(M, false));
    for(long i{}; i<N; ++i){
        for(long j{}; j<M; ++j){
            char start = grid[i][j];
            if(start=='#' || start=='.' || visited[i][j]) continue;
            long ci{ i }, cj{ j };
            size_t length{}, from{ 4 };
            bool closed{ false };
            while(true){
                char current = grid[ci][cj];
                visited[ci][cj] = true;
                ++length;
                size_t out{ 4 };
                for(size_t d{}; d<4; ++d){
                    if(d==from || connects[d].find(current)==std::string_view::npos) continue;
                    out = d;
                    break;
                }
                long ni{ ci+delta_i[out] }, nj{ cj+delta_j[out] };
                if(ni==i && nj==j){
                    closed = true;
                    break;
                }
                char next = grid[ni][nj];
                if(next=='.' || next=='#') break;
                ci = ni;
                cj = nj;
                from = out^1;
            }
            if(closed && length!=total) return true;
        }
    }
    return false;
}


bool solveCircuit(std::vector<std::vector<char>> &grid){
    if(!repairCircuit(grid) || hasBrokenLoop(grid)) return false;
    size_t N{ grid.size() }, M{ grid[0].size() };
    size_t best_i{}, best_j{};
    std::string best;
    for(size_t i{}; i<N; ++i){
        for(size_t j{}; j<M; ++j){
            if(grid[i][j]!='.') continue;
            std::string possible{ possibleTraces(grid, i, j) };
            if(best.empty() || possible.size()<best.size()){
                best = possible;
                best_i = i;
                best_j = j;
            }
        }
    }
    if(best.empty()) return true;
    for(const char shape: best){
        std::vector<std::vector<char>> attempt{ grid };
        attempt[best_i][best_j] = shape;
        if(solveCircuit(attempt)){
            grid = attempt;
            return true;
        }
    }
    return false;
}


size_t computePrintingTime(std::vector<std::vector<char>> &grid){
    size_t time{}, N{ grid.size() }, M{ grid[0].size() };
    if(!solveCircuit(grid)) throw std::runtime_error("The circuit can't be completed.");
    for(size_t i{}; i<N; ++i){
        for(size_t j{}; j<M; ++j){
            char &elem = grid[i][j];
            time += trace_miliseconds.at(elem) * (i+1+1000*j);
        }
    }
    return time;
}


int main(){
    std::vector<std::vector<char>> grid;
    readCircuitFromFile("input", grid);

    size_t time{ computePrintingTime(grid) };
    std::cout << "The printing time of the completed board is: " << time << " microseconds\n";
    return 0;
}