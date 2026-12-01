#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

void transposeToGrid(
    const std::vector<std::vector<int>>& gridTIndex,
    std::vector<std::vector<int>>& gridIndex
){
    for(int i = 0; i < gridTIndex.size(); i++){
        int row = gridTIndex[i][1];
        int col = gridTIndex[i][0];

        gridIndex.push_back({row, col});
    }
}

bool search_word(
    const std::vector<std::string>& grid,
    const std::string& word,
    std::vector<std::vector<int>>& gridIndex
){
    bool found = false;

    for(int r = 0; r < grid.size(); r++){
        for(int c = 0; c < grid[r].size(); c++){

            if(word[0] == grid[r][c] && c + word.size() <= grid[r].size()){

                bool match = true;

                for(int k = 0; k < word.size(); k++){
                    if(word[k] != grid[r][c+k]){
                        match = false;
                        break;
                    }
                }

                if(match){
                    found = true;

                    for(int k = 0; k < word.size(); k++){
                        gridIndex.push_back({r, c+k});
                    }
                }
            }
        }
    }

    return found;
}

void gridSol(
    const std::vector<std::string>& grid,
    const std::vector<std::vector<int>>& gridIndex
){
    std::vector<std::string> gridSol = grid;

    for(int r = 0; r < grid.size(); r++){
        for(int c = 0; c < grid[r].size(); c++){

            bool found = false;

            for(int k = 0; k < gridIndex.size(); k++){
                if(gridIndex[k][0] == r && gridIndex[k][1] == c){
                    found = true;
                    break;
                }
            }

            if(!found){
                gridSol[r][c] = '#';
            }
        }
    }

    for(int i = 0; i < gridSol.size(); i++){
        std::cout << gridSol[i] << std::endl;
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<std::vector<int>> gridIndex;
    std::vector<std::string> gridTranspose;
    std::vector<std::vector<int>> gridTIndex;
    std::string temp;

    for (int i = 0; i < grid[0].size(); i++){
        for (int j = 0; j < grid.size(); j++){
            temp.push_back(grid[j][i]);
        }
        gridTranspose.push_back(temp);
        temp = "";
    }

    for(int i = 0; i < words.size(); i++){

        bool horizontal = search_word(grid, words[i], gridIndex);

        bool vertical = search_word(gridTranspose, words[i], gridTIndex);

        if(horizontal || vertical){
            solution.push_back(words[i]);
        }
        else{
          not_found.push_back(words[i]);
        }
    }

    transposeToGrid(gridTIndex, gridIndex);
    std::cout << "Grid solution:" << std::endl;
    gridSol(grid, gridIndex);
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

    std::cout << std::endl;

    std::cout << "Found words:" << std::endl;

    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << std::endl;

    std::cout << "Not found:" << std::endl;

    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}