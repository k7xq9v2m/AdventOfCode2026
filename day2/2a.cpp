#include <fstream>
#include <stdio.h>
#include <iostream>
#include <unordered_map>

int main(){
    std::string program;
    std::ifstream input("input.txt");
    int number;
    if(input.is_open()) {
        getline(input, program);
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    std::unordered_map<char,int> map = {{'r',1}, {'o',2}, {'y',3}, {'g',4}, {'b',5}, {'v',6}};

    int result = 0;
    int current = 1;
    for(auto& i : program){
        result += (current < map[i]) ? map[i] - current : 6 + map[i] - current;
        current = map[i];
    }

    std::cout << result;
    return 0;
}




