#include "game.h"
#include "ui.h"

int main() {
    Game game;
    UI ui(game);
    ui.run();
    return 0;
}
