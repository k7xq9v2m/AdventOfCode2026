#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>

int main(){
    std::string code;

    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(input >> temp){
            code += temp;
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    int result = 0;


    std::string longest = {code[0]};
    for(int j = 1; j < code.size(); j++){
        bool works = true;
        int index = 0;
        for(int k = j; k < code.size(); k++){
            if(index >= longest.size()) index = 0;

            if(code[k] == '?'){
                index++;
                continue;
            }
            if(longest[index] == '?' && code[k] != '?'){
                longest[index] = code[k];
            }
            if(longest[index] != code[k]){
                works = false;
                std::string temp(code, 0,longest.size());
                longest = temp;
                break;
            }
            index++;
        }
        if(works){
            result += longest.size();
            break;
        }else if(j == code.size() - 1){
            result += code.size();
        }
        longest.push_back(code[j]);
    }
    

    std::cout << result << std::endl;
}