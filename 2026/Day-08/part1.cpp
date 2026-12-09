#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>


void readParametersFromFile(const std::string &file_name, std::string &seed, unsigned long &start, unsigned long &length){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        getline(file,line);
        seed = line.substr(6,line.length()-6);
        getline(file,line);
        start = std::stoul(line.substr(16,line.length()-16));
        getline(file,line);
        length = std::stoul(line.substr(17,line.length()-17));
        file.close();
    } else throw std::invalid_argument("Couldn't open the file.");
    return;
}


std::string anticryptographic_algorithm(std::string &seed, unsigned long start, unsigned long length){
    unsigned long expected_len{ start + length };
    std::string suffix;
    for(size_t step{1}; step<expected_len; ++step){
        suffix = seed.substr(step-1,step);
        std::reverse(suffix.begin(), suffix.end());
        seed += suffix;
        //std::cout << "Step: " << step << " " << seed << std::endl;

        if(seed.length()>=expected_len)
            return seed.substr(start-1, length);
    }
    return suffix;
}


int main(){
    std::string password;
    unsigned long start{}, length{};
    readParametersFromFile("input", password, start, length);

    password = anticryptographic_algorithm(password,start,length);
    std::cout << "The password is: " << password << std::endl;
    return 0;
}