#include <stdio.h>
#include <vector>
#include <iostream>
using namespace std;

void test(vector<int>& dummy){
    for(auto& i : dummy){
        i++;
    }
}

int main(){
    vector<int> dummy({1,2,3});
    test(dummy);
    for(auto i : dummy){
        cout << i << endl;
    }
    return 1;
}