#include <iostream>
#include <fstream>
#include <cstdlib>

int main(int argc, char* argv[]){
    if(argc != 2){
        std::cout << "please only put one line in." << std::endl;
        return EXIT_FAILURE;
    }
    std::ifstream infile;
    infile.open(argv[1]);
    if(!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::string word;
    while(infile >> word){
        std::cout << word << " " << std::endl;
    }
    infile.close();
}