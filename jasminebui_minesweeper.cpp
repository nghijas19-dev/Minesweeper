// Jasmine Bui
// ICS4U1
// Dec 20, 2024
// Minesweeper

// The initialization takes quite a bit, please be patient XD

#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <string>

using namespace std;


// Classes
class Board {
  public:
    int width;
    int height;
    int bombs;
    int flagsLeft;

  Board() {
    width = 0; 
    height = 0;
    bombs = 0;
    flagsLeft = 0;
  }

  Board(int size) {
    switch (size) {
      case 1:
        width = 9;
        height = 9;
        bombs = 10;
        flagsLeft = 10;
        break;

      case 2:
        width = 16;
        height = 16;
        bombs = 40;
        flagsLeft = 40;
        break;

      /*case 3:  
        width = 30;
        height = 16;
        bombs = 99;
        flagsLeft = 99;
        break;*/ //This takes too long to initialize
    }
  }

  int tiles() {
    return width * height;
  }
};


class Tile {
  public:
    int id;
    int x;
    int y;
    string content = "*";
    int adjacentBombs;
    bool isBomb = false;
    bool isFlagged = false;
    bool isRevealed = false;

  Tile() {
    x = 0;
    y = 0;
  }

  Tile(Board* b, int w, int l) {
    board = b;
    x = w;
    y = l;
  }

  void bombed() {
    isBomb = true;
  }

  void flagged() {
    if (!isFlagged && !isRevealed) {
      isFlagged = true;
      board->flagsLeft -= 1;}
      
    else cout << "You cannot flag this tile." << endl;

  }

  void unflagged() {
    if (isFlagged) {
      isFlagged = false;
      content = "*";
      board->flagsLeft += 1;
    }
      
    else cout << "You can't unflag a tile that isn't flagged." << endl;

  }

  void revealed() {
    isRevealed = true;
  }

  int reveal() {
    if (isRevealed || isFlagged) {
      return 0;
    }
    
    if (isBomb) {
      return -1;
    }
      
    else {
      return 1;
    }
  }

private:
  Board* board;
};


// Function to manage tiles by coordination within a linear array
Tile* searchTile(Board* board, Tile* tiles[], int w, int h) {
  int start = 0;
  int end = board->tiles()-1;
  while (start <= end) {
    int middle = (start+end)/2;
    if (tiles[middle]->x == w) {
      if (tiles[middle]->y == h) {
        return tiles[middle];
      }
        
      else if (tiles[middle]->y < h) {
        start = middle+1;
      }
        
      else if (tiles[middle]->y > h) {
        end = middle-1;
      }
    }
    
    if (tiles[middle]->x > w) {
      end = middle-1;
    }
      
    else if (tiles[middle]->x < w) {
      start = middle+1;
    }
  }
  return NULL;
}

// Function to print the board
void printBoard(Board* board, Tile* tiles[]) {
  int x = 0;
  cout << endl << endl;
  cout << "\t";
  for (int a = 0; a < board->width; a++) 
    cout << a << "\t";
  
  cout << endl << endl;
  for (int i = 0; i < board->height; i++) {
    cout << i << "\t";
    for (int j = 0; j < board->width; j++) {
      if (tiles[x]->isRevealed) {
        if (tiles[x]->isBomb) 
            cout << "\033[0;31;49mB\033[0m" << "\t"; 

        else if (tiles[x]->adjacentBombs > 0) 
            cout << "\033[0;34;49m" << tiles[x]->adjacentBombs << "\033[0m\t";

        else 
            cout << " " << "\t";
      } 
      else if (tiles[x]->isFlagged) 
        cout << "\033[0;31;49mF\033[0m" << "\t";

      else 
        cout << tiles[x]->content << "\t";

      x++;
    }
    cout << endl << endl;
  }
  cout << "Bombs: " << board->bombs << endl;
  cout << "Flags: " << board->flagsLeft << endl << endl;
}


// Function to count adjacent bombs 
void adjacentBombs(Board* board,Tile* tiles[], Tile* tile) {
  int count = 0;
  int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

  for (int i = 0; i < 8; i++) {
    int x = tile->x+dx[i];
    int y = tile->y+dy[i];

    if (x >= 0 && x < board->width && y >= 0 && y < board->height) {
      Tile* adjacentTile = searchTile(board, tiles, x, y);
      if (adjacentTile->isBomb) 
        count++;

    }
  tile->adjacentBombs = count;
  }
}

// Function for a recursive reveal loop
void adjacentReveal(Board* board, Tile* tiles[], Tile* tile) {
  int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1}; 
  tile->revealed();
  
  if (tile->adjacentBombs == 0) {
    for (int i = 0; i < 8; i++) {
      int x = tile->x+dx[i];
      int y = tile->y+dy[i];

      if (x >= 0 && x < board->width && y >= 0 && y < board->height) { 
        Tile* adjacentTile = searchTile(board, tiles, x, y);
        if (adjacentTile->isBomb) 
          continue;

        else if (adjacentTile->isRevealed) 
          continue;

        else { 
          if (adjacentTile->adjacentBombs == 0) {
            adjacentTile->revealed();
            adjacentReveal(board, tiles, adjacentTile);}

          else 
            adjacentTile->revealed();
        }
      }
    }
  }
}


// Bomb placement functions
void initializing(Board* board, Tile* tiles[]) {
  for (int i = 0; i < board->bombs; i++) {
    srand(time(NULL));
    int random = rand() % (board->tiles());
    int x = random / board->width;
    int y = random % board->height;
    if (searchTile(board, tiles, x, y)->isBomb) {
      i -= 1;
      continue;}
      
    else 
      searchTile(board, tiles, x, y)->bombed();
  }  
}

