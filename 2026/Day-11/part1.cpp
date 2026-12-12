#include <iostream>
#include <fstream>
#include <string>
#include <vector>


void readInstructionsFromFile(const std::string &file_name, std::vector<std::vector<std::string>> &instructions){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            std::vector<std::string> instruction;
            std::string num;
            // acc = acc + X
            if(line[6]=='a'){
                instruction.push_back("+");
                size_t i{12};
                while(i<line.length() && line[i]!=' ' && line[i]!='\n'){
                    num += line[i];
                    ++i;
                }
                instruction.push_back(num);
                if(line.length()>i+1 && line[i+1]=='i'){
                    instruction.push_back(line.substr(i+8,1));
                    std::string new_num;
                    i += 10;
                    while(i<line.length() && line[i]!='\n'){
                        new_num += line[i];
                        ++i;
                    }
                    instruction.push_back(new_num);
                }
            }
            // acc = X - acc
            else{
                instruction.push_back("-");
                size_t i{6};
                while(i<line.length() && line[i]!=' ' && line[i]!='\n'){
                    num += line[i];
                    ++i;
                }
                instruction.push_back(num);
                if(line.length()>i+7 && line[i+7]=='i'){
                    instruction.push_back(line.substr(i+14,1));
                    std::string new_num;
                    i += 16;
                    while(i<line.length() && line[i]!='\n'){
                        new_num += line[i];
                        ++i;
                    }
                    instruction.push_back(new_num);
                }
            }
            instructions.push_back(instruction);
        }
        file.close();
    } else throw std::invalid_argument("Couldn't open the file.");
    return;
}


long executeInstructions(long acc, const std::vector<std::vector<std::string>> &instructions){
    for(const auto &instruction: instructions){
        if(instruction[0]=="+"){
            if(instruction.size()==4){
                if(instruction[2]==">" && acc > std::stol(instruction[3]))
                    acc += std::stol(instruction[1]);
                else if(instruction[2]=="<" && acc < std::stol(instruction[3]))
                    acc += std::stol(instruction[1]);
            }
            else acc += std::stol(instruction[1]);
        }
        else if(instruction[0]=="-"){
            if(instruction.size()==4){
                if(instruction[2]==">" && acc > std::stol(instruction[3]))
                    acc = std::stol(instruction[1]) - acc;
                else if(instruction[2]=="<" && acc < std::stol(instruction[3]))
                    acc = std::stol(instruction[1]) - acc;
            }
            else acc = std::stol(instruction[1]) - acc;
        }
    }
    return acc;
}


int main(){
    std::vector<std::vector<std::string>> instructions;
    readInstructionsFromFile("input", instructions);

    long result{ executeInstructions(2026, instructions) };
    std::cout << "The location for ID 2026 is: " << result << std::endl;
    return 0;
}