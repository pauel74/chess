#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <climits> // for int min

#include <chrono>
#include <thread>

using namespace std;

const string cReset      = "\033[0m";
const string cWhiteBG = "\033[48;5;108m";
const string cBlackBG = "\033[48;5;65m";
const string cBlackPiece = "\033[30m";
const string cWhitePiece = "\033[37m";

int searchDepth = 1;

struct Piece {
  bool wasMoved = false;
  bool isWhite;
  char type = 'x';
  int value = 0;
  string icon;
};

struct Field {
  bool isWhite;
  Piece piece;
};

struct Turn {
  bool legal = false;
  vector<vector<Field>> board;
};

struct Move {
  int fromLine;
  int toLine;
  int fromColumn;
  int toColumn;
};

void drawBoard(vector<vector<Field>> board) {

  cout << "\033[H"; // instead of clearing

  cout << "   a  b  c  d  e  f  g  h" << endl;

  int scoreWhite = -1039;
  int scoreBlack = -1039;

  // scores
  for (int line = 0; line < board.size(); line++) {
    for (int column = 0; column < board[0].size(); column++) {
      if (board[line][column].piece.isWhite && board[line][column].piece.type != 'x') {
        scoreWhite += board[line][column].piece.value;
      }
      else if (board[line][column].piece.isWhite == false && board[line][column].piece.type != 'x') {
        scoreBlack += board[line][column].piece.value;
      }
    }
  }

  for (int line = 0; line < board.size(); line++) {
    cout << line + 1 << " ";
    for (int column = 0; column < board[0].size(); column++) {

      // bg color
      if (board[line][column].isWhite) {
        cout << cWhiteBG;
      }
      else {
        cout << cBlackBG;
      }

      // piece color
      if (board[line][column].piece.isWhite) {
        cout << cWhitePiece;
      }
      else if (!board[line][column].piece.isWhite) {
        cout << cBlackPiece;
      }

      // piece
      cout << " ";
      switch (board[line][column].piece.type) {
        case 'k': cout << "♚\uFE0E"; break;
        case 'q': cout << "♛\uFE0E"; break;
        case 'r': cout << "♜\uFE0E"; break;
        case 'b': cout << "♝\uFE0E"; break;
        case 'n': cout << "♞\uFE0E"; break;
        case 'p': cout << "♟\uFE0E"; break;

        default:
          cout << " ";
          break;
      }
      cout << " " << cReset;
    }
    cout << " " << line + 1;

    if (line == 0) {
      cout << "\tMINIMAX CHESS";
    }
    if (line == 1) {
      cout << "\tmade by \033]8;;https://github.com/pauel74\033\\\033[33mpauel74\033]8;;\033\\" << cReset;    }
    if (line == 2) {
      cout << "\t\033[90m---------------" << cReset;
    }
    bool gameOver = false;
    if (line == 4) {
      
      // end game
      if((scoreWhite-scoreBlack)>500) {cout << "\t\033[32m" << "YOU WON!" << cReset;}
      else if((scoreWhite-scoreBlack)<-500) {cout << "\t\033[31m" << "YOU LOST!" << cReset;}
      
      else {
        cout << "\tScore: ";
        if ((scoreWhite - scoreBlack) >= 1)  {cout << "\033[32m";} // green
        if ((scoreWhite - scoreBlack) <= -1) {cout << "\033[31m";} // red
        cout << scoreWhite-scoreBlack << cReset;
      }
    }
    if (line == 6) {
      cout << "\033[90m" << "\tDepth: " << searchDepth + 1 << cReset;
    }

    cout << endl;

    cout << "\033[J"; // clears everything below
  }

  cout << "   a  b  c  d  e  f  g  h" << endl;

  if((scoreWhite-scoreBlack)>500 || (scoreWhite-scoreBlack)<-500) {this_thread::sleep_for(5000ms); exit(0);}
}

