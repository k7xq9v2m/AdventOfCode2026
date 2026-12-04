#include <stdio.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <cmath>

void dp(std::vector<bool>& forest, int topLeft, int& result, int forestWidth){
    if(topLeft > forest.size() - forestWidth) return;
    if((topLeft + 1) % forestWidth == 0) return;

    if(forest[topLeft]){
        for(int i = 1; i < forestWidth - (topLeft % forestWidth); i++){
            if(topLeft + i * forestWidth + i > forest.size()) break;
            if(forest[topLeft + i] && forest[topLeft + i * forestWidth] && forest[topLeft + i * forestWidth + i]){
                result++;
                std::cout << "square at :" << topLeft << " , " << topLeft + i << " , " << topLeft + i * forestWidth << " , " << topLeft + i * forestWidth + i 
                << std::endl;
            } 
        }
    }

    if(topLeft < forestWidth - 1) dp(forest, topLeft + 1, result, forestWidth);
    dp(forest, topLeft + forestWidth, result, forestWidth);
}


int main(){
    std::vector<bool> forest;
    std::ifstream input("input.txt");
    char temp;
    int y = 0;
    if(input.is_open()){
        while(input.get(temp)){
            if(temp == '#') forest.push_back(true);
            else if(temp == '.') forest.push_back(false);
            else if(temp == '\n') y++;
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    int width = forest.size() / (y + 1);
    int result = 0;

    dp(forest, 0, result, width);

    std::cout << result << std::endl;
    return 0;
}