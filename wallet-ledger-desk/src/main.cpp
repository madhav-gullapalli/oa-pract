#include "wallet.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
namespace {
std::string read_all(std::istream& in) {
    std::ostringstream out;
    out<<in.rdbuf();
    return out.str();
}
bool blank(const std::string& line) {
    return line.find_first_not_of(" \t\r\n")==std::string::npos;
}
void emit(const wallet::j::object& result) {
    std::cout<<wallet::j::serialize(result)<<'\n';
}
void process(wallet::State& state,std::istream& input) {
    std::string line;
    while(std::getline(input,line)) {
        if(blank(line)) continue;
        auto event=wallet::j::parse(line);
        emit(wallet::dispatch(state,event.as_object()));
    }
}
}
int main(int argc,char** argv) {
    if(argc!=3) {
        std::cerr<<"usage: wallet config.json events.jsonl\n";
        return 2;
    }
    try {
        std::ifstream config(argv[1]),events(argv[2]);
        if(!config||!events) throw std::runtime_error("cannot open input");
        auto state=wallet::load_config(wallet::j::parse(read_all(config)).as_object());
        process(state,events);
    } catch(const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