vector<vector<Field>> generateBoard() {

  Field field;
  Piece piece;

  string color;
  int count = 1;

  vector<vector<Field>> board;

  // create chess board and fill it with Fields
  // including piece and field information
  for (int line = 0; line < 8; line++) {

    board.push_back(vector<Field>{});

    if (line % 2 == 0) {
      field.isWhite = true;
    }
    else {
      field.isWhite = false;
    }

    for (int column = 0; column < 8; column++) {

      board[line].push_back(field);

      if (field.isWhite == true) {
        field.isWhite = false;
      }
      else {
        field.isWhite = true;
      }

      count++;
    }
  }

  return board;
}

bool isLegal(vector<vector<Field>> board, Piece piece, int fromLine, int fromColumn, int toLine, int toColumn, bool playersTurn) { // only pieces rules

  // moving empty field
  if (board[fromLine][fromColumn].piece.type == 'x') {
    return false;
  }

  // not players piece
  if((board[fromLine][fromColumn].piece.isWhite && !playersTurn) || (!board[fromLine][fromColumn].piece.isWhite && playersTurn)) {
    return false;
  }

  // same field
  if(fromLine == toLine && fromColumn == toColumn) {
    return false;
  }

  // same color
  if (board[toLine][toColumn].piece.type != 'x' &&
      board[toLine][toColumn].piece.isWhite == board[fromLine][fromColumn].piece.isWhite) {
    return false;
  }

  int L = fromLine;
  int C = fromColumn;

  // pawns
  if (piece.type == 'p') {
    int moveSteps = 1;
    if (!piece.isWhite) {moveSteps = -1;}

    if (fromLine - toLine == moveSteps) {

      // blocked
      if (board[toLine][toColumn].piece.type != 'x' && fromColumn == toColumn) {return false;}

      // diagonal
      if (abs(fromColumn - toColumn) != 0) {
        if (abs(fromColumn - toColumn) > 1) {return false;}
        if (board[toLine][toColumn].piece.type != 'x') {
          return true;
        }
        return false;
      }
      return true;
    }

    moveSteps = 2;
    if (!piece.isWhite) {moveSteps = -2;}

    if (fromLine - toLine == moveSteps && piece.wasMoved == false && fromColumn - toColumn == 0) {

      // blocked
      if (board[toLine][toColumn].piece.type != 'x' && fromColumn == toColumn) {return false;}

      // dont hop over pieces
      int(moveSteps /= 2); // -2 -> -1 & 2 -> 1
      if (board[fromLine - moveSteps][fromColumn].piece.type != 'x') {return false;}

      return true;
    }
  }

  // rooks
  if (piece.type == 'r') {
    if ((fromLine == toLine) != (fromColumn == toColumn)) {

      // check for obstacles in the way
      int horizontalSteps = 0;
      int verticalSteps = 0;
      if (fromLine > toLine)     {verticalSteps--;}   // down
      if (fromLine < toLine)     {verticalSteps++;}   // up
      if (fromColumn > toColumn) {horizontalSteps--;} // left
      if (fromColumn < toColumn) {horizontalSteps++;} // right

      // so it doesnt start on its own squqre
      L += verticalSteps;
      C += horizontalSteps;

      while (L != toLine || C != toColumn) {
        if (board[L][C].piece.type != 'x') {return false;}
        L += verticalSteps;
        C += horizontalSteps;
      }

      return true;
    }
  }

  // knight
  if (piece.type == 'n') {
    //left right
    if (fromColumn - toColumn == 2 || fromColumn - toColumn == -2) {
      if (fromLine - toLine == 1 || fromLine - toLine == -1) {
        return true;
      }
    }
    //up down
    if (fromLine - toLine == 2 || fromLine - toLine == -2) {
      if (fromColumn - toColumn == 1 || fromColumn - toColumn == -1) {
        return true;
      }
    }
  }

  // bishop
  if (piece.type == 'b') {
    if (abs(fromColumn - toColumn) == abs(fromLine - toLine)) { // abs removes absolute value -5 -> 5

      // check for obstacles in the way
      int horizontalSteps = 0;
      int verticalSteps = 0;
      if (fromLine > toLine && fromColumn < toColumn) {verticalSteps--; horizontalSteps++;} // down right
      if (fromLine < toLine && fromColumn < toColumn) {verticalSteps++; horizontalSteps++;} // up right
      if (fromLine > toLine && fromColumn > toColumn) {verticalSteps--; horizontalSteps--;} // down left
      if (fromLine < toLine && fromColumn > toColumn) {verticalSteps++; horizontalSteps--;} // up left

      // so it doesnt start on its own squqre
      L += verticalSteps;
      C += horizontalSteps;

      while (L != toLine || C != toColumn) {
        if (board[L][C].piece.type != 'x') {return false;}
        L += verticalSteps;
        C += horizontalSteps;
      }

      return true;
    }
  }

  // king
  if (piece.type == 'k') {
    if ((abs(fromColumn - toColumn) < 2) && (abs(fromLine - toLine) < 2)) {
      return true;
    }
  }

  // queen
  if (piece.type == 'q') {

    int horizontalSteps = 0;
    int verticalSteps = 0;

    // rook
    if ((fromLine == toLine) != (fromColumn == toColumn)) {

      // check for obstacles in the way

      if (fromLine > toLine)     {verticalSteps--;}   // down
      if (fromLine < toLine)     {verticalSteps++;}   // up
      if (fromColumn > toColumn) {horizontalSteps--;} // left
      if (fromColumn < toColumn) {horizontalSteps++;} // right

      // so it doesnt start on its own squqre
      L += verticalSteps;
      C += horizontalSteps;

      while (L != toLine || C != toColumn) {
        if (board[L][C].piece.type != 'x') {return false;}
        L += verticalSteps;
        C += horizontalSteps;
      }

      return true;
    }

    // bishop
    if (abs(fromColumn - toColumn) == abs(fromLine - toLine)) { // abs removes absolute value -5 -> 5

      // check for obstacles in the way

      if (fromLine > toLine && fromColumn < toColumn) {verticalSteps--; horizontalSteps++;} // down right
      if (fromLine < toLine && fromColumn < toColumn) {verticalSteps++; horizontalSteps++;} // up right
      if (fromLine > toLine && fromColumn > toColumn) {verticalSteps--; horizontalSteps--;} // down left
      if (fromLine < toLine && fromColumn > toColumn) {verticalSteps++; horizontalSteps--;} // up left

      // so it doesnt start on its own squqre
      L += verticalSteps;
      C += horizontalSteps;

      while (L != toLine || C != toColumn) {
        if (board[L][C].piece.type != 'x') {return false;}
        L += verticalSteps;
        C += horizontalSteps;
      }

      return true;
    }

    // 1 step
    if ((abs(fromColumn - toColumn) < 2) && (abs(fromLine - toLine) < 2)) {
      return true;
    }
  }

  return false;
}

