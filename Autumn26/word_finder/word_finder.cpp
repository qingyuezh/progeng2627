#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

std::vector<std::string> string_to_vector (std::string s){
    std::vector<std::string> vout;
    for(int i = 0 ; i < s.size(); i++){
        std::string ss;
        ss.push_back(s[i]);
        vout.push_back(ss);
    }
    return vout;
}

std::vector<std::vector<std::string>> get_matrix (const std::vector<std::string> & vin){
    std::vector<std::vector<std::string>> vout;
    for (int i = 0; i < vin.size(); i++){
        vout.push_back(string_to_vector(vin[i]));
    }

    return vout;
}

void get_column (int col, const std::vector<std::vector<std::string>> & vin, std::vector<std::string>& vout){
    for (int i = 0; i < vin.size(); i++){
        vout.push_back(vin[i][col]);
    }

}

void row_solution (const std::vector<std::string> & win, const std::vector<std::string>& vin, std::vector<std::string>& vout){

    std::vector<std::vector<std::string>> wmatrix = get_matrix(win) ;

    for (int i = 0; i < vin.size(); i++){

        bool found = false; 
        int length = 0;

        for (int l = 0 ; l < wmatrix.size() && found == false; l++){

            bool check = false;
            std::vector<std::string> word = wmatrix[l];

            if(i + word.size() <= vin.size() && vin[i] == word[0]){

                check = true;
                
                for (int m = 0 ; m < word.size(); m ++){
                    if (vin[i+m] != word [m]){
                        check = false;
                    }
                }

                if (check){
                    found = true;
                    length = word.size();
                }
                
            }
            
        }
        if(found){
            for(int w = 0; w < length; w++){
                vout.push_back(vin[i+w]);
            }
            i = i + length -1;

        }
        else {
            vout.push_back("#");
        }
        

    }

}

void row_grid(const std::vector<std::string>& words, const std::vector<std::string>& gridin, std::vector<std::vector<std::string>>& vout){
    std::vector<std::vector<std::string>> grid = get_matrix(gridin);
    for (int i = 0 ; i < grid.size(); i++){
        std::vector<std::string> v;
        row_solution(words,grid[i],v);
        vout.push_back(v);
    }
}

void col_grid(const std::vector<std::string>& words, const std::vector<std::string>& gridin, std::vector<std::vector<std::string>>& vout){
    std::vector<std::vector<std::string>> grid = get_matrix(gridin);
    std::vector<std::vector<std::string>> totalcol; //turn column of grid into rows
    for (int i = 0 ; i < grid[0].size(); i ++){
        std::vector<std::string> col;
        get_column(i , grid, col);
        totalcol.push_back(col);
    }

    std::vector<std::vector<std::string>> colout; //output answer for column only but column is row. 
    for (int i = 0 ; i < totalcol.size(); i++){
        std::vector<std::string> v;
        row_solution(words,totalcol[i],v);
        colout.push_back(v);
    }

    for (int i = 0 ; i < colout[0].size(); i ++){ // turn it back so that col are col, not row.
        std::vector<std::string> col;
        get_column(i , colout, col);
        vout.push_back(col);
    }



}

void compare_grid (const std::vector<std::vector<std::string>> & rowgrid, const std::vector<std::vector<std::string>> & colgrid, std::vector<std::vector<std::string>> & vout){
    for (int i = 0 ; i < rowgrid.size(); i ++){
        std::vector<std::string> line;
        for (int j = 0 ; j < rowgrid[i].size(); j ++){
            if (rowgrid[i][j] == colgrid[i][j]){
                line.push_back(rowgrid[i][j]);
            }
            else{
                if(rowgrid[i][j] != "#"){
                    line.push_back(rowgrid[i][j]);
                }
                else if (colgrid[i][j] != "#"){
                    line.push_back(colgrid[i][j]);
                }
            }
        }
        vout.push_back(line);
    }
}

int main(){
    std::vector <std::string> vin = {"o","i","h","e","y","b"};
    std::vector<std::string> word = {"hey", "oi"};
    std::vector<std::string> vout;
    row_solution(word, vin, vout);

    for(int i = 0 ; i < vout.size(); i ++){
        std::cout<<vout[i];
    }
    std::cout<<std::endl;

    std::vector <std::string> vin1 = {"o","i","h","e","y","b"};
    std::vector<std::string> word1 = {"oi", "b", "cool"};
    std::vector<std::string> vout1;
    row_solution(word1, vin1, vout1);

    for(int i = 0 ; i < vout1.size(); i ++){
        std::cout<<vout1[i];
    }

    std::cout<<std::endl;

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon", "egg"};

    std::vector<std::vector<std::string>> outr;
    std::vector<std::vector<std::string>> outc;
    std::vector<std::vector<std::string>> outt;
    row_grid(words,grid, outr);
    col_grid(words,grid, outc);
    compare_grid (outr,outc,outt);

    std::cout<<"rows:"<<std::endl;


    for (int i = 0 ; i < outr.size(); i ++){
        for (int j = 0 ; j < outr[i].size(); j ++){
            std::cout<<outr[i][j];
        }
        std::cout<<std::endl;
    }

    std::cout<<"cols:"<<std::endl;

    for (int i = 0 ; i < outc.size(); i ++){
        for (int j = 0 ; j < outc[i].size(); j ++){
            std::cout<<outc[i][j];
        }
        std::cout<<std::endl;
    }

    std::cout<<"total:"<<std::endl;

    for (int i = 0 ; i < outt.size(); i ++){
        for (int j = 0 ; j < outt[i].size(); j ++){
            std::cout<<outt[i][j];
        }
        std::cout<<std::endl;
    }
}