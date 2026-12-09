#include <iostream>
#include <graphics.h>
#include <cmath>
#include <vector>
#include <algorithm>
#include "global.h"
using namespace std;
extern int board[BOARD_SIZE][BOARD_SIZE];
//选择候选点，只在得分最高的前几个位置进一步搜索
vector<position> candidatepos(bool player) {    //返回值为动态vector，vector中存的是position类型
    int direction[4][2]={{1,0},{0,1},{1,1},{-1,1}};
    vector<position> candidate;
    bool visited[BOARD_SIZE][BOARD_SIZE]={false};     //用于避免重复遍历已经评估过的位点
    if (player==true){
    for (int i=0;i<BOARD_SIZE;i++) {   //扫描每一个有棋子的位置，只在距有棋子的位置距离小于等于2的位置做评分，以减少计算量
        for (int j=0;j<BOARD_SIZE;j++) {
            if (board[i][j]!=0) {
                for (int a=0;a<2;a++) {
                    for (int m=0;m<4;m++) {
                        if (i+(a+1)*direction[m][0]<BOARD_SIZE&&j+(a+1)*direction[m][1]<BOARD_SIZE&&i+(a+1)*direction[m][0]>=0&&board[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==0&&visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==false) {
                            position p;
                            p.row=i+(a+1)*direction[m][0];
                            p.col=j+(a+1)*direction[m][1];
                            p.score=evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],true);
                            p.score+=1.2*evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],false);  //防守分值*1.2，防守大于进攻
                            candidate.push_back(p);
                            visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=true;
                        }
                        if (i-(a+1)*direction[m][0]<BOARD_SIZE&&j-(a+1)*direction[m][1]>=0&&i-(a+1)*direction[m][0]>=0&&board[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==0&&visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==false) {
                            position p;
                            p.row=i-(a+1)*direction[m][0];
                            p.col=j-(a+1)*direction[m][1];
                            p.score=evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],true);
                            p.score+=1.2*evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],false);
                            candidate.push_back(p);
                            visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=true;
                        }
                    }
                }
            }
        }
    }
}else {
    for (int i=0;i<BOARD_SIZE;i++) {   //扫描每一个有棋子的位置，只在距有棋子的位置距离小于等于2的位置做评分，以减少计算量
        for (int j=0;j<BOARD_SIZE;j++) {
            if (board[i][j]!=0) {
                for (int a=0;a<2;a++) {
                    for (int m=0;m<4;m++) {
                        if (i+(a+1)*direction[m][0]<BOARD_SIZE&&j+(a+1)*direction[m][1]<BOARD_SIZE&&i+(a+1)*direction[m][0]>=0&&board[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==0&&visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==false) {
                            position p;
                            p.row=i+(a+1)*direction[m][0];
                            p.col=j+(a+1)*direction[m][1];
                            p.score=evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],false);
                            p.score+=1.2*evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],true);
                            candidate.push_back(p);      //把坐标及分数存入candidate
                            visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=true;
                        }
                        if (i-(a+1)*direction[m][0]<BOARD_SIZE&&j-(a+1)*direction[m][1]>=0&&i-(a+1)*direction[m][0]>=0&&board[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==0&&visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==false) {
                            position p;
                            p.row=i-(a+1)*direction[m][0];
                            p.col=j-(a+1)*direction[m][1];
                            p.score=evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],false);
                            p.score+=1.2*evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],true);
                            candidate.push_back(p);
                            visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=true;
                        }
                    }
                }
            }
        }
    }
}
    sort(candidate.begin(),candidate.end(),[](const position& a,const position& b){   //对candidate根据分数进行降序排列,这样alphabeta剪枝才能有效
        if (a.score!=b.score) {
            return a.score>b.score;
        }
        return a.row<b.row;
    });
    vector<position> nextcandidate;
    int limit=min((int)candidate.size(),5);    //最终return的候选点个数
    for (int i=0;i<limit;i++) {
        nextcandidate.push_back(candidate[i]);
    }
    return nextcandidate;
}
void makemove(position pos,bool player) {   //在AI思考的位置推演落子
    if (player==true) {
        int a=2;
        board[pos.row][pos.col]=a;
        char m=a+'0';
        int r=pos.row,c=pos.col;
        row[r][c]=m;
        col[c][r]=m;
        youxiehang[BOARD_SIZE-1+r-c][min(c,r)]=m;
        zuoxiehang[r+c][min(r, BOARD_SIZE - 1 - c)]=m;
    }else {
        int a=1;
        board[pos.row][pos.col]=a;
        char m=a+'0';
        int r=pos.row,c=pos.col;
        row[r][c]=m;
        col[c][r]=m;
        youxiehang[BOARD_SIZE-1+r-c][min(c,r)]=m;
        zuoxiehang[r+c][min(r, BOARD_SIZE - 1 - c)]=m;
    }
}
void cancelmove(position pos) {   //撤销AI思考过程中推演下的棋子
    board[pos.row][pos.col]=0;
    char m='0';
    int r=pos.row,c=pos.col;
    row[r][c]=m;
    col[c][r]=m;
    youxiehang[BOARD_SIZE-1+r-c][min(c,r)]=m;
    zuoxiehang[r+c][min(r, BOARD_SIZE - 1 - c)]=m;
}
int minimax(int depth,int alpha,int beta,bool ifmax,bool player) {//alpha:取max的层的当前最高得分，beta:min层目前找到的最低分
    if (depth==0) {
        return evaluateboard(!player);
    }
    if (ifmax==true) {
        vector<position> p=candidatepos(player);
        int maxscore=-99999;
        for (int i=0;i<p.size();i++) {
            makemove(p[i],player);

            int score=minimax(depth-1,alpha,beta,!ifmax,!player);  //递归！
            cancelmove(p[i]);
            maxscore=max(maxscore,score);  //存叶子节点中最大的分数，最后要返回到上一节点
            alpha=max(alpha,maxscore);  //更新alpha
            if (alpha>=beta) {  //这一层现有的alpha已经比上一层的beta大，则后续叶子节点已经没有必要搜索了
                break;
            }
        }return maxscore;
    }else {
        vector<position> p=candidatepos(player);
        int minscore=99999;
        for (int i=0;i<p.size();i++) {
            makemove(p[i],player);
            int score=minimax(depth-1,alpha,beta,!ifmax,!player);
            cancelmove(p[i]);
            minscore=min(minscore,score);
            beta=min(minscore,beta);
            if (beta<=alpha) {
                break;
            }
        }return minscore;
    }
}