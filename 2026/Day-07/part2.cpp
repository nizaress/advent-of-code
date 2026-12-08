#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

struct Equation{ std::unordered_map<std::string,double> terms; double x{}, y{}; };


void readInstructionsFromFile(const std::string &file_name, std::unordered_map<std::string,std::vector<std::string>> &instructions){
    std::ifstream file;
    std::string line;
    file.open(file_name);
    if(file.is_open()){
        while(getline(file,line)){
            size_t curr{}, prev{};
            std::string node;
            while(line[curr]!=' ') ++curr;
            node = line.substr(prev,curr-prev);
            curr += 4;
            prev = curr;

            // is at ...
            if(line[curr]=='a'){
                instructions[node].push_back("at");
                curr += 3;
                prev = curr;
                while(line[curr]!=',') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+1,line.length()-(curr+1)));
            }
            // is between ... and ...
            else if(line[curr]=='b'){
                instructions[node].push_back("between");
                curr += 8;
                prev = curr;
                while(line[curr]!=' ') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+5,line.length()-(curr+5)));
            }
            // is ... from ...
            else{
                instructions[node].push_back("from");
                while(line[curr]!=',') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                prev = curr + 1;
                while(line[curr]!=' ') ++curr;
                instructions[node].push_back(line.substr(prev,curr-prev));
                instructions[node].push_back(line.substr(curr+6,line.length()-(curr+6)));
            }
        }
        file.close();
    } else throw std::invalid_argument("Couldn't find file.");
    return;
}


void subtract(Equation &target, const Equation &source, double factor){
    for(auto &[var,coef]: source.terms){
        target.terms[var] -= factor*coef;
        if(std::abs(target.terms[var])==0.0) target.terms.erase(var);
    }
    target.x -= factor*source.x;
    target.y -= factor*source.y;
}


auto addEquation(Equation &eq, std::unordered_map<std::string,Equation> &solved){
    auto terms = eq.terms;
    for(auto &[var,c] : terms)
        if(solved.count(var)) subtract(eq, solved[var], eq.terms[var]);
    if(eq.terms.empty()) return;

    std::string pivot;
    double best{};
    for(auto &[var,coef] : eq.terms)
        if(std::abs(coef) > std::abs(best)){ pivot = var; best = coef; }
    for(auto &term : eq.terms) term.second /= best;
    eq.x /= best;
    eq.y /= best;

    for(auto &[var,other] : solved)
        if(other.terms.count(pivot)) subtract(other, eq, other.terms[pivot]);
    solved[pivot] = eq;
};


std::pair<long,long> getCoordinates(const std::string &node, const std::unordered_map<std::string,std::vector<std::string>> &instructions){
    std::unordered_map<std::string,Equation> solved;
    for(auto &[name,rule]: instructions){
        for(size_t i{}; i<rule.size();){
            Equation eq;
            eq.terms[name] += 1;
            if(rule[i]=="at"){ // name = (x,y)
                eq.x = std::stod(rule[i+1]);
                eq.y = std::stod(rule[i+2]);
                i += 3;
            }else if(rule[i]=="from"){ // name - a = (dx,dy)
                eq.x = std::stod(rule[i+1]);
                eq.y = std::stod(rule[i+2]);
                eq.terms[rule[i+3]] -= 1;
                i += 4;
            }else if(rule[i]=="between"){ // name - a/2 - b/2 = 0
                eq.terms[rule[i+1]] -= 0.5;
                eq.terms[rule[i+2]] -= 0.5;
                i += 3;
            }
            for(auto it = eq.terms.begin(); it != eq.terms.end();)
                if(it->second == 0) it = eq.terms.erase(it); else ++it;
            addEquation(eq, solved);
        }
    }
    if(!solved.count(node) || solved[node].terms.size()!=1) return {__LONG_MAX__,__LONG_MAX__};
    return {std::lround(solved[node].x), std::lround(solved[node].y)};
}


int main(){
    std::unordered_map<std::string,std::vector<std::string>> instructions;
    readInstructionsFromFile("input", instructions);

    std::pair<long,long> barrel_coords = getCoordinates("X", instructions);
    std::cout << "The coordinates of the barrel of quantum uncertainty are: " << barrel_coords.first << "," << barrel_coords.second;
    return 0;
}
