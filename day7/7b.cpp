#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <sstream>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include "z3++.h"

int main(){
    std::unordered_map<std::string, std::pair<int,int>> at;
    std::multimap<std::string, std::pair<std::string, std::pair<int,int>>> from;
    std::multimap<std::string, std::pair<std::string,std::string>> between;
    std::multimap<std::string, std::pair<std::string,std::string>> inbetween;

    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(getline(input, temp)){
            std::vector<std::string> tokens;
            std::stringstream ss(temp);

            std::string token;
            while(getline(ss, token, ' ')){
                tokens.push_back(token);
            }
           
            if(temp.find("is between") != std::string::npos){
                inbetween.insert({tokens[0],{tokens[3], tokens[5]}}); 
                between.insert({tokens[0],{tokens[3], tokens[5]}}); 
                between.insert({tokens[3],{tokens[0], tokens[5]}}); 
                between.insert({tokens[5],{tokens[3], tokens[0]}}); 
            }
            else if(temp.find("is at") != std::string::npos){
                std::stringstream stream(tokens[3]);
                std::string t;
                getline(stream, t, ',');
                int x = stoi(t);
                getline(stream, t, ',');
                int y = stoi(t);
                at.insert({tokens[0],{x,y}}); 
            }
            else if(temp.find("from") != std::string::npos){
                std::stringstream stream(tokens[2]);
                std::string t;
                getline(stream, t, ',');
                int x = stoi(t);
                getline(stream, t, ',');
                int y = stoi(t);
                from.insert({tokens[0],{tokens[4], {x,y}  }});
                from.insert({tokens[4],{tokens[0], {-x,-y}  }}); 
            }
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    std::vector<std::string> visited;
    std::queue<std::string> path;
    path.push("X");
    visited.push_back("X");

    while(!path.empty()){
        if(at.find(path.front()) != at.end()){
            path.pop();
            continue;
        }
        if(from.find(path.front()) != from.end()){
            auto range = from.equal_range(path.front());
            for(auto it = range.first; it != range.second; it++){
                if(find(visited.begin(), visited.end(), it->second.first) == visited.end()){
                    visited.push_back(it->second.first);
                    path.push(it->second.first);
                }
            }
        }
        if(between.find(path.front()) != between.end()){
            auto range = between.equal_range(path.front());
            for(auto it = range.first; it != range.second; it++){
                if(find(visited.begin(), visited.end(), it->second.first) == visited.end()){
                    visited.push_back(it->second.first);
                    path.push(it->second.first);
                }
                if(find(visited.begin(), visited.end(), it->second.second) == visited.end()){
                    visited.push_back(it->second.second);
                    path.push(it->second.second);
                }
            }
        }
        path.pop();
    }

    z3::context c;
    z3::solver s(c);

    std::unordered_map<std::string, z3::expr> locationX;
    std::unordered_map<std::string, z3::expr> locationY;

    for(auto location : visited){
        std::cout << location << std::endl;
        locationX.try_emplace(location,  c.real_const((location + "_x").c_str()));
        locationY.try_emplace(location,  c.real_const((location + "_y").c_str()));
        if(at.find(location) != at.end()){
            s.add(locationX.at(location) == at[location].first);
            s.add(locationY.at(location) == at[location].second);
        }
        if(from.find(location) != from.end()){
            auto range = from.equal_range(location);
            for(auto it = range.first; it != range.second; it++){
                locationX.try_emplace(it->second.first,  c.real_const((it->second.first + "_x").c_str()));
                locationY.try_emplace(it->second.first,  c.real_const((it->second.first + "_y").c_str()));
                s.add(locationX.at(location) - it->second.second.first == locationX.at(it->second.first));
                s.add(locationY.at(location) - it->second.second.second == locationY.at(it->second.first));                
            }
        }
        if(inbetween.find(location) != inbetween.end()){
            auto range = inbetween.equal_range(location);
            for(auto it = range.first; it != range.second; it++){
                locationX.try_emplace(it->second.first,  c.real_const((it->second.first + "_x").c_str()));
                locationY.try_emplace(it->second.first,  c.real_const((it->second.first + "_y").c_str()));
                locationX.try_emplace(it->second.second,  c.real_const((it->second.second + "_x").c_str()));
                locationY.try_emplace(it->second.second,  c.real_const((it->second.second + "_y").c_str()));
                s.add(2 * locationX.at(location) == locationX.at(it->second.first) + locationX.at(it->second.second));
                s.add(2 * locationY.at(location)  == locationY.at(it->second.first) + locationY.at(it->second.second));                
            }
        }
    } 
    
    z3::check_result result = s.check();
    if(result == z3::sat){
        std::cout << "A solution exists" << std::endl;
    }else{
        std::cout << "No solution exists/ can't be determined" << std::endl;
    }

    if(result == z3::sat){
        z3::model m = s.get_model();
        z3::expr x = m.eval(locationX.at("X"));
        z3::expr y = m.eval(locationY.at("X"));
        std::cout << "X coordinates: "  << x << ", " << y << std::endl;
    }
}