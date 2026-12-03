#include <iostream>
#include <string>
#include <vector>


void find_char (const std::vector <std::string>& grid, char thischar, std::vector<int>& rows, std::vector<int>& cols){
    int col_len = grid[0].size();
    int row_len = grid.size();

    for(int row = 0; row < row_len; row++){
        for(int col = 0; col < col_len; col++){
            if(grid[row][col] == thischar){
                rows.push_back(row);
                cols.push_back(col);
            }
        }
    }
}



bool check_horizontal(const std::vector <std::string>& grid, std::string word, int thisrow, int thiscol){
    int col_len = grid[0].size();
    int row_len = grid.size();
    
    for(int i = 0; i < word.size(); i++){
         if(thiscol >= col_len || grid[thisrow][thiscol] != word[i]){
            return false;
        }
        thiscol ++;
    }
    return true;
}

bool check_vertical(const std::vector <std::string>& grid, std::string word, int thisrow, int thiscol){
    int col_len = grid[0].size();
    int row_len = grid.size();
    
    for(int i = 0; i < word.size(); i++){
        if(thisrow >= row_len || grid[thisrow][thiscol] != word[i]){
            return false;
        }
        thisrow ++;
    }
    return true;
}

bool check_diagonal(const std::vector <std::string>& grid, std::string word, int thisrow, int thiscol){
    int col_len = grid[0].size();
    int row_len = grid.size();

    for(int i = 0; i < word.size(); i++){
        if(thisrow >= row_len || thiscol >= col_len || grid[thisrow][thiscol] != word[i]){
            return false;
        }
        thisrow ++;
        thiscol ++;
    }
    return true;
}


void find_words(
    const std::vector <std::string>& grid,
    const std::vector <std::string>& words,
    std::vector <std::string>& solution,
    std::vector <std::string>& not_found
){
    int col_len = grid[0].size();
    int row_len = grid.size();
    std::string empty;
    
    solution.clear();
    not_found.clear();

    for(int row = 0; row < row_len; row++){
        empty = "";

        for(int col = 0; col < col_len; col++){
            empty = empty + "#";
        }
        solution.push_back(empty);
    }


    char firstchar;
    std::vector <int> rows;
    std::vector <int> cols;

    for(int i = 0; i < words.size(); i++){

        firstchar = words[i][0];
        rows.clear();
        cols.clear();
        bool result_hor = false;
        bool result_ver = false;
        bool result_diag = false;
        int thiscol, thisrow, occurence = 0;

        find_char(grid, firstchar, rows, cols);

        if(rows.size() == 0 && cols.size() ==0){
            not_found.push_back(words[i]);
        }
        
        else{
            while(!(result_hor) && !(result_ver) && !(result_diag) && occurence < rows.size()){

                result_hor = check_horizontal(grid, words[i], rows[occurence], cols[occurence]);
                result_ver = check_vertical(grid, words[i], rows[occurence], cols[occurence]);
                result_diag = check_diagonal(grid, words[i], rows[occurence], cols[occurence]); 

                if(result_hor){
                    thiscol = cols[occurence];
                    for(int char_count = 0; char_count < words[i].size(); char_count++){
                        solution[rows[occurence]][thiscol] = words[i][char_count];
                        thiscol ++;
                    }
                }
                else if(result_ver){
                    thisrow = rows[occurence];
                    for(int char_count = 0; char_count < words[i].size(); char_count++){
                        solution[thisrow][cols[occurence]] = words[i][char_count];
                        thisrow ++;
                    }
                }
                else if(result_diag){                                       // NEW
                    thisrow = rows[occurence];
                    thiscol = cols[occurence];
                    for(int char_count = 0; char_count < words[i].size(); char_count++){
                        solution[thisrow][thiscol] = words[i][char_count];
                        thisrow ++;
                        thiscol ++;
                    }
                }

                occurence ++;
                if(occurence == rows.size()){
                    if(!(result_hor) && !(result_ver) && !(result_diag)){
                        not_found.push_back(words[i]);
                    }
                }
                
            }
        }
    }
}


bool run_test(const std::string& test_name,
              const std::vector<std::string>& grid,
              const std::vector<std::string>& words,
              const std::vector<std::string>& expected_solution,
              const std::vector<std::string>& expected_not_found){
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    bool passed = (solution == expected_solution) && (not_found == expected_not_found);
    if(passed){
        std::cout << test_name << ": passed" << std::endl;
    }
    else{
        std::cout << test_name << ": FAILED" << std::endl;
    }
    return passed;
}

int main(){
    run_test("brief example",
        {"xappleg","dzeazkg","zwazzbx","dxnqzoy","qyueytp","pythtyg"},
        {"peanut","bot","mango","apple","cinnamon"},
        {"#apple#","##e####","##a##b#","##n##o#","##u##t#","##t####"},
        {"mango","cinnamon"});

    run_test("two words in one row",
        {"zapplexyzwxbotyz"}, {"bot","apple"},
        {"#apple#####bot##"}, {});

    run_test("false start, right edge",
        {"abxabc","zzzzzz"}, {"abc"},
        {"###abc","######"}, {});

    run_test("bottom edge, runs off grid",
        {"xa","xb","xc"}, {"abc","abcd","xx"},
        {"xa","xb","#c"}, {"abcd"});

    run_test("single column",
        {"c","a","t"}, {"cat","at","dog"},
        {"c","a","t"}, {"dog"});

    run_test("nothing found",
        {"abc","def"}, {"xyz"},
        {"###","###"}, {"xyz"});
}

/*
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
//*/