vector<Move> getMoves(vector<vector<Field>> board, bool isWhite) {
  Move move;
  vector<Move> moves;
  // cout << endl;
  int debugLine = 0;
  int legalMoves = 0;
  for (int line = 0; line < board.size(); line++) {
    for (int column = 0; column < board[0].size(); column++) { 
      for (int line2 = 0; line2 < board.size(); line2++) {
        for (int column2 = 0; column2 < board[0].size(); column2++) {
          if(isLegal(board, board[line][column].piece, line, column, line2, column2, isWhite)) {
            move.fromColumn = column;
            move.toColumn = column2;
            move.fromLine = line;
            move.toLine = line2;
            moves.push_back(move);
            legalMoves++; 
          }
        }
      }
    }
  }
  return moves;
}

int evaluate(vector<vector<Field>> board, bool isWhite) {
  // scores
  int scoreWhite = 0; int scoreBlack = 0;

  for (int line = 0; line < board.size(); line++) {
    for (int column = 0; column < board[0].size(); column++) {
      if (board[line][column].piece.isWhite && board[line][column].piece.type != 'x') {

        scoreWhite += (board[line][column].piece.value)*5;

        if(board[line][column].piece.value == 1) {
          scoreWhite += (7-line)-2;
        } // developing pawns

        if(board[line][column].piece.value == 3 && line != 7) {scoreWhite+=3;} // developed bishop and knight

        if((column > 2 && column < 5) && (line > 2 && line < 5) && board[line][column].piece.type != 'k') {scoreWhite+=3;} // bonus for center pieces
        if((column > 1 && column < 6) && (line > 2 && line < 5) && board[line][column].piece.type != 'k') {scoreWhite++;} // small bonus for near pieces
      }
      else if (!board[line][column].piece.isWhite && board[line][column].piece.type != 'x') {

        scoreBlack += (board[line][column].piece.value)*5;

        if(board[line][column].piece.value == 1) {
          scoreBlack += line-2;
        } // developing pawns

        if(board[line][column].piece.value == 3 && line != 0) {scoreBlack+=3;} // developed bishop and knight

        if((column > 2 && column < 5) && (line > 2 && line < 5) && board[line][column].piece.type != 'k') {scoreBlack+=3;} // bonus for center pieces
        if((column > 1 && column < 6) && (line > 2 && line < 5) && board[line][column].piece.type != 'k') {scoreBlack++;} // small bonus for near pieces
      }
    }
  }

  if(isWhite) {return scoreWhite-scoreBlack;}
  else {return scoreBlack-scoreWhite;}
}

