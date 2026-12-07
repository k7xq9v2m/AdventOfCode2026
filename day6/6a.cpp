#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <set>
#include <sstream>
#include <cmath>
void move(int& current, int newNode, std::vector<bool>& visited){
    visited[newNode] = true;
    current = newNode;
}
void move(int& current, int newNode, std::vector<bool>& visited){
    visited[newNode] = true;
    current = newNode;
}

int main(){
    std::unordered_map<int, std::set<int>> neighbours;

     int max = 0;
    std::ifstream input("input.txt");
    std::string temp;
    const char* delimiter = ",";
    if(input.is_open()){
        while(input >> temp){
            int first = stoi(temp);
            std::stringstream ss(temp.substr(std::to_string(first).size() + 1));

            max = std::max(max, first);
            for(int i; ss >> i;){
                neighbours[first].insert(i);
                neighbours[i].insert(first);
                if(ss.peek() == ',')
                    ss.ignore();
            }
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    int current = 0;
    for(auto i : neighbours){
        if(i.second.size() == 2){
            current = i.first;
            break;
        }
    }

    int length = std::sqrt(neighbours.size()) / 2;
    std::vector<bool> visited(max + 1, false);
    visited[current] = true;
    int sideA(0), sideB(0);

    for(int i = 0; i < length;  i++){
        if(i == length - 1){
            sideA = current;
        }
        for(auto j : neighbours[current]){
            if(!visited[j] && neighbours[j].size() == 3){
                move(current,j,visited);
                break;
            }
        }
    }

    for(auto i : neighbours[current]){
        if(!visited[i] && (neighbours[i].size() == 3 || neighbours[i].size() == 2)){
            move(sideB,i,visited);
            break;
        }
    }
    std::cout << "first line : " << sideA << ", " << current << ", "  << sideB << std::endl;
    for(int i = 0; i < length; i++){
        for(auto j : neighbours[current]){
            if(!visited[j]){
                move(current,j,visited);
                break;
            }
        }
        for(auto j : neighbours[sideA]){
            if(!visited[j] && neighbours[j].find(current) != neighbours[j].end()){
                move(sideA,j,visited);
                break;
            }
        }
        for(auto j : neighbours[sideB]){
            if(!visited[j] && neighbours[j].find(current) != neighbours[j].end()){
                move(sideB,j,visited);
                break;
            }
        }
        std::cout << i + 1 << ". iteration : " << sideA << ", " << current << ", " << sideB << std::endl;
    }
    std::cout << "length : " << length << ", nodes size: " << neighbours.size() << std::endl;
    std::cout << current << std::endl;

    return 0;
}