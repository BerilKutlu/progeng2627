#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <vector>

int main(){
    std::ifstream input;
    std::ifstream story;
    story.open("story.txt");
    input.open("findwords.txt");
    std::vector<std::string> thestory;
    std::vector<std::string> thewords;
    std::string tmp;
    if(!story.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    if(!input.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    while(input >> tmp){
        thewords.push_back(tmp);
    }
    while(story >> tmp){
        thestory.push_back(tmp);
    }
    for(size_t i = 0; i < thewords.size(); i++){
        int count = 0;
        for(size_t j = 0; j < thestory.size(); j++){   // increment j here
            if(thewords[i] == thestory[j]){
                count++;
            }
        }
        std::cout << thewords[i] << " : " << count << std::endl;
    }
    story.close();
    input.close();
}