Turn movePiece(vector<vector<Field>> board, int fromLine, int fromColumn, int toLine, int toColumn, bool playersTurn) {

  Turn turn;
  // turn is illegal by default
  turn.board = board;

  if (isLegal(board, board[fromLine][fromColumn].piece, fromLine, fromColumn, toLine, toColumn, playersTurn) != true) {
    // illegal
    return turn;
  };

  turn.legal = true;
  
  // pawn promotion to queen
  if(board[fromLine][fromColumn].piece.type == 'p') {
    if(toLine == 0 && board[fromLine][fromColumn].piece.isWhite || toLine == 7 && !board[fromLine][fromColumn].piece.isWhite) {
      board[fromLine][fromColumn].piece.type = 'q';
      board[fromLine][fromColumn].piece.icon = "♛\uFE0E";
      board[fromLine][fromColumn].piece.value = 9;
    }
  }

  // copy piece
  board[toLine][toColumn].piece = board[fromLine][fromColumn].piece;
  board[toLine][toColumn].piece.wasMoved = true;

  // clear old position
  board[fromLine][fromColumn].piece.type = 'x';
  board[fromLine][fromColumn].piece.value = 0;
  board[fromLine][fromColumn].piece.wasMoved = false;


  turn.board = board;

  // legal
  return turn;
}

int minimax(vector<vector<Field>> board, int depth, bool isAI) {

  int best;

  // dont look further if king was captured
  int score = evaluate(board, false);
  if (depth == 0 || score > 500 || score < -500) {
    return score;
  }

  // evaluate score if depth == 0
  if (depth == 0) {
    return evaluate(board, false);
  }

  // start value is worst possible condition for both sides
  if (isAI) {
    best = INT_MIN; // AI looks for highest score
  } else {
    best = INT_MAX; // player looks for the lowest score
  }

  // get moves
  vector<Move> moves = getMoves(board, !isAI);
  if (moves.empty()) {return score;}

  for (int i = 0; i < moves.size(); i++) {
    Move currentMove = moves[i];

    // try move
    Turn t = movePiece(board, currentMove.fromLine, currentMove.fromColumn, currentMove.toLine, currentMove.toColumn, !isAI);

    int score = minimax(t.board, depth - 1, !isAI);

    // keep best score
    if (isAI && score > best) {
      best = score;
    }
    if (!isAI && score < best) {
      best = score;
    }
  }

  return best;
}

