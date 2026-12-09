#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cmath>


void readParametersFromFile(const std::string &file_name, std::string &seed, unsigned long long &start, unsigned long long &length){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        getline(file,line);
        seed = line.substr(6,line.length()-6);
        getline(file,line);
        start = std::stoull(line.substr(16,line.length()-16));
        getline(file,line);
        length = std::stoull(line.substr(17,line.length()-17));
        file.close();
    } else throw std::invalid_argument("Couldn't open the file.");
    return;
}


char letterAt(const std::string &seed, unsigned long long pos){
    unsigned long long size = seed.size();
    while(pos>size){
        unsigned long long offset{ pos-size };
        unsigned long long step{ static_cast<unsigned long long>(std::sqrt(offset)) };

        // Search step (source for these formulas: Google Search AI, they work tho)
        while(step*(step+1)/2 < offset) ++step;
        while(step>1 && (step-1)*step/2 >= offset) --step;

        unsigned long long disp = offset - (step-1)*step/2;
        pos = 2*step - disp;
    }
    return seed[pos - 1];
}


int main(){
    std::string seed;
    unsigned long long start{}, length{};
    readParametersFromFile("input", seed, start, length);

    start += 100000000000000;
    std::string password;
    for(unsigned long long i{0}; i < length; ++i)
        password += letterAt(seed, start+i);
    std::cout << "The password is: " << password << std::endl;
    return 0;
}