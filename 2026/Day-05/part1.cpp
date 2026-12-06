#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>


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
            current_num *= std::stoul(op.substr(1,op.length()-1));
            break;
        case '/':
            current_num /= std::stoul(op.substr(1,op.length()-1));
            break;
        case 'o':
            ss << std::oct << current_num;
            current_num = std::stoul(ss.str());
            break;
        case 'b':
            current_num /= 10;
            break;
        default:
            if(op.size()==1)
                current_num = current_num*10 + std::stoul(op);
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


unsigned long getSumNumbers(const std::vector<std::string> &buttons){
    unsigned long total_sum{}, current_num{};
    size_t inst_len{ buttons.size() };
    std::unordered_map<unsigned long, unsigned short> explored; 

    for(size_t i{}; i<inst_len; ++i){
        current_num = apply_rule(0, buttons[i]);
        // Cut branch
        if(explored[current_num]>1) explored[current_num] = 1;
        else if(explored[current_num]==0){
            explored[current_num] = 1;
            total_sum += current_num;
            //std::cout << current_num << std::endl;
        }
        else if(explored[current_num]==1) continue;

        for(size_t j{}; j<inst_len; ++j){
            unsigned long prev_sec{ current_num };
            current_num = apply_rule(current_num, buttons[j]);
            // Cut branch
            if(explored[current_num]>2) explored[current_num] = 2;
            else if(explored[current_num]==0){
                explored[current_num] = 2;
                total_sum += current_num;
                //std::cout << current_num << std::endl;
            }
            else if(explored[current_num]<=2){
                current_num = prev_sec;
                continue;
            }

            // Leaf
            for(size_t k{}; k<inst_len; ++k){
                unsigned long prev_thrd{ current_num };
                current_num = apply_rule(current_num, buttons[k]);
                if(explored[current_num]==0){
                    explored[current_num] = 3;
                    total_sum += current_num;
                    //std::cout << current_num << std::endl;
                }
                current_num = prev_thrd;
            }
            current_num = prev_sec;
        }
    }

    return total_sum;
}


int main(){
    std::vector<std::string> buttons;
    getButtonsFromFile("input", buttons);

    std::cout << "The total sum of possible numbers is: " << getSumNumbers(buttons) << std::endl;
    return 0;
}