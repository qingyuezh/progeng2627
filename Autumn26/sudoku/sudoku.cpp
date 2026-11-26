#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <string>
#include <fstream>

int two_to_oned(int row, int col, int rowlen){
    return row*rowlen + col;
}

int mfind(int n, const std::vector<int>&v){
    int c = 0;
    for (int i = 0; i < v.size(); i++){
        if(v[i]==n){
            c=c+1;
        }
    }
    if(c==0){
        return -1;
    }
    else{
        return c;
    }
}

bool check_sequence (const std::vector<int>&v){
    for (int i = 1; i < v.size()+1; i++){
        if(mfind(i,v)!=1){
            return false;
        }
    }
    return true;
}

void get_row (int r, const std::vector<int>&vin, std::vector<int> & vout){
    int rn = two_to_oned(r, 0, std::sqrt(vin.size()));
    for (int i = rn; i < rn + std::sqrt(vin.size()); i++){
        vout.push_back(vin[i]);
    }
}

void get_col (int col, const std::vector<int>&vin, std::vector<int> & vout){
    int cn = two_to_oned(0, col, std::sqrt(vin.size()));
    for (int i = cn; i < vin.size(); i = i + std::sqrt(vin.size())){
        vout.push_back(vin[i]);
    }
}

void get_subsq (int subsq, const std::vector<int>&vin, std::vector<int> & vout){
    int sqrt = std::sqrt(vin.size()); // 4
    int sqrtt = std::sqrt(std::sqrt(vin.size())); // 2
    //int row = subsq - subsq%sqrtt;
    //int col = sqrtt*(subsq % sqrtt - 1);
    //int rowlen = sqrt;

    int row = 0;
    int col = 0;

    for(int i = 0; i < subsq; i++){
        col = col + sqrtt;
        if(col == sqrt){
            col = 0;
            row = row + sqrtt;
        }
        
    }

    for(int i = row; i < row + sqrtt; i++){
        for(int j = col; j < col + sqrtt; j++){
            vout.push_back(vin[two_to_oned(i, j, sqrt)]);
        }
    }

    //std::cout << row << " " << col << std::endl;
    //int sn = two_to_oned(row,col,rowlen);
    /*
    for (int i = sn; i < sn + sqrtt*rowlen; i = i + rowlen){
        for (int j = i; j < j+sqrtt ; j++){
            std::cout << "DEBUG: " << i << " " << j << std::endl;
            vout.push_back(j);
        }
    }
        */
}

bool valid_check(const std::vector<int>&g){
    int side = std::sqrt(g.size());
    std::vector<int> seq;
    for (int i = 0; i < side; i++ ){
        seq.clear();
        get_row(i , g , seq);
        
        if(!check_sequence(seq)){
            return false;
        }
    }

    for (int i = 0; i < side; i++){
        seq.clear();
        get_col(i , g, seq);
        if(!check_sequence(seq)){
            return false;
        }
    }

    for (int i = 0; i < side; i++){
        seq.clear();
        get_subsq(i , g, seq);
        if(!check_sequence(seq)){
            return false;
        }
    }
    return true;
}

int main2(){return 0;
    std::vector<int> out, exout;

    out = {};
    exout = {1, 2, 4, 1};
    get_subsq (0, {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}, out);
    std::cout << (out == exout) << std::endl;

    out = {};
    exout = {3, 4, 2, 76};
    get_subsq (1, {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}, out);
    std::cout << (out == exout) << std::endl;

    out = {};
    exout = {4, 4, 9, 4};
    get_subsq (2, {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}, out);
    std::cout << (out == exout) << std::endl;

    out = {};
    exout = {4, 1, 1, -7};
    get_subsq (3, {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}, out);
    std::cout << (out == exout) << std::endl;
    // subs: 0; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 1 2 4 1
// subs: 1; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 3 4 2 76
// subs: 2; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 4 9 4
// subs: 3; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 1 1 -7
}

int main (int argc, char*argv[]){ 
    if (argc != 2){
        std::cout<<"One argument needed.";
        return EXIT_FAILURE;
    }

    std::vector<int> s;
    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "file not found" << std::endl;
        return EXIT_FAILURE;
    }
    int tmp;

    while (infile>>tmp){
        s.push_back(tmp);
    }

    int side = std::sqrt(s.size());

    for (int i = 0 ; i < side; i++){
        for (int j = 0 ; j <side; j++){
            std::cout<<s[two_to_oned(i,j,side)]<<"  ";
        }
        std::cout<<std::endl;
    }

    bool valid = valid_check(s);

    if(valid){
        std::cout<<"valid"<<std::endl;
    }
    else{
        std::cout<<"not valid"<<std::endl;
    }
}