#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>
int search_vector(std::string s, const std::vector<std::string>& vin){
    for(int i = 0; i < vin.size(); i++){
        if(vin[i] == s){
            return i;
        }
    }
    return -1;
}
void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    std::vector<std::string> bigger;
    std::vector<std::string> smaller;
    if(vin1.size() >= vin2.size()){
        bigger = vin1;
        smaller = vin2;
    }else{
        bigger = vin2;
        smaller = vin1;
    }
    for(int i = 0; i < bigger.size(); i++){
        vout.push_back(bigger[i]);
    }
    for(int i = 0; i < smaller.size(); i++){
        if(search_vector(smaller[i], vout) == -1){
            vout.push_back(smaller[i]);
        }
    }
}
void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for(int i = 0; i < vin1.size(); i++){
        for(int j = 0; j < vin2.size(); j++){
            if(vin1[i] == vin2[j]){
                vout.push_back(vin1[i]);
            }
        }
    }
}


int main(){
    std::vector<std::string> v1, v2, vunion, vintersect;
    std::ifstream ware1, ware2;
    std::ofstream intersect, uni;
    uni.open("union.txt");
    intersect.open("intersection.txt");
    ware1.open("warehouse1.txt");
    ware2.open("warehouse2.txt");
    if(!ware1.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;

    }
    if(!ware2.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;

    }
    std::string tmp;
    while(ware1 >> tmp){
        v1.push_back(tmp);
    }
    while(ware2 >> tmp){
        v2.push_back(tmp);
    }

    union_vector(v1, v2, vunion);
    intersection_vector(v1, v2, vintersect);

    for(int i = 0; i < vunion.size(); i++){
        uni << vunion[i] << std::endl;
    }
    for(int i = 0; i < vintersect.size(); i++){
        intersect << vintersect[i] << std::endl;
    }
    ware1.close();
    ware2.close();
    intersect.close();
    uni.close();
}