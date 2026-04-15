#include "RushHour.h"

using namespace std;
//read the file and change - to . 
RushHour::RushHour(string fileName){
    ifstream file(fileName);

    for (int i = 0; i < 6; i++){
        string line;
        getline(file, line);
        for (int j = 0; j < 6; j++){
            if(line[j] == '-'){
                board[i][j] = '.';
            }else{
                board[i][j] = line[j];
            } 
        }
    }
}

//Display the board (print the board)
void RushHour::displayBoard(){
    cout << "--------" << endl;
    for (int i = 0; i < 6; i++){
        cout << "|";
        for (int j = 0; j < 6; j++){
            cout << board[i][j];
        }
        if (i == 2){
            cout << "=";
        }else {
            cout << "|";
        }
        cout << endl;
    }
    cout << "--------" << endl;
}
//carExist 
bool RushHour::carExist(char car){
    for(int i = 0; i < 6; i++){
        for(int j = 0; j < 6; j++){
            if (board[i][j] == car){
                return true;
            }
        }
    }
    return false;
}
//Find all coordinates collect function
    //collect row, col  
vector<Coordinate> RushHour::carCoordinates(char car){
    vector<Coordinate> positions; // an empty vector
    for (int i = 0; i < 6; i++){
        for (int j = 0; j < 6; j++){
            if (board[i][j] == car){
                Coordinate point; //creating each coordinate using struct 
                point.row = i;
                point.col = j;
                //appending each coordinate in the vector
                positions.push_back(point); 
            }
        }
    }
    return positions; // filled up vector
}
//Create a  getDirection
void RushHour::getDirection(char direction, int &rowChange, int &colChange){
    if (direction == 'L'){
        colChange = -1;
        rowChange = 0;
    }else if(direction == 'R'){
        colChange = 1;
        rowChange = 0;
    }else if(direction == 'U'){
        colChange = 0;
        rowChange = -1;
    }else if(direction == 'D'){
        colChange = 0;
        rowChange = 1;
    }
}

//Can the car move?
    //edges of the board
    //other cars blocking
bool RushHour::canMove(char car, char direction){
    vector<Coordinate> positions = carCoordinates(car);
    int rowChange = 0;
    int colChange = 0;
    getDirection(direction, rowChange, colChange);
    int size = positions.size();
    for(int i = 0; i < size; i++){
        int newRow = positions[i].row; //current row of this cell
        int newCol = positions[i].col; //current col of this cell

        newRow += rowChange; //where this cell WOULD move to
        newCol += colChange; //where this cell WOULD move to

        if (newRow < 0 || newRow >= 6 || newCol < 0 || newCol >= 6){
            return false; //out of bounds
        }else if(board[newRow][newCol] != '.' && board[newRow][newCol] != car){
            return false; // check if a car is in the way
        }
    }
    return true;
}


//move one step
    //clear old positions (.)
    //fill new positions with car letters
void RushHour::moveStep(char car, char direction){
    vector<Coordinate> positions = carCoordinates(car);
    int rowChange = 0;
    int colChange = 0;
    getDirection(direction, rowChange, colChange);
    int size = positions.size();
    for(int i = 0; i < size; i++){
        int row = positions[i].row;
        int col = positions[i].col;
        board[row][col] = '.';
    }
    for(int i = 0; i < size; i++){
        int newRow = positions[i].row + rowChange;
        int newCol = positions[i].col + colChange;
        board[newRow][newCol] = car;
    }
}

//move the entire car 
    //check if car exists, 
        //if false: print message 
        //else true: loop paces times
            //if canMove move step, else break
void RushHour::moveEntireCar(char car, int paces, char direction){
    if (!carExist(car)){
        cout << "That car is not on the board." << endl;
        return;
    }
    else{
        for (int i = 0; i < paces; i++){
            if (canMove(car, direction)){
                moveStep(car, direction);
            }else{
                break;
            }
        }
    }
}

//win
    //check if at position (2,5)
bool RushHour::checkIfWon(){
    return board[2][5] == 'R';
}