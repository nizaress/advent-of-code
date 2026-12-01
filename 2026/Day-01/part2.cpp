#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <unordered_set>


std::unordered_set<int> getIDsFromFile(std::string fileName, std::unordered_map<int,unsigned int> &id_count){
    std::ifstream file;
    std::string line;
    std::unordered_set<int> least_three_ids{};
    int biggest_elem{};
    unsigned int biggest_top_three{};

    file.open(fileName);
    if(file.is_open()){
        while(getline(file, line)){
            int num = std::stoi(line);
            id_count[num] += 1;
        }
        file.close();
    }
    else throw std::invalid_argument("Could not read the file.");

    for(auto elem: id_count){
        if(least_three_ids.size() < 3){
            least_three_ids.insert(elem.first);
            if(elem.second > biggest_top_three){
                biggest_top_three = elem.second;
                biggest_elem = elem.first;
            }
            continue;
        }

        if(elem.second < biggest_top_three){
            least_three_ids.erase(biggest_elem);
            least_three_ids.insert(elem.first);

            biggest_top_three = elem.second;
            biggest_elem = elem.first;
            for(int id: least_three_ids){
                if(id_count[id] > biggest_top_three){
                    biggest_top_three = id_count[id];
                    biggest_elem = id;
                }
            }
        }
    }
    
    return least_three_ids;
}


int main(){

    // Get the IDs from the input file
    std::unordered_map<int,unsigned int> id_count{};
    std::unordered_set<int> least_three_ids{ getIDsFromFile("input", id_count) };

    unsigned long solution{1};
    for(auto id: least_three_ids){
        solution *= id;
        //std::cout << id << std::endl;
    }
    std::cout << "The final password is: " << solution << "\n";
    return 0;
}