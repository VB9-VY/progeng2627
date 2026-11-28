#include <iostream>
#include <fstream>
#include <vector>
#include <string>

int main(int argc, char* argv[]){

   
    if(argc != 2){
        std::cout << "this program accepts exactly one argument" << std::endl;
        return EXIT_FAILURE;
    }
    std::ifstream infile; 
    infile.open(argv[1]);

    std::vector<std::string> v;

    if(!infile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;

    while(infile >> tmp){
        v.push_back(tmp); 

    }


    infile.close(); 

    for(int i= 0; i<v.size(); i++){
        std::cout<<v[i]<<std::endl;
    }
}