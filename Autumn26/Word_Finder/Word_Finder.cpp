#include <iostream>
#include <string>
#include <vector>


//PLAN:

//Get every row and column as separate strings using either a function or indexing the grid vector

//Write a function that gets every possible combination of consecutive length n strings for a specified stirng using a length parameter
//consecutive_combination is a void function using passing by reference on an output vector, while taking in an int and a string

//Write a function that takes in a grid, the word, the row and column number (-1 if not important) and the starting index for row/column
//replace_word
//The starting index will be the index of the word in the consecutive_combination vector
//It will replace all the # from the starting index to the end of the word in the grid with the letters
//This will be used to form the solution vector

//Write the find_words function to loop through every word and every row and column
//It will use the length of the word in words and the row/column in consecutive_combination to check if word is in row/column
//Will utilise an in_vector function to check if an element is within a vector and return the index, if not in vector, push back, to not_found
//Will then use replace_word to form the output

//ENDPLAN

std::string char_to_string(char s) {
    std::string out;
    out.push_back(s);
    return out;
}

//Function to obtain the column of a vector (the grid) as a string
std::string get_column (const std::vector<std::string>& in, int index) {
    std::string column;
    for (int i=0;i<size(in);i++) {
        column.push_back(in[i][index]);
    }
    return column;
}

//For given test main() rows:
//out will have size for given length
//7 1
//6 2
//5 3
//4 4
//3 5 
//2 6
//1 7
//size(line) = 7
//Therefore out.size = line.size() - length + 1
void consecutive_combination(std::string line, int length, std::vector<std::string>& out) {
    
    if (line.size() >= length) {
        for(int i=0;i<(line.size()-length+1);i++) {
            std::string combination = "";
            for(int j=0;j<length;j++) {
                combination.push_back(line[i+j]);
            }
            out.push_back(combination);
        }
    }
}

int in_vector(const std::vector<std::string> in, std::string word) {

    for (int i=0;i<size(in);i++) {
        if (in[i] == word) {
            return i;
        }
    }
    return -1;
}

