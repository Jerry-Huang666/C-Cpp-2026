#include <iostream>
#include <cmath>

#include "global.h"
using namespace std;
extern int board[BOARD_SIZE][BOARD_SIZE];   //棋盘
int score[BOARD_SIZE][BOARD_SIZE]={0};     //储存下在每个位置的评分

typescore ts1[20]={                 //棋形评分表
    {"11111",100000},
{"011110",10000},
{"211110",5000},
{"011112",5000},
{"0110110",3000},
{"10111",3000},
{"11101",3000},
{"01110",2000},
{"11011",500},
{"211112",100},
{"2110112",100},
    {"0110",100},
{"1101",100},
{"1011",100},
{"111",100},
     {"21112",10},
{"11",10},
    {"2112",0}
};
typescore ts2[20] = {
    {"22222", 100000},
    {"022220", 10000},
{"122220", 5000},
{"022221", 5000},
    {"0220220", 3000},
    {"20222", 3000},
    {"22202", 3000},
    {"02220", 2000},

    {"22022", 500},
    {"1220221", 100},
    {"122221", 100},
    {"0220", 100},
    {"2202", 100},
    {"2022", 100},
    {"222", 100},
    {"12221", 10},
    {"22", 10},
    {"1221", 0}
};
string row[BOARD_SIZE];                 //按行/列/主对角线/副对角线分别扫描出的棋路字符串，用于匹配
string col[BOARD_SIZE];//存放列
string youxiehang[2*BOARD_SIZE-1];
string zuoxiehang[2*BOARD_SIZE-1];
void createstring() {   //创建数组对应的字符串
    for (int i=0;i<BOARD_SIZE;i++) {
        row[i]=string(BOARD_SIZE,'0');
        col[i]=string(BOARD_SIZE,'0');
        youxiehang[i]=string(i+1,'0');
        youxiehang[2*BOARD_SIZE-2-i]=string(i+1,'0');
        zuoxiehang[i]=string(i+1,'0');
        zuoxiehang[2*BOARD_SIZE-2-i]=string(i+1,'0');
    }
}
void changestring(int r,int c) {   //将当前下的位置导入字符串
    char m=board[r][c]+'0';
    row[r][c]=m;
    col[c][r]=m;
    youxiehang[BOARD_SIZE-1+r-c][min(c,r)]=m;
    zuoxiehang[r+c][min(r, BOARD_SIZE - 1 - c)]=m;
}
int calculateLineScore(string line, typescore ts[], int ruleCount, char myPiece) {  //计算一个字符串的得分
    int score = 0;
    for (int j = 0; j < ruleCount; j++) {   //rulecount记录匹配棋形的总条目数
        int pos = 0;
        int found_pos = line.find(ts[j].stype, pos);
        while (found_pos != string::npos) {
            score += ts[j].score;
            for (int k = 0; k < ts[j].stype.length(); k++) {
                if (line[found_pos + k] == myPiece) {   //mypiece存对应在字符串中的存储样式，用于匹配
                    line[found_pos + k] = '#';         //破坏棋形，避免重复计算
                }
            }
            pos = found_pos + ts[j].stype.size();   //可能会有一条棋路上出现多个相同棋形
            found_pos = line.find(ts[j].stype, pos);
        }
    }
    return score;
}
int evaluate(int r, int c, bool player) {    //计算下在某位置处的得分
    int blackscore = 0;
    int whitescore = 0;
    char m = (player == false) ? '1' : '2';

    // 模拟落子
    row[r][c] = m;
    col[c][r] = m;
    youxiehang[r - c + BOARD_SIZE - 1][min(c, r)] = m;
    zuoxiehang[r + c][min(r,BOARD_SIZE-1-c)] = m;
    int ruleCount = 17;

    for (int i = 0; i < BOARD_SIZE; i++) {
        blackscore += calculateLineScore(row[i], ts1, ruleCount, '1');
        blackscore += calculateLineScore(col[i], ts1, ruleCount, '1');
        whitescore += calculateLineScore(row[i], ts2, ruleCount, '2');
        whitescore += calculateLineScore(col[i], ts2, ruleCount, '2');
    }

    for (int i = 0; i < (2 * BOARD_SIZE - 1); i++) {
        blackscore += calculateLineScore(youxiehang[i], ts1, ruleCount, '1');
        blackscore += calculateLineScore(zuoxiehang[i], ts1, ruleCount, '1');
        whitescore += calculateLineScore(youxiehang[i], ts2, ruleCount, '2');
        whitescore += calculateLineScore(zuoxiehang[i], ts2, ruleCount, '2');
    }

    // 撤销模拟落子
    char n = '0';
    row[r][c] = n;
    col[c][r] = n;
    youxiehang[r - c + BOARD_SIZE - 1][min(c, r)] = n;
    zuoxiehang[r + c][min(r,BOARD_SIZE-1-c)] = n;

    if (player == false) {
        return blackscore;
    } else {
        return whitescore;
    }
}
int evaluateboard(bool player) {
    int blackscore=0,whitescore=0;
    int ruleCount=17;
    for (int i = 0; i < BOARD_SIZE; i++) {
        blackscore += calculateLineScore(row[i], ts1, ruleCount, '1');
        blackscore += calculateLineScore(col[i], ts1, ruleCount, '1');
        whitescore += calculateLineScore(row[i], ts2, ruleCount, '2');
        whitescore += calculateLineScore(col[i], ts2, ruleCount, '2');
    }

    for (int i = 0; i < (2 * BOARD_SIZE - 1); i++) {
        blackscore += calculateLineScore(youxiehang[i], ts1, ruleCount, '1');
        blackscore += calculateLineScore(zuoxiehang[i], ts1, ruleCount, '1');
        whitescore += calculateLineScore(youxiehang[i], ts2, ruleCount, '2');
        whitescore += calculateLineScore(zuoxiehang[i], ts2, ruleCount, '2');
    }
    if (player==false) {
        return blackscore-1.2*whitescore;
    }else {
        return whitescore-1.2*blackscore;
    }
}