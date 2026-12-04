#include <stdio.h>
#include <fstream>
#include <iostream>
#include <vector>

void dp(std::vector<std::pair<int,int>> trees, std::vector<bool>& forest, int current, int& result, int forestWidth){

}

int main(){

    std::vector<std::pair<int,int>> trees;
    std::vector<bool> forest;
    std::ifstream input("input.txt");
    char temp;
    int x(0), y(0);
    if(input.is_open()){
        while(input.get(temp)){
            if(temp == '#'){
                trees.push_back({x,y});
                forest.push_back(true);
            } 
            else if(temp == '.'){
                forest.push_back(false);
            } 
            else if(temp == '\n'){
                y++;
                x = 0;
                continue;
            }
            x++;
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    int width = forest.size() / (y + 1);;
    int result = 0;


    std::vector<bool> marked(trees.size(), false);
    for(int i = 0; i < trees.size(); i++){
        for(int j = i + 1; j < trees.size(); j++){
            int dx = trees[j].first - trees[i].first; 
            int dy = trees[j].second - trees[i].second; 
            if((trees[i].second + dy + dx) * width + trees[i].first + dx - dy >= forest.size() ||
               (trees[i].second + dx) * width + trees[i].first - dy >= forest.size()) continue;

            if(trees[i].second + dy + dx > width || trees[i].second + dx > width || trees[i].first + dx - dy < 0 || trees[i].first - dy < 0 ) continue;

            if(forest[(trees[i].second + dy + dx) * width + trees[i].first + dx - dy] &&
               forest[(trees[i].second + dx) * width + trees[i].first - dy]){
                result++;

                std::cout << "square found at : " << trees[i].first << "," << trees[i].second << " ; " << trees[j].first << "," << trees[j].second  <<
                " ; "<< trees[i].first + dx - dy << "," << trees[i].second + dy + dx << " ; " << trees[i].first - dy << "," << trees[i].second + dx << std::endl;
            }
        }
    }



    std::cout << result / 2 << std::endl;
    return 0;
}