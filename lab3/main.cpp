#include "Game.h"
#include <iostream>
#include <iomanip>
#include <sstream>
int main() {
    Board board;
    MoveHistory history; HintFinder hint; PuzzleGame game;
    std::string line;
    while (true) {
        std::cout << "\n2248 | Score: " << board.points() << '\n';
        for (int row=0; row<board.size(); ++row) {
            for (int col=0; col<board.size(); ++col) std::cout << std::setw(8) << board.at({row,col});
            std::cout << '\n';
        }
        if (!board.hasMove()) { std::cout << "No moves left\n"; break; }
        std::cout << "Enter row column pairs (1-5), h for hint, u for undo, or q to quit: ";
        if (!std::getline(std::cin,line) || line=="q") break;
        if(line=="h") { if(hint.find(board)) for(auto cell:hint.path()) std::cout << cell.row+1 << " " << cell.column+1 << "  "; continue; }
        if(line=="u") { try { history.undo(board); } catch(const std::exception& e) { std::cout << e.what(); } continue; }
        std::istringstream input(line);
        std::vector<Cell> path;
        int row, column;
        while (input >> row >> column) path.push_back({row-1,column-1});
        try { Board before=board; Number result=board.merge(path); history.remember(before); game.move(path,result); }
        catch (const std::exception& error) { std::cout << error.what() << '\n'; }
    }
    game.finish(board);
}
