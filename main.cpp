/******************************************************************************
Valdivia Alexis 
Project 4: Recreating RushHour game with car colors. Using class and struct to create
data type coordinates to store row and column coordinates. Class Rushhour stores the
board as a private data that cant change without directly accessing. Public member
functions are used to display the board to the user, find the coordinates location, 
check to see if we can move the car, by using branches and 

*******************************************************************************/
#include <iostream>
#include "RushHour.h"
#include <string>

using namespace std;

int main()
{
    string fileName; 
    cout << "Enter filename: ";
    cin >> fileName;

    RushHour game(fileName);
    game.displayBoard();

    string move = "";
    while (move != "Q"){
        cout << "Enter next move (or Q to quit): ";
        cin >> move;

        if (move == "Q"){
            break;
        }
        char car = toupper(move[0]);
        int paces = move[1] - '0';
        char direction = toupper(move[2]);

        game.moveEntireCar(car, paces, direction);
        game.displayBoard();
        if (game.checkIfWon()){
            cout << "You win! Congratulations!" << endl; 
            break;  
        }
    }
    return 0;
}