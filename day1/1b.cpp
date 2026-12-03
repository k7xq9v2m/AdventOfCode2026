#include <unordered_map>
#include <stdio.h>
#include <iostream>
#include <fstream>

void swap(std::pair<int,int>& a, std::pair<int,int>& b){
    std::pair<int,int> temp = a;
    a = b;
    b = temp;
}

void sort(std::pair<int,int>& first, std::pair<int,int>& second, std::pair<int,int>& third){
    if(third.second < second.second) swap(third, second);
    else return;
    if(second.second < first.second) swap(second, first);
    return;
}

int main(){
    std::unordered_map<int,int> hashmap;
    
    std::ifstream input("input.txt");
    int number;
    if(input.is_open()) {
        while(input >> number){
            hashmap[number]++;
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    std::pair<int,int> first(0,INT_MAX), second(0,INT_MAX), third(0,INT_MAX);

    for(auto& i : hashmap){
        if(i.second < third.second){
            third.first = i.first;
            third.second = i.second;
            sort(first, second, third);
        }
    }

    std::cout << first.first * second.first * third.first << std::endl;

    return 0;
}