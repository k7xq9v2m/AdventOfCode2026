#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>

std::vector<char> north({'F','|','7' });
std::vector<char> east({'J','-','7' });  
std::vector<char> south({'L','|','J' });
std::vector<char> west({'L','-','F' });

std::vector<char> notnorth({'J','-','L','#'});
std::vector<char> noteast({'L','|','F','#' });  
std::vector<char> notsouth({'F','-','7','#' });
std::vector<char> notwest({'J','|','7','#'});

std::map<std::pair<char, std::pair<int,int>>, std::pair<int,int>> transition({
    {{'F', { -1, 0}}, {0, 1}}, {{'F', {0, -1}}, {1, 0}}, {{'7', {1, 0}}, {0, 1}}, {{'7', {0, -1}}, {-1, 0}},
    {{'L', {-1, 0}}, {0, -1}}, {{'L', {0, 1}}, {1, 0}}, {{'J', {1, 0}}, {0, -1}}, {{'J', {0, 1}}, {-1, 0}},
    {{'|', {0, -1}}, {0, -1}}, {{'|', {0, 1}}, {0, 1}}, {{'-', {-1, 0}}, {-1, 0}}, {{'-', {1, 0}}, {1, 0}}
});

bool find(std::vector<std::string>& layout, std::vector<char>& direction, int x, int y, int dx, int dy){
    return std::find(direction.begin(), direction.end(), layout[y + dy][x + dx]) != direction.end();
}

bool checkConnections(std::vector<std::string>& layout, int x, int y){
    bool change = false;
    if(y > 0 && x > 0){
        if(find(layout, north, x, y, 0, -1) && find(layout, west, x, y, -1, 0)){
            layout[y][x] = 'J';
            change = true;
        }
    }
    if(y > 0 && x < layout[0].size() - 1){
        if(find(layout, north, x, y, 0, -1) && find(layout, east, x, y, 1, 0)){
            layout[y][x] = 'L';
            change = true;
        }
    }
    if(y < layout.size() - 1 && x > 0){
        if(find(layout, south, x, y, 0, 1) && find(layout, west, x, y, -1, 0)){
            layout[y][x] = '7';
            change = true;
        }
    }
    if(y < layout.size() - 1 && x < layout[0].size() - 1){
        if(find(layout, south, x, y, 0, 1) && find(layout, east, x, y, 1, 0)){
            layout[y][x] = 'F';
            change = true;
        }
    }
    if(y > 0 && y < layout.size() - 1){
        if(find(layout, north, x, y, 0, -1) && find(layout, south, x, y, 0, 1)){
            layout[y][x] = '|';
            change = true;
        }
    }
    if(x > 0 && x < layout[0].size() - 1){
        if(find(layout, west, x, y, -1, 0) && find(layout, east, x, y, 1, 0)){
            layout[y][x] = '-';
            change = true;
        }
    }
    return change;
}

bool checkObstructions(std::vector<std::string>& layout, int x, int y){
    bool change = false;
    if((y == 0 || find(layout, notnorth, x, y, 0, -1)) && (x == 0 || find(layout, notwest, x, y, -1, 0))){
        layout[y][x] = 'F';
        change = true;
    } 
    if((y == 0 || find(layout, notnorth, x, y, 0, -1)) && (x == layout[0].size() - 1 || find(layout, noteast, x, y, 1, 0))){
        layout[y][x] = '7';
        change = true;
    }  
    if((y == layout.size() - 1 || find(layout, notsouth, x, y, 0, 1)) && (x == 0 || find(layout, notwest, x, y, -1, 0))){
        layout[y][x] = 'L';
        change = true;
    }   
    if((y == layout.size() - 1 || find(layout, notsouth, x, y, 0, 1)) && (x == layout[0].size() - 1 || find(layout, noteast, x, y, 1, 0))){
        layout[y][x] = 'J';
        change = true;
    }    
    if((y == 0 || find(layout, notnorth, x, y, 0, -1)) && (y == layout.size() - 1 || find(layout, notsouth, x, y, 0, 1))){
        layout[y][x] = '-';
        change = true;
    }
    if((x == 0 || find(layout, notwest, x, y, -1, 0)) && (x == layout[0].size() - 1 || find(layout, noteast, x, y, 1, 0))){
        layout[y][x] = '|';
        change = true;
    }
    return change;
}

std::pair<int,int> traceLine(std::vector<std::string>& layout, int x, int y, std::pair<int,int> dir){
    std::pair<int,int> coordinates({x,y});
    int length = 1;
    while(layout[coordinates.second][coordinates.first] != '.'){
        dir = transition.at({layout[coordinates.second][coordinates.first], dir});
        coordinates.first += dir.first;
        coordinates.second += dir.second;
        length++;
        if(length == (layout.size() - 1) * (layout[0].size() - 1)) break;
    }
    return coordinates;
}

std::pair<int,int> adjacentTrace(std::vector<std::string>& layout, int x, int y){
    if(y > 0){
        if(find(layout, north, x, y, 0, -1)) return {x,y-1};
    }
    if(y < layout.size() - 1){
        if(find(layout, south, x, y, 0, 1)) return {x,y+1};
    }
    if(x > 0){
        if(find(layout, west, x, y, -1, 0)) return {x-1,y};
    }
    if(x < layout[0].size() - 1){
        if(find(layout, east, x, y, 1, 0)) return {x+1,y};
    }
    return {-1,-1};
}

bool checkNeighbour(int x1, int y1, int x, int y){
    return((x == x1 - 1 || x == x1 + 1) && y == y1) || ((y == y1 - 1 || y == y1 + 1) && x == x1);
}

int main(){
    std::vector<std::string> layout;
    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(input >> temp){
            layout.push_back(temp);
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }
   
    bool change = true;
    while(change){
        change = false;
        for(int y = 0; y < layout.size();y++){
            for(int x = 0; x < layout[0].size(); x++){
                if(layout[y][x] == '.'){
                    if(checkConnections(layout, x, y)) change = true;
                    if(checkObstructions(layout, x , y)) change = true;
                    std::pair<int,int> neighbour = adjacentTrace(layout, x, y);
                    if(neighbour != std::pair<int,int>{-1,-1}){
                        std::pair<int,int> traceEnd = traceLine(layout, neighbour.first, neighbour.second, {neighbour.first - x,  neighbour.second - y});
                        if(checkNeighbour(traceEnd.first, traceEnd.second, x, y)){
                            char t = layout[traceEnd.second][traceEnd.first];
                            layout[traceEnd.second][traceEnd.first] = '#';
                            if(checkObstructions(layout, x , y)) change = true;
                            layout[traceEnd.second][traceEnd.first] = t;
                        }
                    }
                }
            }
        }
    }

    for(auto i : layout){
        std::cout << i << std::endl;
    }

    std::map<char,int> baseTime({{'.', 0}, {'#', 0}, {'|', 2}, {'-',3}, {'F',5}, {'7',7}, {'L',11}, {'J',13}});
    long long result = 0;
    for(int y = 0; y < layout.size();y++){
        for(int x = 0; x < layout[0].size(); x++){
            result += baseTime.at(layout[y][x]) * (1 + x * 1000 + y);        
        }
    }
    std::cout << "result is: " << result << std::endl;
}
    
