#include "desk.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
int main(int argc,char** argv){
    try {
        std::ifstream file;
        if(argc>1){file.open(argv[1]);if(!file) throw std::runtime_error("cannot open input");}
        std::istream& in=argc>1?static_cast<std::istream&>(file):std::cin;
        std::ostringstream text; text<<in.rdbuf();
        std::cout<<desk::j::serialize(desk::run(desk::j::parse(text.str()).as_object()))<<'\n';
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
