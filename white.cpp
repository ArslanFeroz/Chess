#include <unistd.h>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <fcntl.h>
#include <cstring>

using namespace std;
#define SIZE 8

int main(){
    char board[SIZE][SIZE];
    int tty = open("/dev/tty", O_RDWR);
    while(1){
        int n = read(STDIN_FILENO, board, SIZE * SIZE);

        if(n == 0) return 0;

        // print column headers
    std::cerr << "  A B C D E F G H\n";

    for(int i = 0; i < SIZE; i++){
        
        std::cerr << (8 - i) << " ";

        for(int j = 0; j < SIZE; j++){
             char p = board[i][j];

            if(isupper(p)){
                // black pieces - print in red
                std::cerr << "\033[31m" << p << "\033[0m" << " ";
            }
            else if(islower(p)){
                // white pieces - print in green
                std::cerr << "\033[32m" << p << "\033[0m" << " ";
            }
            else{
                // empty square
                std::cerr << "\033[33m" << p << "\033[0m" << " ";
            }

        }
        std::cerr << "\n";


    }

        char move[16];
        char prmt[] = "Enter your move : ";
        write(tty, prmt, strlen(prmt));
        // reading the move form the user
        read(tty, move, sizeof(move));
        
        write(STDOUT_FILENO, move, 16);
    }

    return 0;
}


/*
int tty = open("/dev/tty", O_RDWR);
const char* str = "Enter Y coord : ";
        write(tty, str, strlen(str));

        char input[16];
        int bytes = read(tty, input, sizeof(input));
        input[bytes] = '\0';
        int y = atoi(input);

*/