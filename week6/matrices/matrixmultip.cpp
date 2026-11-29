#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <sstream>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    // we can use a stringstream as if it were a stream object 
    // such as std::cout or something of type
    // std::ifstream or std::ofstream

    ss << s;
    while(ss >> tmp){
        // std::stod converts from string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}


std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    // std::getline reads a whole line as a string
    // by default the separator is the newline
    // rather than any whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

std::string matrix_to_string(std::vector<std::vector<double>> m){

    std::stringstream out;
    // to set precision when printing
    out << std::fixed << std::setprecision(2);

    for(int i = 0; i < m.size(); i++){
        for(int j = 0; j < m[0].size(); j++){
            out << (m[i][j]) << "\t";
        }
        out << "\n";
    }

    // getting the std::string representation 
    // of this std::stringstream object
    return out.str();
}

double scalar_product(std::vector<double> row, std::vector<double> col){
    double result = 0;
    for(int i = 0; i < row.size(); i++){
        result += row[i] * col[i];
    }
    return result;
}

std::vector<double> extract(std::vector<std::vector<double>> m, int a){
    std::vector<double> result;
    for(int i = 0; i < m.size(); i++){
        result.push_back(m[i][a]);
    }
    return result;
}

int main(int argc, char* argv[]){
    if(argc != 3){
        std::cout << "please enter 2 files" << std::endl;
        return EXIT_FAILURE;
    } 
    std::vector<std::vector<double>> result;
    std::vector<double> result_row = {};
    std::vector<double> tmp;
    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);
    
    for(int j = 0; j < m1.size(); j++){
        for(int i = 0; i < m1[j].size(); i++){
            tmp = extract(m2, i);
            result_row.push_back(scalar_product(m1[j],tmp));
        }
        result.push_back(result_row);
        result_row = {};
    }
    std::cout << matrix_to_string(m1) << std::endl;
    std::cout << "*" << std::endl << std::endl;
    std::cout << matrix_to_string(m2) << std::endl;
    std::cout << "=" << std::endl << std::endl;
    std::cout << matrix_to_string(result) << std::endl;

}
