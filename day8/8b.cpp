#include <stdio.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <Algorithm>
#include <cmath>

int findN(long long length, int base){
    return -0.5 + sqrt(0.25 + 2 * length - 2 * base);
}

long long findLen(int n, int base){
    return (long long)1.0 * ((long long)n * (n + 1))/ 2 + base;
}

int main(){
    std::ifstream input("input.txt");
    std::string temp;
    std::string base;
    long long start;
    int length;
    if(input.is_open()){
        std::vector<std::string> tokens;
        getline(input, temp);
        std::stringstream ss(temp);
        std::string token;
        while(getline(ss, token, ' ')){
            tokens.push_back(token);
        }
        base = tokens[1];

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
    start--;
    std::cout << base << ", " << start<< ",  " << length << std::endl;
    int seedLen = base.size();
    std::vector<int> save;

    std::vector<long long> lookup;
    long long current = base.size() - 1;
    int maxIterations = findN(start + length, seedLen);
    for(int i = -1; i < maxIterations + 1; i++){
        lookup.push_back(current);
        current += i;
    }

    for(int i = 0; i < length; i++){   
        long long index = start + i;
        std::cout << "start index: " << index <<std::endl;
        while(index > seedLen - 1){
            int N = findN(index, seedLen);
            int diff = index - findLen(N, seedLen);
         
            std:: cout <<  "N: " << findN(index, seedLen) + 1 << ", start at: " << findLen(findN(index, seedLen), seedLen) ;
            std:: cout <<  ", diff: " << diff << ", lookup at n: " << lookup[findN(index, seedLen)] ; 
            index -= lookup[N] + 2 * diff  + 1;
            std::cout << ", new index: " << index <<std::endl;  
        }
        std:: cout <<  "final number/char: " << index << "/" << base[index] <<std::endl;
        std::cout <<"new char ------------------------------------------------"<< std::endl << std::endl;
        save.push_back(index);
    } 
    std::cout << std::endl;
    for(auto i : save){
        std::cout << base[i];
    }
    std::cout << std::endl;
}