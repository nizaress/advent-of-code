#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>


void readLightConnectionsFromFile(const std::string file_name, std::unordered_map<unsigned int,std::vector<unsigned int>> &adjacencies){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            unsigned int id1{}, id2{};
            size_t prev{}, curr{};

            for(;curr<line.length();++curr){
                if(line[curr]=='-'){
                    id1 = std::stoi(line.substr(prev,curr-prev));
                    prev = curr + 1;
                }
                if(line[curr]==','){
                    id2 = std::stoi(line.substr(prev,curr-prev));
                    adjacencies[id1].push_back(id2);
                    adjacencies[id2].push_back(id1);
                    prev = curr + 1;
                }
            }
            id2 = std::stoi(line.substr(prev,curr-prev));
            adjacencies[id1].push_back(id2);
            adjacencies[id2].push_back(id1);
        }
        file.close();
    }
    else throw std::invalid_argument("Couldn't open the file.");
}


void reconstructMap(std::vector<std::vector<unsigned int>> &map, const std::unordered_map<unsigned int,std::vector<unsigned int>> &adjacencies, unsigned long L){
    std::unordered_set<unsigned int> explored;

    // Search a corner
    unsigned int corner_id{};
    for(auto p: adjacencies)
        if(p.second.size()==2){ corner_id = p.first; break; }
    map[0][0] = corner_id;
    explored.emplace(corner_id);
    
    // Start (quasi)full reconstruction
    for(size_t i{}; i<L-1; ++i){
        for(size_t j{}; j<L; ++j){
            if(map[i][j]==0){ std::cout << "ERROR!\n"; return; }
            for(auto id: adjacencies.at(map[i][j])){
                if(explored.count(id)) continue;
                explored.emplace(id);
                //Corner
                if(i==0 && j==0 && map[0][1]==0) map[0][1] = id;
                else if(i==0 && j==0) map[1][0] = id;
                //Row
                else{
                    const auto& neighbors = adjacencies.at(id);
                    //Middle
                    if(j>0){
                        if(std::find(neighbors.begin(), neighbors.end(), map[i+1][j-1])!=neighbors.end())
                            map[i+1][j] = id;
                        else map[i][j+1] = id;
                    }
                    //Leftmost
                    else if(j==0){
                        map[i+1][j] = id;
                    }
                }
            }
        }
    }
    return;
}


std::pair<int,int> applyTransform(int rot, int x, int y){
    switch(rot){
        case 0: return {x,y}; //0°
        case 1: return {-y,x}; //90°
        case 2: return {-x,-y}; //180°
        case 3: return {y,-x}; //270°
        case 4: return {-x,y}; //Reflection X
        case 5: return {x,-y}; //Reflection Y
        case 6: return {-y,-x}; //Reflection + 90°
        case 7: return {y,x}; //Reflection + 270°
        default: return {x,y};
    }
}


int main(){
    std::unordered_map<unsigned int,std::vector<unsigned int>> adjacencies;
    readLightConnectionsFromFile("input", adjacencies);

    unsigned long N{ adjacencies.size() };
    unsigned long L{ u_long(std::sqrt(N)) };
    std::vector<std::vector<unsigned int>> map(L, std::vector<unsigned int>(L, 0));
    reconstructMap(map, adjacencies, L);
    
    std::pair<size_t,size_t> coord1, coord2, coord3, coord2026;
    for(size_t i{}; i<map.size(); ++i){
        for(size_t j{}; j<map.size(); ++j){
            if(map[i][j]==1) coord1 = {i,j};
            if(map[i][j]==2) coord2 = {i,j};
            if(map[i][j]==3) coord3 = {i,j};
            if(map[i][j]==2026) coord2026 = {i,j};
        }
    }

    int dx_old = int(coord2.second)-int(coord1.second), dy_old = int(coord2.first)-int(coord1.first),
        dx_new { 29 - 47 },                             dy_new { 59 - 30 };
    std::pair<size_t,size_t> solution;

    for(short i{}; i<8; ++i){
        auto transformed = applyTransform(i, dx_old, dy_old);
        if(transformed.first==dx_new && transformed.second==dy_new){
            solution = applyTransform(i, int(coord2026.second)-int(coord1.second),int(coord2026.first)-int(coord1.first));
            solution.first += 47;
            solution.second += 30;
            break;
        }
    }
    
    std::cout << "These are the coordinates for the light with ID 2026: " << solution.first << "," << solution.second;
    return 0;
}
