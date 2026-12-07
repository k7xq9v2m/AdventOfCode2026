#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <set>
#include <sstream>
#include <cmath>
#include <queue>


void realign(std::pair<int,int> id1, std::unordered_map<int,std::pair<int,int>>& map){
    int dx = id1.first - map[1].first;
    int dy = id1.second - map[1].second;
    for(auto& i : map){
        i.second.first += dx;
        i.second.second += dy;
    }
}

void rotate(std::unordered_map<int,std::pair<int,int>>& map){
    for(auto& i : map){
        int temp = i.second.first;
        i.second.first = i.second.second;
        i.second.second = -temp;
    }
}

void mirror(std::unordered_map<int,std::pair<int,int>>& map){
    for(auto& i : map){
        int temp = i.second.first;
        i.second.first = -i.second.second;
        i.second.second = -temp;
    }
}

void mirrorX(std::unordered_map<int,std::pair<int,int>>& map){
    for(auto& i : map){
        i.second.first = -i.second.first;
    }
}
void mirrorY(std::unordered_map<int,std::pair<int,int>>& map){
    for(auto& i : map){
        i.second.second = -i.second.second;
    }
}

void printVertice(std::unordered_map<int,std::pair<int,int>>& map, std::pair<int,int> id, int i){
    int dx = id.first - map[i].first;
    int dy = id.second - map[i].second;

    std::cout << "light number: "<< std::to_string(i) << std::endl;  
    std::cout <<"real  coordinates: "<< id.first << " , " << id.second << std::endl;
    std::cout <<"current coordinates: " <<   map[i].first << " , " << map[i].second << std::endl;
    std::cout << "difference: "<<dx << " , " << dy << std::endl;
    std::cout << "--------------------- " << std::endl;
}
void printImprotantVertices(std::unordered_map<int,std::pair<int,int>>& map, std::string s, std::pair<int,int> id1, std::pair<int,int> id2,
                            std::pair<int,int> id3){
    int dx = id1.first - map[1].first;
    int dy = id1.second - map[1].second;

    std::cout << s << std::endl;
    printVertice(map, id1, 1);
    printVertice(map, id2, 2);
    printVertice(map, id3, 3);
    std::cout << std::endl << std::endl;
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
    std::unordered_map<int,std::pair<int,int>> map;

    int current = 0;
    for(auto i : neighbours){
        if(i.second.size() == 2){
            current = i.first;
            break;
        }
    }

    int length = std::sqrt(neighbours.size());
    std::vector<bool> visited(max + 1, false);
    visited[current] = true;
    
    std::pair<int,int> id1({47,30}), id2({29,59}), id3({56,35}), id2026;
    map.insert({current,{0,0}});
    std::queue<int> now;
    std::queue<int> later;
    later.push(current);
    for(int y = 0; y < length; y++){
        for(int x = 0; x < length; x++){
            if(y == 0){
                if(x == 0) x = 1;
                for(auto j : neighbours[current]){
                    if(!visited[j] && (neighbours[j].size() == 3 || neighbours[j].size() == 2)){
                        map.insert({j,{x,y}});
                        later.push(j);
                        visited[j] = true;
                        current = j;
                        break;
                    }
                }
            }else{
                for(auto j : neighbours[now.front()]){
                    if(!visited[j]){
                        map.insert({j,{x,y}});
                        now.pop();
                        later.push(j);
                        visited[j] = true;
                        break;
                    }
                }
            }   
        }
        now.swap(later);
    }

    realign(id1, map);

    bool found = (map[1] == id1 && map[2] == id2 && map[3] == id3);
    while(!found){
        for(int i = 1; i < 5; i++){
            rotate(map);
            realign(id1,map);
            printImprotantVertices(map, "After rotatation: " + std::to_string(i), id1, id2, id3);
            if(map[1] == id1 && map[2] == id2 && map[3] == id3){
                found = true;
                break; 
            }
        }
        if(found) break;
        mirror(map);
        realign(id1, map);
        std::cout << "mirror or grid -------------------------------------------" << std::endl << std::endl;
        for(int i = 1; i < 5; i++){
            rotate(map);
            realign(id1,map);
            printImprotantVertices(map, "After rotatation: " + std::to_string(i), id1, id2, id3);
            if(map[1] == id1 && map[2] == id2 && map[3] == id3){
                found = true;
                break; 
            }
        }
    }
    std::cout << "Coordinates of 2026 are: "<< map[2026].first<< ", "<< map[2026].second << std::endl;
    //could use vector<int> important {1,2,3,2026}; instead of changing whole map;
}