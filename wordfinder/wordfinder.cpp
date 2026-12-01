#include <iostream>
#include <vector>
#include <string>

void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, 
std::vector<std::string>& solution, std::vector<std::string>& not_found){
    std::vector<std::string> row;
    std::vector<std::string> column;
    std::string gword;
    std::string word;
    std::string roword;
    std::string colword;
    std::vector<std::string> found;
    bool isit;
    for(int i = 0; i < grid.size(); i++){
        gword = grid[i];
        for(int k = 0; k < words.size(); k++){
            word = words[k];
            isit = false;
            for(int j = 0; j < gword.size(); j++){
                for(int m = 0; m < word.size(); m++){
                    if(gword[j+m] == word[m]){
                        roword.push_back(word[m]);
                        isit = true;
                    } else{
                        roword.push_back('#');
                        isit = false;
                    }
                }
                if(roword.size() < gword.size()){
                    for(int n = 0; n < gword.size() - roword.size(); n++){
                        roword.push_back('#');
                    }
                }
                row.push_back(roword);
                if(isit){
                    found.push_back(word);
                }
                roword.clear();
            }
        }
    }
    solution = row;
    for(int i = 0; i < grid[0].size(); i++){
        gword.clear();
        for(int k = 0; k < grid.size(); k++){
            gword.push_back(grid[k][i]);
            for(int j = 0; j < gword.size(); j++){
                for(int m = 0; m < word.size(); m++){
                    if(gword[j + m] == word[m]){
                        solution[k][j+m].push_back(word[m]);
                    } else{
                        colword.push_back('#');
                    }
                    
                }
                if(colword.size() < gword.size()){
                    for(int n = 0; n < gword.size() - colword.size(); n++){
                        colword.push_back('#');
                    }
                }
                column.push_back(colword);
                if(isit){
                    found.push_back(word);
                }
                colword.clear();
                
            }
        }
    }
    std::vector<std::string> columntorow;
    std::string tmp;
    for(int i = 0; i < column[0].size(); i++){
        tmp.clear();
        for(int k = 0; k < column.size(); k++){
            tmp.push_back(column[k][i]);
        }
        columntorow.push_back(tmp);
    }
    solution = grid;
    for(int i = 0; i < row.size(); i++){
        for(int j = 0; j < row[0].size(); j++){
            if(row[i][j] == '#' && columntorow[i][j] == '#'){
                solution[i][j] = '#';
            } else if(row[i][j] != '#'){
                solution[i][j] = row[i][j];
            } else if(columntorow[i][j] != '#'){
                solution[i][j] = columntorow[i][j];
            }
        }
    }

    for(int i = 0; i < words.size(); i++){
        int count = 0;
        for(int j = 0; j < found.size(); j++){
            if(found[j] == words[i]){
                count++;
            }
        }
        if(count == 0){
            not_found.push_back(words[i]);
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