//Replaces values in grid with another 
void replace_word(std::vector<std::string>& grid, std::string word, int row, int column, int starting_index) {
    if (!(row == -1)) {
        for(int i=0;i<word.size();i++) {
            grid[row].at(starting_index+i) = word[i];
        }
    }
    
    if (!(column == -1)) {
        for (int i=0;i<word.size();i++) {
            grid[starting_index+i][column] = word[i];
        }
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    
    std::vector<std::string> found;
    std::string hash;

    //sets up a # grid for replace_words to be used on in solution
    for(int i=0;i<grid.at(0).size();i++) {
        hash.push_back('#');
    }
    for (int i=0;i<size(grid);i++) {
        solution.push_back(hash);
    }

    //loops through each row in grid and each word in words and uses consecutive_combinations and in_vector to determine if within rows
    for (int i=0;i<size(grid);i++) {
        for(int j=0;j<size(words);j++) {
            std::vector<std::string> combinations = {};
            consecutive_combination(grid[i],words[j].size(),combinations);
            int index = in_vector(combinations,words[j]);
            if (!(index == -1)) {
                replace_word(solution, words[j],i,-1,index);
                if (in_vector(found,words[j]) == -1) {
                    found.push_back(words[j]);
                }
            }
        }
    }

    //performs the same loop as above but for columns
    for (int i=0;i<grid[0].size();i++) {
        for(int j=0;j<size(words);j++) {
            std::vector<std::string> combinations = {};
            consecutive_combination(get_column(grid,i),words[j].size(),combinations);
            int index = in_vector(combinations,words[j]);
            if (!(index == -1)) {
                replace_word(solution, words[j],-1,i,index);
                if (in_vector(found,words[j]) == -1) {
                    found.push_back(words[j]);
                }
            }
        }
    }


    //Finds the not found words
    for (int i=0;i<size(words);i++) {
        if (in_vector(found,words[i]) == -1) {
            not_found.push_back(words[i]);
        }
    }


}

int main(){

    std::cout << "------------------------------------" << std::endl;
    std::cout << "Test case 1:" << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << std::endl;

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

    std::cout << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << "Test case 2:" << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << std::endl;
    
    std::vector<std::string> grid2 = {
        "alpfbmwmaaas",
        "pgdvrnmeamaa",
        "lselitelrmaa",
        "agnaunmiaaaa",
        "cfemltntaama",
        "esdaaaaeaaaa",
        "HELLOHELLOHm"
    };

    std::vector<std::string> words2 = {"alp", "place", "m", "elite", "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"};
    std::vector<std::string> solution2;
    std::vector<std::string> not_found2;

    find_words(grid2, words2, solution2, not_found2); 

    std::vector<std::string> expected_solution2 = {
        "alp##m#m####",
        "p#####me#m##",
        "l#elitel#m##",
        "a#####mi####",
        "c##m###t##m#",
        "e######e####",
        "###########m"
    };

    std::vector<std::string> expected_not_found2 = {"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"};

    if( (solution2 == expected_solution2) && (not_found2 == expected_not_found2) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution2.size(); i++){
        std::cout << solution2[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found2.size(); i++){
        std::cout << not_found2[i] << std::endl;
    }

    std::cout << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << "Test case 3:" << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << std::endl;
    
    std::vector<std::string> grid3 = {
        "hellosbhguyisbdvisokjnvosgufpantrynsidugndsbplacesdajggonlynasjdfboa",
    };

    std::vector<std::string> words3 = {"hello", "guy", "pantry", "place", "polygon", "entry", "bar", "only", "sonly", "dug"};
    std::vector<std::string> solution3;
    std::vector<std::string> not_found3;

    find_words(grid3, words3, solution3, not_found3); 

    std::vector<std::string> expected_solution3 = {
        "hello###guy#################pantry###dug####place######only#########",
    };

    std::vector<std::string> expected_not_found3 = {"polygon", "entry", "bar", "sonly"};

    if( (solution3 == expected_solution3) && (not_found3 == expected_not_found3) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution3.size(); i++){
        std::cout << solution3[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found3.size(); i++){
        std::cout << not_found3[i] << std::endl;
    }

    std::cout << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << "Test case 4:" << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << std::endl;
    
    std::vector<std::string> grid4 = {
        "s",
        "m",
        "o",
        "l",
        "d",
        "e",
        "r",
        "i",
        "n",
        "g"
    };

    std::vector<std::string> words4 = {"smoldering", "mold", "ring", "hello"};
    std::vector<std::string> solution4;
    std::vector<std::string> not_found4;

    find_words(grid4, words4, solution4, not_found4); 

    std::vector<std::string> expected_solution4 = {
        "s",
        "m",
        "o",
        "l",
        "d",
        "e",
        "r",
        "i",
        "n",
        "g"
    };

    std::vector<std::string> expected_not_found4 = {"hello"};

    if( (solution4 == expected_solution4) && (not_found4 == expected_not_found4) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution4.size(); i++){
        std::cout << solution4[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found4.size(); i++){
        std::cout << not_found4[i] << std::endl;
    }

    std::cout << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << "Test case 5:" << std::endl;
    std::cout << "------------------------------------" << std::endl;
    std::cout << std::endl;
    
    std::vector<std::string> grid5 = {
        "peep",
        "peep",
        "peep",
        "peep"
    };

    std::vector<std::string> words5 = {"hook", "monster"};
    std::vector<std::string> solution5;
    std::vector<std::string> not_found5;

    find_words(grid5, words5, solution5, not_found5); 

    std::vector<std::string> expected_solution5 = {
        "####",
        "####",
        "####",
        "####",
    };

    std::vector<std::string> expected_not_found5 = {"hook", "monster"};

    if( (solution5 == expected_solution5) && (not_found5 == expected_not_found5) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution5.size(); i++){
        std::cout << solution5[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found5.size(); i++){
        std::cout << not_found5[i] << std::endl;
    }

}