void replaceBomb(Board* board, Tile* tiles[]) {
  for (int i = 0; i < 1; i++) {
    int random = rand() % (board->tiles());
    int x = random / board->width;
    int y = random % board->height;
    if (searchTile(board, tiles, x, y)->isBomb) {
      i -= 1;
      continue;}
      
    else 
      searchTile(board, tiles, x, y)->bombed();
  }
}


// Game conditions and restart functions
void restart(Board* board, Tile* tiles[]) {
  board = NULL;
  tiles = NULL;
}

bool game(Board* board, Tile* tiles[]) {
  int counter = 0;
  for (int i = 0; i < board->tiles(); i++) {
    if (tiles[i]->isRevealed)
      counter++;}
  
  if ((counter < board->tiles() - board->bombs) || (counter == 0)) {
    if (board->flagsLeft == 0) 
      cout << "You have used all flags." << endl;
    
    return 1;}
  
  else {
    cout << "Yay! You won!" << endl <<
            "Do you want to play again? (y/n)" << "> ";
    char playAgain;
    cin >> playAgain;
    if (playAgain == 'y') {
      restart(board, tiles);
      return 1;}
      
    else cout << "Thanks for playing!" << endl;

    return 0;}

}

int main() { 
  cout << endl << endl;
  cout << "M\tI\tN\tE\tS\tW\tE\tE\tP\tE\tR" << endl << endl;

  
  // Choose difficulty
  int size;
  cout << "Enter your board size (1-2):" << endl << 
          "1. 9x9" << endl << 
          "2. 16x16" << endl <<
         // "3. 16x30" << endl << 
          "> ";
  cin >> size;
  
  if (!cin >> size) exit(1);
  while (size < 1 || size > 2) {
    cout << "Invalid input." << endl;
    cout << "Enter your board size (1-2): " << "> ";
    cin >> size;
    }

  
  // Initializing
  Board gameBoard = Board(size);
  Tile tileArray[gameBoard.tiles()];
  Tile* pointerArray[gameBoard.tiles()];
  int ind = 0;
  for (int i = 0; i < gameBoard.width; i++) {
    for (int j = 0; j < gameBoard.height; j++) {
      tileArray[ind] = Tile(&gameBoard, i, j);
      pointerArray[ind] = &tileArray[ind];
      tileArray[ind].id = ind;  
      ind++;
    }
  }
  
    cout << endl;
    printBoard(&gameBoard, pointerArray);

    int x, y;
    cout << "Enter your move." << endl << "(x) " << "> ";
    cin >> x;
    cout << "(y) " << "> ";
    cin >> y;
    while (x < 0 || x >= gameBoard.width || y < 0 || y >= gameBoard.height) {
      cout << "Invalid move. Please enter valid coordinates." << endl;
      cout << "(x) > ";
      cin >> x;
      cout << "(y) > ";
      cin >> y;
  }
    Tile* tile = searchTile(&gameBoard, pointerArray, x, y);

    initializing(&gameBoard, pointerArray);
    if (tile->isBomb) {
      replaceBomb(&gameBoard, pointerArray);
      tile->isBomb = 0;
    }

    cout << endl;
    for (int i = 0; i < gameBoard.height; i++) {
      for (int j = 0; j < gameBoard.width; j++) {
        Tile* tile1;
        tile1 = searchTile(&gameBoard, pointerArray, j, i);
        if (tile1->isBomb) 
          continue;
        else {
        adjacentBombs(&gameBoard, pointerArray, tile1);
        }
      }
    }

    adjacentReveal(&gameBoard, pointerArray, tile); 


    // Main game loop
    while (game(&gameBoard, pointerArray)) {
      char move, re;
      printBoard(&gameBoard, pointerArray);
      cout << "Flag (f), Unflag (u) or Reveal (r)?" << endl << 
              "Press (r) to Restart or (q) to Quit." << endl << 
              "> ";
      cin >> move;
      cout << endl;
      
      if (move == 'r') {
        cout << "Restarting..." << endl;
        restart(&gameBoard, pointerArray);
        main();
      }

      else if (move == 'q') {
        cout << "Quitting..." << endl;
        restart(&gameBoard, pointerArray);
        cout << "Quit. Please close the program." << endl;
        break;
      }

      else {
        cout << endl << "Enter your move." << endl << "(x) " << "> ";
        cin >> x;
        cout << "(y) " << "> ";
        cin >> y;
        cout << endl;
        tile = searchTile(&gameBoard, pointerArray, x, y);

        // Flag and unflag
        if (move == 'f') { 
          if (gameBoard.flagsLeft==0) 
            cout << "You have used all flags, please unflag a tile or reveal a tile." << endl;
        
          else tile->flagged();
        }

        else if (move == 'u') tile->unflagged();

        //Reveal
        else if (move == 'r') {
          if (tile->reveal() == -1) {
            for (int i = 0; i < gameBoard.tiles(); i++) 
              pointerArray[i]->revealed();
            
            printBoard(&gameBoard, pointerArray);
             cout << "BOMBED! You lose!" << endl;

           cout << "Would you like to restart? (y/n)" << endl << "> ";
            cin >> re;
            if (re == 'y') {
              cout << "Restarting..." << endl;
              restart(&gameBoard, pointerArray);
              main();
            }
              
           else {
              cout << "Thanks for playing!" << endl;
              return 0;
            }
          }

          else if (tile->reveal() == 0) 
            cout << "You cannot reveal this tile." << endl;

          else if (tile->reveal() == 1) 
            adjacentReveal(&gameBoard, pointerArray, tile); 
        }  

        else cout << "Invalid move." << endl;
      } 
    }
  
  return 0;
}