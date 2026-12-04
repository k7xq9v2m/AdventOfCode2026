#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>

int main(){
    std::vector<std::string> codes;

    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(input >> temp){
            codes.push_back(temp);
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    int result = 0;

    for(int i = 0; i < codes.size(); i++){
        std::string longest = {codes[i][0]};
        for(int j = 1; j < codes[i].size(); j++){
            bool works = true;
            int index = 0;
            for(int k = j; k < codes[i].size(); k++){
                if(index >= longest.size()) index = 0;

                if(codes[i][k] == '?'){
                    index++;
                    continue;
                }
                if(longest[index] == '?' && codes[i][k] != '?'){
                    longest[index] = codes[i][k];
                }
                if(longest[index] != codes[i][k]){
                    works = false;
                    std::string temp(codes[i], 0,longest.size());
                    longest = temp;
                    break;
                }
                index++;
            }
            if(works){
                std::cout << i << ". barcode length:" << longest.size() << std::endl;
                result += longest.size();
                break;
            }else if(j == codes[i].size() - 1){
                result += codes[i].size();
                std::cout << i << ". barcode length:" << codes[i].size() << std::endl;
            }
            longest.push_back(codes[i][j]);
        }
    }

    std::cout << result << std::endl;
}