#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <set>

void A(int& number, int a){
    number *= 10;
    number += a;
}
void starA(int& number, int a){
    number *= a;
}
void slashA(int& number, int a){
    number /= a;
}
void AtoB(int& number, int a, int b){
    std::string temp = std::to_string(number);
    char A = a + '0';
    char B = b + '0';
    for(auto& i : temp){
        if(i == A) i = B;
    } // A->B only works if both are single digits
    number = stoi(temp);
}
void oct(int& number){
    if(number == 0) return;
    int octal = 0;
    int octal_multiplier = 1;
    while(number != 0){
        int remainder = number % 8;
        number /= 8;
        octal += remainder * octal_multiplier;
        octal_multiplier *= 10;
    }
    number = octal;
}

void bksp(int& number){
    number /= 10;
}

void dfs(std::vector<std::pair<int,std::vector<int>>>& instructionSet, std::set<int>& values, std::vector<bool>& visited, int currentValue, int currentIteration){
    int instructionsSize = instructionSet.size();

    for(int i = 0; i < instructionsSize; i++){
        int newValue = currentValue;
        switch(instructionSet[i].first){
            case 0:
                A(newValue, instructionSet[i].second[0]);
                break;
            case 1:
                starA(newValue, instructionSet[i].second[0]);
                break;
            case 2:
                slashA(newValue, instructionSet[i].second[0]);
                break;
            case 3:
                AtoB(newValue, instructionSet[i].second[0], instructionSet[i].second[1]);
                break;
            case 4:
                oct(newValue);
                break;
            case 5:
                bksp(newValue);     
                break;
            default:
                std::cout << "error: wrong instructionscode" << std::endl;
        }
        if(newValue > 9999) continue;
        if(visited[newValue]) continue;
        visited[newValue] = true;
        values.insert(newValue);

        for(int j = 0; j < instructionsSize; j++){
            dfs(instructionSet, values, visited, newValue, currentIteration + 1);
        } 
    }
}


int main(){
    std::vector<std::string> instructions;

    std::ifstream input("input.txt");
    std::string temp;
    if(input.is_open()){
        while(input >> temp){
            instructions.push_back(temp.substr(1, temp.size() - 2));
        }
        input.close();
    }else{
        std::cerr << "couldn't read file";
        return 1;
    }

    std::vector<std::pair<int,std::vector<int>>> instructionSet;
    for(auto i : instructions){
        if(i == "bksp"){
            instructionSet.push_back({5,{0}});
        }
        else if(i == "oct"){
            instructionSet.push_back({4,{0}});
        }
        else if(i[0] == '*'){
            instructionSet.push_back({1,{std::stoi(i.substr(i.size() - 1))}});
        }
        else if(i[0] == '/'){
            instructionSet.push_back({2,{std::stoi(i.substr(i.size() - 1))}});
        }
        else if(i[1] == '-'){
            instructionSet.push_back({3,{std::stoi(i.substr(0,1)), std::stoi(i.substr(i.size() - 1))}});   
        }else{
            instructionSet.push_back({0,{std::stoi(i)}});
        }
    }
        //for identifying instruction types in general, regular expressions would have been useful, but in this case over the top for only -> case
        //assuming that we only use single digit numbers!

    std::vector<bool> visited(10000,false);
    std::set<int> values;
    dfs(instructionSet, values, visited, 0, 0);

    int result = 0;

    for(auto i : values){
        result += i;
    }
    std::cout << result << std::endl;

    return 0;
}