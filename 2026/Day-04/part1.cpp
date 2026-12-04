#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>


void getBarcodesFromFile(std::string file_name, std::vector<std::string> &barcodes){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file, line))
            barcodes.push_back(line);
        file.close();
    }
    else throw std::invalid_argument("Couldn't open the give file.");
    return;
}


unsigned long getNumInstructions(const std::string& code) {
    const unsigned long code_len{ code.length() };
    std::unordered_set<char> chars;
    std::vector<size_t> known_positions;

    for(size_t i{}; i<code_len; ++i){
        if(code[i]!='?'){
            chars.insert(code[i]);
            known_positions.push_back(i);
        }
    }
    unsigned long curr_size{ chars.size() };
    if(curr_size==0) return 1;
    
    while(curr_size<code_len){
        std::vector<char> instructions(curr_size, '?');
        bool valid{ true };

        for(size_t position: known_positions){
            if(instructions[position%curr_size]=='?')
                instructions[position%curr_size] = code[position];
            else if(instructions[position%curr_size]!=code[position]){
                valid = false;
                break;
            }
        }
        if(valid) return curr_size;
        ++curr_size;
    }
    return code_len;
}


int main(){
    std::vector<std::string> barcodes;
    getBarcodesFromFile("input", barcodes);
    unsigned long total_instructions{};

    for(std::string code: barcodes)
        total_instructions += getNumInstructions(code);

    std::cout << "The total number of required instructions is: " << total_instructions << std::endl;
}