#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
void merge_vectors_int(const std::vector<int>& v1, const std::vector<int>& v2, std::vector<int>& merged){
    for(int i = 0; i < v1.size(); i++){
        merged.push_back(v1[i]);
    }
    for(int i = 0; i < v2.size(); i++){
        merged.push_back(v2[i]);
    }
    for(int i = 0; i < merged.size(); i++){
        int min_index = i;
        for(int j = i + 1; j < merged.size(); j++){
            if(merged[j] < merged[i]){
                min_index = j;
            }
        }
        int tmp = merged[i];
        merged[i] = merged[min_index];
        merged[min_index] = tmp;
    }
}
int main(){

    std::vector<int> v1;
    std::vector<int> v2;
    std::vector<int> out;

    std::vector<int> expected_output;

    v1 = {1, 3, 5, 6};
    v2 = {4, 6, 10};
    expected_output = {1, 3, 4, 5, 6, 6, 10};

    merge_vectors_int(v1, v2, out);
    for(int i = 0; i < out.size(); i++){
        std::cout << out[i] << std::endl;
    }

    if(out == expected_output){ // we can compare the content of vectors (at least in some cases)
        std::cout << "passed" << std::endl;
    }
    else{
        std::cout << "not passed" << std::endl;
    }
    
}