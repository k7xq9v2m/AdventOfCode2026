#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <set>
#include <sstream>
#include <stack>


int main(){
    std::unordered_map<std::string, std::pair<int,int>> at;
    std::unordered_map<std::string, std::pair<std::string, std::pair<int,int>>> from;
    std::unordered_map<std::string, std::pair<std::string,std::string>> between;


    int max = 0;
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
                between.insert({tokens[0],{tokens[3], tokens[5]}}); 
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
            }
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    std::stack<std::string> path;
    path.push("SHOVEL");

    while(!path.empty()){
        if(at.find(path.top()) != at.end()){
            path.pop();
            continue;
        }
        if(from.find(path.top()) != from.end()){
            if(at.find(from[path.top()].first) != at.end()){
                int x = at[from[path.top()].first].first;
                int y = at[from[path.top()].first].second;
                int dx = from[path.top()].second.first;
                int dy = from[path.top()].second.second;
                at.insert({path.top(), {x + dx, y + dy}});
                path.pop();
                continue;
            }else{
                path.push(from[path.top()].first);
                continue;
            }
        }
        if(between.find(path.top()) != between.end()){
            if(at.find(between[path.top()].first) == at.end()){
                path.push(between[path.top()].first);
                continue;
            }
            else if(at.find(between[path.top()].second) == at.end()){
                path.push(between[path.top()].second);
                continue;
            }
            else{
                int x = (at[between[path.top()].first].first + at[between[path.top()].second].first) / 2;
                int y = (at[between[path.top()].first].second + at[between[path.top()].second].second) / 2;
                at.insert({path.top(), {x,y}});
                path.pop();
            }
        }
    }
    std::cout << "Shovel coordinates: " << at["SHOVEL"].first<< ", " << at["SHOVEL"].second <<std::endl;
}