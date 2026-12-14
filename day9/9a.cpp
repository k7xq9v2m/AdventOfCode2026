#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_map>

std::vector<char> north({'F','|','7' });
std::vector<char> east({'J','-','7' });  
std::vector<char> south({'L','|','J' });
std::vector<char> west({'L','-','F' });

std::vector<char> notnorth({'J','-','L','#'});
std::vector<char> noteast({'L','|','F','#' });  
std::vector<char> notsouth({'F','-','7','#' });
std::vector<char> notwest({'J','|','7','#'});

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
                }
            }
        }
    }

    for(auto i : layout){
        std::cout << i << std::endl;
    }

    std::unordered_map<char,int> baseTime({{'.', 0}, {'#', 0}, {'|', 2}, {'-',3}, {'F',5}, {'7',7}, {'L',11}, {'J',13}});
    long long result = 0;
    for(int y = 0; y < layout.size();y++){
        for(int x = 0; x < layout[0].size(); x++){
            result += baseTime.at(layout[y][x]) * (1 + x * 1000 + y);        
        }
    }
    std::cout << "result is: " << result << std::endl;
}
    
