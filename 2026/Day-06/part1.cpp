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


int main(){
    std::unordered_map<unsigned int,std::vector<unsigned int>> adjacencies;
    readLightConnectionsFromFile("input", adjacencies);

    unsigned long N{ adjacencies.size() };
    unsigned long L{ u_long(std::sqrt(N)) };
    std::vector<std::vector<unsigned int>> map(L, std::vector<unsigned int>(L, 0));
    reconstructMap(map, adjacencies, L);
    
    std::cout << "This is the ID of the light in the middle: " << map[L/2][L/2];
    return 0;
}
