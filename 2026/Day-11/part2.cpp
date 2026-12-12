#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <utility>
#include <algorithm>

constexpr long infinity = 1L << 60;


void readInstructionsFromFile(const std::string &file_name, std::vector<std::vector<std::string>> &instructions){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            std::vector<std::string> instruction;
            std::string num;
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


std::vector<std::pair<long, long>> restrictIntervals(const std::vector<std::pair<long, long>> &intervals, long low, long high){
    std::vector<std::pair<long, long>> restricted;
    for(const auto &[start, end]: intervals){
        long new_start{ std::max(start, low) }, new_end{ std::min(end, high) };
        if(new_start<=new_end) restricted.push_back({new_start, new_end});
    }
    return restricted;
}


std::vector<std::pair<long, long>> mergeIntervals(std::vector<std::pair<long, long>> intervals){
    std::sort(intervals.begin(), intervals.end());
    std::vector<std::pair<long, long>> merged;
    for(const auto &[start, end]: intervals){
        if(!merged.empty() && start<=merged.back().second+1) merged.back().second = std::max(merged.back().second, end);
        else merged.push_back({start, end});
    }
    return merged;
}


unsigned long long countLocations(long item, const std::vector<std::vector<std::string>> &instructions){
    std::vector<std::pair<long, long>> intervals{ {item, item} };
    for(size_t k{instructions.size()}; k-->0;){
        const auto &instruction = instructions[k];
        long value{ std::stol(instruction[1]) };
        long run_low{ -infinity }, run_high{ infinity }, skip_low{ 1 }, skip_high{ 0 };
        if(instruction.size()==4){
            long limit{ std::stol(instruction[3]) };
            if(instruction[2]==">"){
                run_low = limit+1;
                skip_low = -infinity;
                skip_high = limit;
            }
            else{
                run_high = limit-1;
                skip_low = limit;
                skip_high = infinity;
            }
        }

        std::vector<std::pair<long, long>> before_run;
        for(const auto &[start, end]: intervals){
            if(instruction[0]=="+") before_run.push_back({start-value, end-value});
            else before_run.push_back({value-end, value-start});
        }
        before_run = restrictIntervals(before_run, run_low, run_high);
        std::vector<std::pair<long, long>> before_skip{ restrictIntervals(intervals, skip_low, skip_high) };

        intervals = before_run;
        intervals.insert(intervals.end(), before_skip.begin(), before_skip.end());
        intervals = mergeIntervals(intervals);
    }

    unsigned long long total{};
    for(const auto &[start, end]: intervals) total += end-start+1;
    return total;
}


int main(){
    std::vector<std::vector<std::string>> instructions;
    readInstructionsFromFile("input", instructions);

    unsigned long long result{ countLocations(2026, instructions) };
    std::cout << "The number of location IDs for item 2026 is: " << result << std::endl;
    return 0;
}