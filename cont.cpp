#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <cstdlib>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>

using namespace std;

#define SIZE 8

void setup_board(char board[][SIZE]){
    for (int i = 0; i<SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            // board[i][j] = (i + j) % 2 == 0 ? '1' : '0';
            board[i][j] = '-';
        }
    }

    // Capital for black pieces and small for white pieces
    
    //rooks
    board[0][0] = board[0][7] = 'R';
    board[7][0] = board[7][7] = 'r';
    //knights
    board[0][1] = board[0][6] = 'N';
    board[7][1] = board[7][6] = 'n';
    // Bishops
    board[0][2] = board[0][5] = 'B';
    board[7][2] = board[7][5] = 'b';
    // queen
    board[0][3] = 'Q';
    board[7][3] = 'q';
    // King
    board[0][4] = 'K';
    board[7][4] = 'k';

    // pawns
    for (int i = 0; i<SIZE; i++){
        board[1][i] = 'P';
        board[6][i] = 'p';
    }

}

void parse_move(char move[], int &r1, int &c1, int &r2, int &c2){
    c1 = move[0] - 'A';      // column A-H → 0-7
    r1 = 8 - (move[1] - '0'); // row 1-8 → array index 7-0
    c2 = move[2] - 'A';
    r2 = 8 - (move[3] - '0');
}



bool validBishop(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){
    // checking if the movement was diagonal
    if (abs(r2 - r1) != abs(c2 - c1))
        return false;

    // getting the direction of movement
    int row_wise = r2 > r1 ? 1 : -1;
    int col_wise = c2 > c1 ? 1 : -1;

    // checking the path to see if it is clear
    int r = r1 + row_wise;
    int c = c1 + col_wise;
    while (r != r2 && c != c2){
        
        if (board[r][c] != '-')
            return false;

        r += row_wise;
        c += col_wise; 
    }

    if (board[r2][c2] == '-')
        return true;

    // capture check
    if (curr_player == 1)
        return isupper(board[r2][c2]);

    if (curr_player == 2)
        return islower(board[r2][c2]);


    return false;

}

bool validRook(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){
    
    // validting the move (will move only vertical or horizonal)
    if ((r1 != r2 && c1 != c2))
        return false;

    
    // if vertical movement
    if (r1 != r2){
        int step = r2 > r1 ? 1 : -1;
        // checking the path
        int r = r1 + step;
        while (r != r2){
            if (board[r][c1] != '-') return false;
            r += step;
        }
    }
    // if horizontal move
    if (c1 != c2){
        int step = c2 > c1 ? 1 : -1;
        // checking the path
        int c = c1 + step;
        while (c != c2){
            if (board[r1][c] != '-') return false;
            c += step;
        }
    }

    // checking the destination
    if (board[r2][c2] == '-') return true;

    if (curr_player == 1) return isupper(board[r2][c2]);
    if (curr_player == 2) return islower(board[r2][c2]);
    
    return false;
    
}



bool validKing(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){

    if (curr_player == 1 && islower(board[r2][c2]))
        return false;

    if (curr_player == 2 && isupper(board[r2][c2]))
        return false;
   
    return (r2 == r1 - 1 && c1 == c2) || (r2 == r1 + 1 && c1 == c2)    // up and down move
        || (c2 == c1 - 1 && r1 == r2) ||(c2 == c1 + 1 && r1 == r2)  // left and right
        || (r2 == r1 - 1 && c2 == c1 - 1) || (r2 == r1 + 1 && c2 == c1 + 1) 
        || (r2 == r1 + 1 && c2 == c1 - 1) || (r2 == r1 - 1 && c2 == c1 + 1);   // diagonal

}

bool validQueen(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){
    return validBishop(board, r1, c1, r2, c2, curr_player) || validRook(board, r1, c1, r2, c2, curr_player);
}

