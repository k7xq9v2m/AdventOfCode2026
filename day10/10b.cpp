#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <set>

void printCurrentQueue(std::queue<std::vector<std::pair<int,int>>>& q){
    std::queue<std::vector<std::pair<int,int>>> copy = q;
    while(!copy.empty()){
        
        for(auto& i : copy.front()){
           std::cout << "(" << i.first << ", " << i.second << ") ,"; 
        }
        std::cout  << std::endl;
        copy.pop();
    }
    std::cout << std::endl;
}

std::vector<std::pair<int,int>> moveRobots(std::vector<std::string>& maze, std::vector<std::pair<int,int>> robots, int dx, int dy){
    for(auto& robot: robots){
        if(maze[robot.second + dy][robot.first + dx] != '#'){
            robot.first += dx;
            robot.second += dy;
        }
    }
    return robots;
}

void moveInAllDirections(std::vector<std::string>& maze, std::vector<std::pair<int,int>>& robots, std::queue<std::vector<std::pair<int,int>>>& q, std::set<std::vector<std::pair<int,int>>>& visited){
    std::vector<std::pair<int,int>> right = moveRobots(maze, robots, 1, 0);
    std::vector<std::pair<int,int>> left  = moveRobots(maze, robots, -1, 0);
    std::vector<std::pair<int,int>> down    = moveRobots(maze, robots, 0, 1);
    std::vector<std::pair<int,int>> up  = moveRobots(maze, robots, 0, -1);
    
    if(visited.find(right) == visited.end()){
        q.push(right);
        visited.insert(right);
    }
    if(visited.find(left) == visited.end()){
        q.push(left);
        visited.insert(left);
    }
    if(visited.find(down) == visited.end()){
        q.push(down);
        visited.insert(down);
    }
    if(visited.find(up) == visited.end()){
        q.push(up);
        visited.insert(up);
    }
}


bool AllReachedShelter(std::vector<std::string>& maze, std::vector<std::pair<int,int>>& robots){
    for(auto& robot: robots){
        if(maze[robot.second][robot.first] != 'S') return false;
    }
    return true;
}

int bfs(std::vector<std::string>& maze, std::vector<std::pair<int,int>> robots){
    int distance = 0;
    std::queue<std::vector<std::pair<int,int>>> current;
    std::queue<std::vector<std::pair<int,int>>> next;
    std::set<std::vector<std::pair<int,int>>> visited;
    current.push(robots);
    visited.insert(robots);
    while(1){
        if(current.empty()){
            std::cout <<"stuck";
            exit(0);
        }
        //printCurrentQueue(current);
        while(!current.empty()){
            if(AllReachedShelter(maze, current.front())) return distance;
            moveInAllDirections(maze, current.front(), next, visited);
            current.pop();
        }
        distance++;
        next.swap(current);  
    }
    return 0;
}

int main(){
    std::vector<std::string> maze;
    std::ifstream input("test.txt");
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
        regions.push_back(bfs(maze, y->second));
    }

    long long result = 1;
    std::cout << "regions (reverse order): ";
    for(auto& i : regions){
        std::cout << i << " ";
        result *= i;
    }

    // chagnge to A* algorithm
    // -> heuristic BFS
    // find pos of start und S 
    std::cout << std::endl << "result: " << result << std::endl;
}