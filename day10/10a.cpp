#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <set>

void printCurrentQueue(std::queue<std::pair<int,int>>& q){
    std::queue<std::pair<int,int>> copy = q;
    while(!copy.empty()){
        std::cout << "(" << copy.front().first << ", " << copy.front().second << ") ";
        copy.pop();
    }
    std::cout << std::endl;
}

void checkNeighbours(std::vector<std::string>& maze, std::pair<int,int> position, std::queue<std::pair<int,int>>& q, std::set<std::pair<int,int>> visited){
    if(maze[position.second][position.first + 1] != '#' && visited.find({position.first + 1, position.second}) == visited.end()) q.push({position.first + 1, position.second});
    if(maze[position.second][position.first - 1] != '#' && visited.find({position.first - 1, position.second}) == visited.end()) q.push({position.first - 1, position.second});
    if(maze[position.second + 1][position.first] != '#' && visited.find({position.first, position.second + 1}) == visited.end()) q.push({position.first, position.second + 1});
    if(maze[position.second - 1][position.first] != '#' && visited.find({position.first, position.second - 1}) == visited.end()) q.push({position.first, position.second - 1});
}

int bfs(std::vector<std::string>& maze, std::pair<int,int> robot){
    int distance = 0;
    std::queue<std::pair<int,int>> current;
    std::queue<std::pair<int,int>> next;
    std::set<std::pair<int,int>> visited;
    current.push(robot);
    while(1){
        //printCurrentQueue(current);
        while(!current.empty()){
            if(maze[current.front().second][current.front().first] == 'S') return distance;
            visited.insert({current.front().first, current.front().second});
            checkNeighbours(maze, current.front(), next, visited);
            current.pop();
        }
        distance++;
        next.swap(current);  
    }
    return 0;
}

int main(){
    std::vector<std::string> maze;
    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(input >> temp){
            maze.push_back(temp);
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }
    
    std::unordered_map<int, std::vector<std::pair<int,int>>> robots;
    for(int y = 0; y < maze.size(); y++){
        for(int x = 0; x < maze[y].size(); x++){
            if(maze[y][x] == '@') robots[y].push_back({x,y});
        }
    }

    std::vector<int> regions;
    for(auto y = robots.begin(); y != robots.end() ; y++){
        int temp = 0;
        for(auto robot : y->second){
            temp += bfs(maze, robot);
        }
        regions.push_back(temp);
    }

    long long result = 1;
    std::cout << "regions (reverse order): ";
    for(auto i : regions){
        std::cout << i << " ";
        result *= i;
    }
    std::cout << std::endl;
    std::cout << "result: " << result << std::endl;
}