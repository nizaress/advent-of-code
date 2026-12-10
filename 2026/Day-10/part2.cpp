#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <queue>
#include <unordered_map>
#include <tuple>
#include <algorithm>

constexpr int delta_i[4] = {-1, 1, 0, 0};
constexpr int delta_j[4] = {0, 0, -1, 1};
constexpr int unreachable = 100000000;


struct VectorHash{
    size_t operator()(const std::vector<int> &v) const{
        size_t hash{};
        for(const int x: v) hash = hash*1000003 + x;
        return hash;
    }
};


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


std::vector<int> moveRobots(const std::vector<std::vector<char>> &region, const std::vector<int> &robots, size_t direction){
    int N{ static_cast<int>(region.size()) }, M{ static_cast<int>(region[0].size()) };
    std::vector<int> moved{ robots };
    std::vector<bool> stuck(robots.size(), false);
    for(size_t r{}; r<robots.size(); ++r){
        int i{ robots[r]/M+delta_i[direction] }, j{ robots[r]%M+delta_j[direction] };
        if(i<0 || i>=N || j<0 || j>=M || region[i][j]=='#') stuck[r] = true;
        else moved[r] = i*M+j;
    }
    bool changed{ true };
    while(changed){
        changed = false;
        for(size_t r{}; r<robots.size(); ++r){
            if(stuck[r]) continue;
            for(size_t other{}; other<robots.size(); ++other){
                if(!stuck[other] || robots[other]!=moved[r]) continue;
                stuck[r] = true;
                moved[r] = robots[r];
                changed = true;
                break;
            }
        }
    }
    std::sort(moved.begin(), moved.end());
    return moved;
}


std::vector<int> computeDistances(const std::vector<std::vector<char>> &region, int start){
    int N{ static_cast<int>(region.size()) }, M{ static_cast<int>(region[0].size()) };
    std::vector<int> distances(N*M, unreachable);
    std::queue<int> pending;
    distances[start] = 0;
    pending.push(start);
    while(!pending.empty()){
        int i{ pending.front()/M }, j{ pending.front()%M };
        int current{ pending.front() };
        pending.pop();
        for(size_t d{}; d<4; ++d){
            int ni{ i+delta_i[d] }, nj{ j+delta_j[d] };
            if(ni<0 || ni>=N || nj<0 || nj>=M || region[ni][nj]=='#') continue;
            if(distances[ni*M+nj]!=unreachable) continue;
            distances[ni*M+nj] = distances[current]+1;
            pending.push(ni*M+nj);
        }
    }
    return distances;
}


int estimateRemaining(const std::vector<std::vector<int>> &shelter_distances, const std::vector<int> &robots){
    size_t R{ robots.size() };
    std::vector<int> estimate(1 << R, unreachable);
    estimate[0] = 0;
    for(const std::vector<int> &distances: shelter_distances){
        for(size_t used{ estimate.size() }; used-->0;){
            for(size_t r{}; r<R; ++r){
                if((used >> r) & 1) continue;
                int worst{ std::max(estimate[used], distances[robots[r]]) };
                estimate[used | (1 << r)] = std::min(estimate[used | (1 << r)], worst);
            }
        }
    }
    return estimate.back();
}


unsigned long long computeMinInstructions(const std::vector<std::vector<char>> &region){
    int M{ static_cast<int>(region[0].size()) };
    std::vector<int> start;
    std::vector<std::vector<int>> shelter_distances;
    for(size_t i{}; i<region.size(); ++i){
        for(size_t j{}; j<region[i].size(); ++j){
            if(region[i][j]=='@') start.push_back(i*M+j);
            else if(region[i][j]=='S') shelter_distances.push_back(computeDistances(region, i*M+j));
        }
    }
    if(start.size()>shelter_distances.size()) throw std::runtime_error("There are more robots than shelters.");
    std::sort(start.begin(), start.end());

    using State = std::tuple<int, int, std::vector<int>>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pending;
    std::unordered_map<std::vector<int>, int, VectorHash> fewest_instructions;
    fewest_instructions[start] = 0;
    pending.push({estimateRemaining(shelter_distances, start), 0, start});
    while(!pending.empty()){
        auto [total_estimate, instructions, robots] = pending.top();
        pending.pop();
        if(fewest_instructions[robots]<instructions) continue;
        if(total_estimate==instructions) return instructions;
        for(size_t d{}; d<4; ++d){
            std::vector<int> moved{ moveRobots(region, robots, d) };
            auto found = fewest_instructions.find(moved);
            if(found!=fewest_instructions.end() && found->second<=instructions+1) continue;
            fewest_instructions[moved] = instructions+1;
            pending.push({instructions+1+estimateRemaining(shelter_distances, moved), instructions+1, moved});
        }
    }
    throw std::runtime_error("A region has no valid solution.");
}


int main(){
    std::vector<std::vector<std::vector<char>>> map_regions;
    readMapFromFile("test", map_regions);

    unsigned long long result{1};
    for(const std::vector<std::vector<char>> &region: map_regions)
        result *= computeMinInstructions(region);
    std::cout << "The result is: " << result << std::endl;
    return 0;
}