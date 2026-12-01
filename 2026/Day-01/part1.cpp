#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <unordered_set>


std::unordered_set<int> getIDsFromFile(std::string fileName, std::unordered_map<int,unsigned int> &id_count){
    std::ifstream file;
    std::string line;
    std::unordered_set<int> top_three_ids{};
    unsigned int smallest_top_three{100};

    file.open(fileName);
    if(file.is_open()){
        while(getline(file, line)){
            int num = std::stoi(line);
            id_count[num] += 1;

            if(top_three_ids.count(num)){
                smallest_top_three++;
                for(auto id: top_three_ids)
                    if(id_count[id]<smallest_top_three) smallest_top_three = id_count[id];
            }

            if(top_three_ids.size() < 3 && !top_three_ids.count(num)){
                top_three_ids.insert(num);
                if(id_count[num] < smallest_top_three) smallest_top_three = id_count[num];
            }

            if(id_count[num] > smallest_top_three && !top_three_ids.count(num)){
                int delet_num{};
                for(auto id: top_three_ids)
                    if(id_count[id]==smallest_top_three) delet_num = id;
                
                top_three_ids.erase(delet_num);
                top_three_ids.insert(num);
                smallest_top_three = id_count[num];

                for(auto id: top_three_ids)
                    if(id_count[id]<smallest_top_three) smallest_top_three = id_count[id];
            }
        }
        file.close();
    }
    else throw std::invalid_argument("Could not read the file.");
    
    return top_three_ids;
}


int main(){

    // Get the IDs from the input file
    std::unordered_map<int,unsigned int> id_count{};
    std::unordered_set<int> top_three_ids{ getIDsFromFile("input", id_count) };

    unsigned long solution{1};
    for(auto id: top_three_ids)
        solution *= id;
    
    std::cout << "The final password is: " << solution << "\n";
    return 0;
}