#include <stdio.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <Algorithm>

int main(){
    std::ifstream input("input.txt");
    std::string temp;
    std::string result;
    int start;
    int length;
    if(input.is_open()){
        std::vector<std::string> tokens;
        getline(input, temp);
        std::stringstream ss(temp);
        std::string token;
        while(getline(ss, token, ' ')){
            tokens.push_back(token);
        }
        result = tokens[1];

        getline(input, temp);    
        ss.clear();
        ss << temp;
        ss >>  temp >>start;
   
        getline(input, temp);
        ss.clear();
        ss << temp;
        ss >> temp >> temp >>length;

        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }
    std::cout << result << ", " << start<< ",  " << length << std::endl;

    int iteration = 1;
    while(result.size() - 1 < start + length){
        std::string toAdd = result.substr(iteration - 1, iteration);
        std::reverse(toAdd.begin(), toAdd.end());
        result += toAdd;
        iteration++;
    }
    std::cout << "password: " << result.substr(start-1, length);
}