#include <memory>
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"

void run_numerical_game()
{
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}
int main()
{
    run_numerical_game();
    return 0;
}