// finds the best move for the ai
Move bestMove(vector<Move> moves, vector<vector<Field>> board) {
  Turn turn;
  int bestInt = INT_MIN;
  Move best;

  vector<Move> bestMoves; // all moves with the best score
  vector<vector<Field>> boardBackup = board;

  // try every move
  for(int i = 0; i<moves.size(); i++) {

    board = boardBackup;
    turn = movePiece(board, moves[i].fromLine, moves[i].fromColumn, moves[i].toLine, moves[i].toColumn, false);
    board = turn.board;

    int score = minimax(board, searchDepth, false);

    if(score >= bestInt) {
      best.fromColumn = moves[i].fromColumn;
      best.fromLine = moves[i].fromLine;
      best.toColumn = moves[i].toColumn;
      best.toLine = moves[i].toLine;

      // better move found
      if(score > bestInt) {
        bestMoves.clear();
        bestMoves.push_back(best);
      }

      // equally good move
      else if(score == bestInt) {
        bestMoves.push_back(best);
      }

      bestInt = score;
    }
  }

  // pick a random one
  return bestMoves[rand() % bestMoves.size()];
}

Move findMove(vector<vector<Field>> board, int toLine, int toColumn) {
  // finds valid move to a position

  Move move;

  vector<Move> moves = getMoves(board, true);
  vector<Move> validMoves;

  for(int i = 0; i<moves.size(); i++) {
    if(moves[i].toColumn == toColumn && moves[i].toLine == toLine) {
      validMoves.push_back(moves[i]);
    }
  }

  Move invalid;
  invalid.fromColumn = -1;
  
  if(validMoves.size() == 0) {
    return invalid;
  }

  if(validMoves.size() > 1) {
    for(int i = 0; i<validMoves.size(); i++) {
      cout << "\033[90m" << "[" << i+1 << "] ";
      cout << board[validMoves[i].fromLine][validMoves[i].fromColumn].piece.icon << " ";

      char column = 'a' + validMoves[i].fromColumn; // converts to column

      cout << column;
      cout << (validMoves[i].fromLine)+1 << endl << cReset;

    }

    int choice;
    cin >> choice;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(10000, '\n');
      return invalid;
    }
    cin.ignore(10000, '\n'); // otherwise \n stays in input buffer making your turn being shown twice
    choice--;
    if(choice >= validMoves.size() || choice < 0) {return invalid;}
    else {return validMoves[choice];}
  }
  return validMoves[0];
}

vector<vector<Field>> inputHandling(vector<vector<Field>> board, bool playersTurn, bool firstStart) {

  Turn turn;

  turn.legal = false;
  while(turn.legal == false) {

    // get user input
    string userInput;
    vector<int> moves;

    // opponent ai
    if(!playersTurn) {
      cout << "\033[90m" << "\nthinking..." << endl << cReset;
      Move best = bestMove(getMoves(board, playersTurn), board);
      turn = movePiece(board, best.fromLine, best.fromColumn, best.toLine, best.toColumn, false);
      // this_thread::sleep_for(250ms);  // waits a bit
      return turn.board;
    }

    cout << "\033[?25l";  // hide cursor

    if(firstStart) {
      cout << "\n\033[1mWelcome to Minimax Chess!\033[0m" << endl;
      cout << "\033[90m-------------------------------" << cReset << endl;
      cout << "Type your move, e.g. \033[33me5\033[0m or \033[33me7e5\033[0m" << endl;
      cout << "Commands: \033[33mexit\033[0m, \033[33mdepth\033[0m" << endl;
      firstStart = false;
    }

    cout << "\n> ";
    getline(cin, userInput);

    // excpetions

    if(userInput == "exit") {
      exit(0);
    }
    else if(userInput == "depth") {

      cout << "\n[0] \033[33mgrabs any piece\033[0m\n"
      "[1] \033[33msees your answer to its move\033[0m\n"
      "[2] \033[33ma bit harder but noticeably slower\033[0m\n";
      cout << "\033[90meverything beyond is yet extremely slow\n" << cReset << "\n> ";
      cin >> searchDepth;

      if (cin.fail()) { 
        cin.clear();
        cin.ignore(10000, '\n');
      }
      cin.ignore(10000, '\n');
    }

    // convert user input into ints
    for (char c : userInput) {
      if (c >= '1' && c <= '8') {moves.push_back(int(c) - 49);} // converts to line
      if (c >= 'a' && c <= 'h') {moves.push_back(int(c) - 97);} // converts to column
    }

    if (moves.size() == 2) { // move to
      Move move = findMove(board, moves[1], moves[0]);
      if(move.fromColumn != -1) {
        turn = movePiece(board, move.fromLine, move.fromColumn, move.toLine, move.toColumn, true);
      }
      else {
        movePiece(board, 0, 0, 0, 0, true);
      }
    }
    else if (moves.size() == 4) { // move from to
      turn = movePiece(board, moves[1], moves[0], moves[3], moves[2], playersTurn); // a2a3 column line -> column line (1032)
    }
  }
  return turn.board;
}

