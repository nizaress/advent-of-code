#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>
#include <cmath>


unsigned long display_size{ 4 };
std::unordered_set<unsigned int> explored;


void getButtonsFromFile(std::string file_name, std::vector<std::string> &buttons){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file, line)){
            unsigned int prev{}, curr{};
            for(;curr<line.length();++curr){
                if(line[curr]==' '){
                    buttons.push_back(line.substr(prev+1, curr-prev-2));
                    prev = curr + 1;
                }
            }
            buttons.push_back(line.substr(prev+1, curr-prev-2));
        }
        file.close();
    }
    else throw std::invalid_argument("Couldn't open the give file.");
    return;
}


unsigned long apply_rule(unsigned long current_num, std::string op){
    std::stringstream ss;
    switch(op[0]){
        case '*':
            if(current_num * std::stoul(op.substr(1,op.length()-1)) < std::pow(10,display_size))
                current_num *= std::stoul(op.substr(1,op.length()-1));
            break;
        case '/':
            current_num /= std::stoul(op.substr(1,op.length()-1));
            break;
        case 'o':
            ss << std::oct << current_num;
            if(std::stoul(ss.str()) < std::pow(10,display_size))
                current_num = std::stoul(ss.str());
            break;
        case 'b':
            current_num /= 10;
            break;
        default:
            if(op.size()==1){
                if(current_num*10 + std::stoul(op) < std::pow(10,display_size))
                    current_num = current_num*10 + std::stoul(op);                
            }
            else{
                std::string num{ std::to_string(current_num) };
                for(size_t i{};i<num.length();++i)
                    if(num[i]==op[0]) num[i] = op[3];
                current_num = std::stoul(num);
            }
            break;
    }
    return current_num;
}


void explorePossibleNumbers(const std::vector<std::string> &buttons, unsigned int current_num){
    size_t inst_len{ buttons.size() };
    unsigned int prev_sec{};

    for(unsigned short i{}; i<inst_len; ++i){
        prev_sec = current_num;
        current_num = apply_rule(current_num, buttons[i]);

        // Cut branch
        if(!explored.count(current_num)){
            explored.emplace(current_num);
            //std::cout << current_num << std::endl;
        }
        else{
            current_num = prev_sec;
            continue;
        }

        // Next step
        explorePossibleNumbers(buttons,current_num);
        current_num = prev_sec;
    }
    return;
}


int main(){
    std::vector<std::string> buttons;
    unsigned long solution{};
    getButtonsFromFile("input", buttons);

    explorePossibleNumbers(buttons,0);
    for(const auto p: explored)
        solution += p;

    std::cout << "The total sum of possible numbers is: " << solution << std::endl;
    return 0;
}