bool validPawn(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){
    
    if (curr_player == 1){
        // checking if the move is two square
        if (r2 == r1 - 2 && c1 == c2){
            return r1 == 6 && board[r1 - 1][c1] == '-';
        }
        
        // Capturing movemnet
        if (r2 == r1 - 1 && c2 == c1 - 1){
            return isupper(board[r2][c2]); 
        }
        if(r2 == r1 - 1 && c2 == c1 + 1){
            return isupper(board[r2][c2]);
        }

        // normal movement
        return r2 == r1 - 1 && board[r2][c2] == '-';

    }

    if (curr_player == 2){
        // checking if the move is two square
        if (r2 == r1 + 2 && c1 == c2){
            return r1 == 1 && board[r1 + 1][c1] == '-';
        }
        
        // Capturing movemnet
        if (r2 == r1 + 1 && c2 == c1 + 1){
            return islower(board[r2][c2]); 
        }
        if(r2 == r1 + 1 && c2 == c1 - 1){
            return islower(board[r2][c2]);
        }

        // normal movement
        return r2 == r1 + 1 && board[r2][c2] == '-';
    }

    return false;
}
bool validKnignt(char board[][SIZE], int r1, int c1, int r2, int c2, int curr_player){
    if (curr_player == 1){
        return (((r2 == r1 -2 || r2 == r1 + 2) && (c2 == c1 - 1 || c2 == c1 + 1)) || ((c2 == c1 - 2 || c2 == c1 + 2) && (r2 == r1 - 1 || r2 == r1 + 1)))
         && (board[r2][c2] == '-' || isupper(board[r2][c2])); 
    }
    
    if (curr_player == 2){
        return (((r2 == r1 -2 || r2 == r1 + 2) && (c2 == c1 - 1 || c2 == c1 + 1)) || ((c2 == c1 - 2 || c2 == c1 + 2) && (r2 == r1 - 1 || r2 == r1 + 1)))
         && (board[r2][c2] == '-' || islower(board[r2][c2])); 
    }

    return false;
}
bool is_valid_move(char board[][SIZE], char move[], int curr_player){
    int r1, c1, r2, c2;
    parse_move(move, r1, c1, r2, c2);

    // boundary check
    if((r1 < 0 || r1 >= SIZE || c1 < 0 || c1 >= SIZE)  
    || (r2 < 0 || r2 >= SIZE || c2 < 0 || c2 >= SIZE))
        return false;

    char dest = board[r2][c2]; 
    char piece = board[r1][c1];

    // ownership checks
    if(piece == '-'){
        cerr << "Selected an empty square.\n";
        return false;
    }

    if(curr_player == 1 && isupper(piece)){
        cerr << "It is black's piece.\n";
        return false;
    }

    if(curr_player == 2 && islower(piece)){
        cerr << "It is white's piece.\n";
        return false;
    }

    // Capture check
    if(dest != '-' && ((curr_player == 1 && islower(dest))
        || (curr_player == 2 && isupper(dest))))
        return false;

    // piece wise movement check
    char selection = toupper(piece);  
    switch(selection){
        case 'P': return validPawn(board, r1, c1, r2, c2, curr_player);   
        case 'K': return validKing(board, r1, c1, r2, c2, curr_player);
        case 'Q': return validQueen(board, r1, c1, r2, c2, curr_player);
        case 'N': return validKnignt(board, r1, c1, r2, c2, curr_player);
        case 'B': return validBishop(board, r1, c1, r2, c2, curr_player);
        case 'R': return validRook(board, r1, c1, r2, c2, curr_player);
        default: return false;
    }
}


void apply_move(char board[][SIZE], int r1, int c1, int r2, int c2, bool& end){
    char piece = board[r1][c1];
    char dest = board[r2][c2];
    board[r2][c2] = piece;
    board[r1][c1] = '-';

    if (toupper(dest) == 'K')
        end = true;
}

int main(){
    int white_read[2];
    int white_write[2];
    int black_read[2];
    int black_write[2];

    pipe(white_read);
    pipe(white_write);
    pipe(black_read);
    pipe(black_write);

    // fork white
    pid_t pid1 = fork();
    if(pid1 == 0){
        close(white_read[1]);
        close(white_write[0]);
        close(black_read[0]);
        close(black_read[1]);
        close(black_write[0]);
        close(black_write[1]);

        dup2(white_read[0], STDIN_FILENO);
        dup2(white_write[1], STDOUT_FILENO);

        close(white_read[0]);
        close(white_write[1]);

        execlp("./white", "white", NULL);
        std::cerr << "execlp failed\n";
        exit(1);
    }

    // fork black BEFORE parent closes anything
    pid_t pid2 = fork();
    if(pid2 == 0){
        close(white_read[0]);
        close(white_read[1]);
        close(white_write[0]);
        close(white_write[1]);
        close(black_read[1]);
        close(black_write[0]);

        dup2(black_read[0], STDIN_FILENO);
        dup2(black_write[1], STDOUT_FILENO);

        close(black_read[0]);
        close(black_write[1]);

        const char *args[] = {"black", NULL};
        execv("./black", const_cast<char* const*>(args));
        std::cerr << "execv failed\n";
        exit(1);
    }

    // NOW parent closes unused ends after both children forked
    close(white_read[0]);
    close(white_write[1]);
    close(black_read[0]);
    close(black_write[1]);

    // controller game loop
    char board[SIZE][SIZE];
    setup_board(board);
    int curr_player = 1;
    int steps = 20;

    bool end = false;

    while(steps){

        int r1, r2, c1, c2;
        char move[16] = {0};
        if(curr_player == 1){
            cerr << "\nWHITE's move "<<endl;
            write(white_read[1], board, 64);
            cerr << "Reading the move"<<endl;
            read(white_write[0], move, 16);
            
            parse_move(move, r1, c1, r2, c2);
            // cerr << "Move was from (" << r1 << ", " << c1 <<")  to (" << r2 << ", " << c2 <<")." <<endl;
            
            if (!is_valid_move(board, move, curr_player)){
                cerr << "Invalid Move. Submit again\n"<<endl;
                continue;
            }

            // applying the move
            apply_move(board, r1, c1, r2, c2, end);

            if (end){
                cerr << "WHITE WINS\n" <<endl;
                break;
            }


            

        } else {

            cerr << "\nBLACK's move "<<endl;

            write(black_read[1], board, 64);
            cerr << "Reading the move"<<endl;
            read(black_write[0], move, 16);

            parse_move(move, r1, c1, r2, c2);

            if (!is_valid_move(board, move, curr_player)){
                cerr << "Invalid Move. Submit again\n"<<endl;
                continue;
            }

            // applying the move
            apply_move(board, r1, c1, r2, c2, end);

            if (end){
                cerr << "BLACK WINS\n" <<endl;
                
                break;
            }

            // cerr << "Move was from (" << r1 << ", " << c1 <<")  to (" << r2 << ", " << c2 <<")." <<endl;

        }
        curr_player = curr_player == 1 ? 2 : 1;
        steps--;
    }

   if (end == false)
        cerr << "---TIE GAME---" << endl;

    close(white_read[1]);
    close(white_write[0]);
    close(black_read[1]);
    close(black_write[0]);

    wait(NULL);
    wait(NULL);

    return 0;
}