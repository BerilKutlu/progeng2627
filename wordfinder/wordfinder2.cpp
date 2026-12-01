#include <iostream>
#include <vector>
#include <string>

void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, 
std::vector<std::string>& solution, std::vector<std::string>& not_found){
    solution = grid;
    not_found.clear();
    for(int i = 0; i < solution.size(); i++){
        for(int j = 0; j < solution[i].size(); j++){
            solution[i][j] = '#';
        }
    }
    for(int i = 0; i < words.size(); i++){
        std::string word = words[i];
        bool found = false;
        //horizontal
        for(int j = 0; j < solution.size() && !found; j++){
            for(int k = 0; k <= (solution[0].size() - word.size()) && !found; k++){
                bool match = true;
                for(int m = 0; m < word.size(); m++){
                    if(grid[j][k + m] != word[m]){
                        match = false;
                    }
                }
                if(match){
                    found = true;
                    for(int n = 0; n < word.size(); n++){
                        solution[j][k + n] = grid[j][k + n];
                    }
                }
            }
        }
        //vertical
        for(int j = 0; j < solution[0].size() && !found; j++){
            for(int k = 0; k <= solution.size() - word.size() && !found; k++){
                bool match = true;
                for(int m = 0; m < word.size(); m++){
                    if(grid[k + m][j] != word[m]){
                        match = false;
                    }
                    
                }
                if(match){
                        found = true;
                        for(int n = 0; n < word.size(); n++){
                            solution[k+n][j] = grid[k+n][j];
                        }
                }
            }
        }
        if(!found || (words[i].size() > grid[0].size())){
            not_found.push_back(word);
        }
    }
    
}
int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}