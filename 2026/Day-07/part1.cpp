#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>


void readInstructionsFromFile(const std::string &file_name, std::unordered_map<std::string,std::vector<std::string>> &instructions){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            size_t curr{}, prev{};
            std::string node;
            while(line[curr]!=' ') ++curr;
            node = line.substr(prev,curr-prev);
            curr += 4;
            prev = curr;

            // is at ...
            if(line[curr]=='a'){
                instructions[node].push_back("at");
                curr += 3;
                prev = curr;
                while(line[curr]!=',') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+1,line.length()-(curr+1)));
            }
            // is between ... and ...
            else if(line[curr]=='b'){
                instructions[node].push_back("between");
                curr += 8;
                prev = curr;
                while(line[curr]!=' ') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+5,line.length()-(curr+5)));
            }
            // is ... from ...
            else{
                instructions[node].push_back("from");
                while(line[curr]!=',') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                prev = curr + 1;
                while(line[curr]!=' ') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+6,line.length()-(curr+6)));
            }
        }
        file.close();
    } else throw std::invalid_argument("Couldn't find file.");
    return;
}


std::pair<long,long> getCoordinates(const std::string &node, const std::unordered_map<std::string,std::vector<std::string>> &instructions){
    std::pair<long,long> coords;
    // is at ...
    if(instructions.at(node)[0]=="at"){
        coords.first = std::stol(instructions.at(node)[1]);
        coords.second = std::stol(instructions.at(node)[2]);
    }
    // is between ... and ...
    else if(instructions.at(node)[0]=="between"){
        coords = getCoordinates(instructions.at(node)[1], instructions);
        std::pair<long,long> second_coords{ getCoordinates(instructions.at(node)[2], instructions) };
        coords.first = (coords.first + second_coords.first) / 2;
        coords.second = (coords.second + second_coords.second) / 2;
    }
    // is ... from ...
    else if(instructions.at(node)[0]=="from"){
        coords = getCoordinates(instructions.at(node)[3], instructions);
        coords.first += std::stol(instructions.at(node)[1]);
        coords.second += std::stol(instructions.at(node)[2]);
    }
    return coords;
}


int main(){
    std::unordered_map<std::string,std::vector<std::string>> instructions;
    readInstructionsFromFile("input", instructions);

    std::pair<long,long> shovel_coords = getCoordinates("SHOVEL", instructions);
    std::cout << "The coordinates of the SHOVEL are: " << shovel_coords.first << "," << shovel_coords.second;
    return 0;
}