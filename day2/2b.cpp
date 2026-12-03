#include <fstream>
#include <stdio.h>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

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

    std::unordered_map<char,bool> map = {{'r',false}, {'o',false}, {'y',false}, {'g',false}, {'b',false}, {'v',false}};
    std::unordered_map<char,int> lex = {{'r',1}, {'o',2}, {'y',3}, {'g',4}, {'b',5}, {'v',6}};

    for(auto& i : program){
        map[i] = true;
    }

    std::vector<int> pivotPoints;
    int diversityCount = 0;
    for(auto& i : map){
        if(i.second){
            diversityCount++;
            pivotPoints.push_back(lex[i.first]);
        }
    }

    int pivot = 0;
    std::sort(pivotPoints.begin(), pivotPoints.end());
    int pivotCount = pivotPoints.size();
    int current = pivotPoints[pivotCount - 1]; 
    for(int i = pivotCount - 1; i >= 0; i--){
        if(i == 0 && pivotPoints[0] == 1){
            pivot--;
            break;
        }
        pivot += 6 - current + pivotPoints[i];
        current = pivotPoints[i];
        std::cout << current;
    }

    int repeating = (program.length() + 1 - diversityCount) * 6;
    

    std::cout << "reapeating : " << repeating << std::endl;
    std::cout << "pivot : " << pivot << std::endl;
    std::cout << repeating + pivot;
    return 0;
}