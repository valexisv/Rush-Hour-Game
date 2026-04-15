#ifndef RushHour_H
#define RushHour_H
#include <string>
#include <vector>
#include <iostream>
#include <fstream>

using namespace std;
// created a Coordinate data type to organize data of coordinates
struct Coordinate{
    int row;
    int col;
};

class RushHour{
    private:
        char board[6][6]; 
        void getDirection(char direction, int &rowChange, int &colChange);
        vector<Coordinate> carCoordinates(char car);
    public:
        RushHour(string fileName);
        void displayBoard();
        bool carExist(char car);
        void moveStep(char car, char direction);
        bool canMove(char car, char direction);
        void moveEntireCar(char car, int paces, char direction);
        bool checkIfWon();
};

#endif