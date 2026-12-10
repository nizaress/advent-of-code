#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>

constexpr int delta_i[4] = {-1, 1, 0, 0};
constexpr int delta_j[4] = {0, 0, -1, 1};
constexpr unsigned long long infinity = 1ULL << 60;


void readMapFromFile(const std::string &file_name, std::vector<std::vector<std::vector<char>>> &map_regions){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        std::vector<std::vector<char>> map;
        while(getline(file,line)){
            if(!line.empty() && line.back()=='\r') line.pop_back();
            if(line.length()==0 || line[0]=='\n'){
                if(!map.empty()) map_regions.push_back(map);
                map.clear();
                continue;
            }
            std::vector<char> row;
            for(const char c: line) row.push_back(c);
            map.push_back(row);
        }
        if(!map.empty()) map_regions.push_back(map);
        file.close();
    }else throw std::invalid_argument("Couldn't find the file.");
    return;
}


std::vector<std::vector<int>> computeDistances(const std::vector<std::vector<char>> &region, size_t start_i, size_t start_j){
    int N{ static_cast<int>(region.size()) }, M{ static_cast<int>(region[0].size()) };
    std::vector<std::vector<int>> distances(N, std::vector<int>(M, -1));
    std::queue<std::pair<int, int>> pending;
    distances[start_i][start_j] = 0;
    pending.push({static_cast<int>(start_i), static_cast<int>(start_j)});
    while(!pending.empty()){
        auto [i, j] = pending.front();
        pending.pop();
        for(size_t d{}; d<4; ++d){
            int ni{ i+delta_i[d] }, nj{ j+delta_j[d] };
            if(ni<0 || ni>=N || nj<0 || nj>=M) continue;
            if(region[ni][nj]=='#' || distances[ni][nj]!=-1) continue;
            distances[ni][nj] = distances[i][j]+1;
            pending.push({ni, nj});
        }
    }
    return distances;
}


unsigned long long computeMinInstructions(const std::vector<std::vector<char>> &region){
    std::vector<std::pair<size_t, size_t>> robots, shelters;
    for(size_t i{}; i<region.size(); ++i){
        for(size_t j{}; j<region[i].size(); ++j){
            if(region[i][j]=='@') robots.push_back({i, j});
            else if(region[i][j]=='S') shelters.push_back({i, j});
        }
    }
    size_t R{ robots.size() }, S{ shelters.size() };
    if(R>S) throw std::runtime_error("There are more robots than shelters.");

    std::vector<std::vector<int>> cost(R, std::vector<int>(S, -1));
    for(size_t r{}; r<R; ++r){
        std::vector<std::vector<int>> distances{ computeDistances(region, robots[r].first, robots[r].second) };
        for(size_t s{}; s<S; ++s) cost[r][s] = distances[shelters[s].first][shelters[s].second];
    }

    size_t full{ (1ULL << R)-1 };
    std::vector<unsigned long long> best(full+1, infinity);
    best[0] = 0;
    for(size_t s{}; s<S; ++s){
        for(size_t mask{full+1}; mask-->0;){
            if(best[mask]==infinity) continue;
            for(size_t r{}; r<R; ++r){
                if((mask >> r) & 1 || cost[r][s]<0) continue;
                size_t next{ mask | (1ULL << r) };
                best[next] = std::min(best[next], best[mask]+cost[r][s]);
            }
        }
    }
    if(best[full]==infinity) throw std::runtime_error("A region has no valid solution.");
    return best[full];
}


int main(){
    std::vector<std::vector<std::vector<char>>> map_regions;
    readMapFromFile("input", map_regions);

    unsigned long long result{1};
    for(const std::vector<std::vector<char>> &region: map_regions)
        result *= computeMinInstructions(region);
    std::cout << "The result is: " << result << std::endl;
    return 0;
}