vector<vector<Field>> addPieces(vector<vector<Field>> board) { // will clean this up later

  for (int line = 0; line < board.size(); line++) {
    for (int column = 0; column < board[0].size(); column++) {

      // black pieces

      if (line == 0) {
        // rooks
        if (column == 0 || column == 7)
          board[line][column].piece.type = 'r';
        
        // knight
        if (column == 1 || column == 6)
          board[line][column].piece.type = 'n';

        // bishops
        if (column == 2 || column == 5)
          board[line][column].piece.type = 'b';

        // queen
        if (column == 3) {
          board[line][column].piece.type = 'q';
        }

        // king
        if (column == 4) {
          board[line][column].piece.type = 'k';
        }

        board[line][column].piece.isWhite = false;
      }

      // pawns
      if (line == 1) {
        board[line][column].piece.type = 'p';
        board[line][column].piece.isWhite = false;
      }

      // white pieces

      if (line == 7) {
        // rooks
        if (column == 0 || column == 7)
          board[line][column].piece.type = 'r';

        // knight
        if (column == 1 || column == 6)
          board[line][column].piece.type = 'n';

        // bishops
        if (column == 2 || column == 5)
          board[line][column].piece.type = 'b';

        // queen
        if (column == 3) {
          board[line][column].piece.type = 'q';
        }

        // king
        if (column == 4) {
          board[line][column].piece.type = 'k';
        }

        board [line][column].piece.isWhite = true;
      }

      // pawns
      if (line == 6) {
        board[line][column].piece.type = 'p';
        board[line][column].piece.isWhite = true;
      }

      // values and icons
      if (board[line][column].piece.type == 'p') {board[line][column].piece.value = 1; board[line][column].piece.icon = "♟\uFE0E";}
      if (board[line][column].piece.type == 'n') {board[line][column].piece.value = 3; board[line][column].piece.icon = "♞\uFE0E";}
      if (board[line][column].piece.type == 'k') {board[line][column].piece.value = 1000; board[line][column].piece.icon = "♚\uFE0E";}
      if (board[line][column].piece.type == 'q') {board[line][column].piece.value = 9; board[line][column].piece.icon = "♛\uFE0E";}
      if (board[line][column].piece.type == 'r') {board[line][column].piece.value = 5; board[line][column].piece.icon = "♜\uFE0E";}
      if (board[line][column].piece.type == 'b') {board[line][column].piece.value = 3; board[line][column].piece.icon = "♝\uFE0E";}
    }
  }
  return board;
}

void gameLoop(vector<vector<Field>> board) {
  bool firstStart = true;
  int count = 0;
  bool playersTurn;
  while (true) {
    drawBoard(board);
    if(count % 2 == 0) {playersTurn = true;}
    else {playersTurn = false;}
    count++;
    board = inputHandling(board, playersTurn, firstStart);
    firstStart = false;
  }
}

int main() {
  srand(time(0));
  gameLoop(addPieces(generateBoard()));
  return 0;
}