#include "Game.h"

int main(){
    
    std::string path="config.txt";
    Game game(path);
    game.run();
    return 0;
}