#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

std::string order{ "roygbv" };


unsigned long computeDistance(char current_pos, char destination){
    unsigned long pos{ order.find(current_pos) };
    unsigned long dest{ order.find(destination) };

    if(dest > pos) return (dest - pos);
    return order.size() - (pos - dest);
}


unsigned long getNextMove(char &current_pos, std::unordered_map<char,unsigned int> &waypoint_count){
    unsigned long pos_inx = order.find(current_pos);
    size_t ord_s{ order.size() };

    for(size_t i{pos_inx}; i<ord_s; --i){
        if(waypoint_count[order[i]]>0){
            waypoint_count[order[i]]--;

            auto prev = current_pos;
            current_pos = order[i];
            return computeDistance(prev, order[i]);
        }
    }

    for(size_t i{order.size()-1}; i>pos_inx; --i){
        if(waypoint_count[order[i]]>0){
            waypoint_count[order[i]]--;

            auto prev = current_pos;
            current_pos = order[i];
            return computeDistance(prev, order[i]);
        }
    }
    return 0;
}


unsigned long getDistFromFile(std::string file_name){
    std::ifstream file;
    std::string line;

    unsigned long distance{};
    unsigned long waypoints{};
    char current_pos{ 'r' };
    std::unordered_map<char,unsigned int> char_count;

    file.open(file_name);
    if(file.is_open()){
        while(getline(file, line)){
            waypoints = line.size();
            for(char c: line){
                char_count[c] += 1;
            }
        }
        file.close();
    }
    else throw std::invalid_argument("Could not read/find the file.");

    for(size_t i{}; i<waypoints; ++i){
        distance += getNextMove(current_pos, char_count);
    }

    return distance;
}


int main(){
    // Get distance from the input file
    unsigned long distance{ getDistFromFile("input") };

    std::cout << "The final distance traveled by the robot is: " << distance << std::endl;
    return 0;
}