#include <iostream>
#include <vector>


void grid_dimensions(const std::vector<std::string>& grid, int& width, int& height){
    width = grid[0].size();
    height = grid.size();
}

int word_in_string(std::string word, std::string row){
    int wordLen = word.size(), rowLen = row.size();
    if(word==row){
        return 0;
    }
    for (int i = 0; i<=rowLen-wordLen; i++){
        int j=0;
        while(word[j]==row[i+j]){
            j+=1;
        }
        if(j==wordLen){
            return i;
        }
    }
    return -1;
}


void get_col(int c, const std::vector<std::string>& grid, std::string& out){
    for(int i=0; i<grid.size();i++){
        out.push_back(grid[i][c]);
    }
}

bool find_word_in_row(const std::vector<std::string>& grid, std::string word, std::vector<int>& out){
    for(int i=0; i<grid.size(); i++){
        int num=word_in_string(word,grid[i]);
        if(num!=-1){
            out.push_back(num);
            out.push_back(i);
            return true;
        }
    }
    return false;
}

bool find_word_in_col(const std::vector<std::string>& grid, std::string word, std::vector<int>& out){
    for(int i=0; i<grid[0].size(); i++){
        std::string col;
        get_col(i,grid,col);
        int num = word_in_string(word,col);
        if(num!=-1){
            out.push_back(i);
            out.push_back(num);
            return true;
        }
    }
    return false;
}

void make_empty_grid(const std::vector<std::string>& grid, std::vector<std::string>& solution){
    int width, height;
    grid_dimensions(grid, width, height);
    for(int i=0; i<height; i++){
        std::string line;
        for(int j=0; j<width; j++){
            line.push_back('#');
        }
        solution.push_back(line);
    }
}

void insert_word_row(std::vector<std::string>& emptyGrid, std::string word, std::vector<int> coords){
    for(int i=0; i<word.size(); i++){
        emptyGrid[coords[1]][coords[0]+i]=word[i];
    }
}

void insert_word_col(std::vector<std::string>& emptyGrid, std::string word, std::vector<int> coords){
    for(int i=0; i<word.size(); i++){
        emptyGrid[coords[1]+i][coords[0]]=word[i];
    }
}

void find_words(const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found){
    
    make_empty_grid(grid,solution);

    for(int i=0; i<words.size(); i++){
        std::vector<int> coords;
        if(find_word_in_row(grid, words[i], coords)){
            insert_word_row(solution, words[i], coords);
        }
        else if(find_word_in_col(grid, words[i], coords)){
            insert_word_col(solution, words[i], coords);
        }
        else{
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