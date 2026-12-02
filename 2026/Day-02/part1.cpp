#include <iostream>
#include <fstream>
#include <string>

std::string order{ "roygbv" };


unsigned long computeDistance(char current_pos, char destination){
    unsigned long pos{ order.find(current_pos) };
    unsigned long dest{ order.find(destination) };

    if(dest > pos) return (dest - pos);
    return order.size() - (pos - dest);
}


unsigned long getDistFromFile(std::string file_name){
    std::ifstream file;
    std::string line;
    unsigned long distance{};
    char current_pos{ 'r' };

    file.open(file_name);
    if(file.is_open()){
        while(getline(file, line)){

            for(char c: line){
                distance += computeDistance(current_pos, c);
                current_pos = c;
            }
        }
        file.close();
    }
    else throw std::invalid_argument("Could not read/find the file.");

    return distance;
}


int main(){
    // Get distance from the input file
    unsigned long distance{ getDistFromFile("input") };

    std::cout << "The final distance traveled by the robot is: " << distance << std::endl;
    return 0;
}