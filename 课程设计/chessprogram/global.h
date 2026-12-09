//
// Created by 16855 on 2026/11/11.
//

#ifndef CCPP2026_GLOBAL_H
#define CCPP2026_GLOBAL_H
#include <string>
#include <vector>
#define BOARD_SIZE 15
extern int board[15][15];
extern std::string row[BOARD_SIZE];//存放按横行扫描出的字符串
extern std::string col[BOARD_SIZE];//存放列
extern std::string youxiehang[2*BOARD_SIZE-1];
extern std::string zuoxiehang[2*BOARD_SIZE-1];
void twoplayersmode(bool *player,int *r,int *c);
void AIeasymode(int *r,int *c);
void AImidmode(int *r,int *c,int depth);
void AImastermode(int *r,int *c);
void showboard();
int checkfull();
int checkwin(int row,int col,bool player);
void play(bool *player,int *row,int *col,bool mode);
void createstring();
void changestring(int r,int c);
int evaluate(int r,int c,bool player);
int evaluateboard(bool player);
struct typescore {
    std::string stype;
    int score;
};
struct position {
    int row;
    int col;
    int score;
};
int calculateLineScore(std::string line, typescore ts[], int ruleCount, char myPiece);
void makemove(position pos,bool player) ;
void cancelmove(position pos);

std::vector<position> candidatepos(bool player);
int minimax(int depth,int alpha,int beta,bool ifmax,bool player);

std::pair<int, int> getMCTSMove(bool player, int max_iterations=5000);
bool findFirstEmpty(int& r, int& c);
#endif //CCPP2026_GLOBAL_H
