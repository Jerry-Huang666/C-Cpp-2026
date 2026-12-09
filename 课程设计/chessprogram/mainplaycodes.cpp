#include <iostream>
#include <graphics.h>
#include <cmath>
#include <vector>

#include "global.h"
using namespace std;
extern int board[BOARD_SIZE][BOARD_SIZE];
extern int score[BOARD_SIZE][BOARD_SIZE];
//控制玩家落子的函数
void play(bool *player,int *row,int *col,bool mode) {  //双人模式mode=false,ai模式mode==true
    bool ifhadplay=false;
    int x,y;
    ExMessage msg1={0};
    while (!ifhadplay) {
        if (peekmessage(&msg1,EX_MOUSE)) {
            switch (msg1.message) {
                case WM_LBUTTONDOWN: {
                    if (msg1.x>305&&msg1.x<895&&msg1.y>55&&msg1.y<645) {
                        x=(msg1.x-320)/40;
                        y=(msg1.y-70)/40;
                        if (abs((msg1.x-320)%40)>20) {
                            x++;
                        }
                        if (abs((msg1.y-70)%40)>20) {
                            y++;
                        }
                        if (board[x][y]==0) {    //不能下在重复的位置
                            ifhadplay=true;
                            *row=x;
                            *col=y;
                            if (*player==false) {
                                board[x][y]=1;    //注意：二维数组的行列和xy坐标其实需要反转一下，但这里由于显示的地方就这么写了那就将错就错了
                            }if (*player==true) {
                                board[x][y]=2;
                            }
                           if (mode==true) {
                               changestring(*row,*col);
                           }
                        }
                    }
                    break;
                }
            }
        }
    }
}
void twoplayersmode(bool *player,int *r,int *c) {
    showboard();
    while (checkfull()==0) {
        play(player,r,c,false);
        showboard();
        if (checkwin(*r,*c,*player)==1) {
            cleardevice();
            RECT k={450,300,750,400};
            drawtext(_T("黑棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            break;
        }if (checkwin(*r,*c,*player)==2) {
            cleardevice();
            RECT k={450,300,750,400};
            drawtext(_T("白棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            break;
        }
        (*player)=!(*player);

    }
    if (checkfull()==1){
        cleardevice();
        RECT k={520,300,680,400};
        drawtext(_T("平局！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
}
void AIeasymode(int *r,int *c){
    cleardevice();
    createstring();
    int direction[4][2]={{1,0},{0,1},{1,1},{-1,1}};
    outtextxy(480,100,_T("请选择先后手："));
    fillroundrect(450,300,750,370,10,10);
    fillroundrect(450,500,750,570,10,10);
    RECT r1={450,300,750,370};
    RECT r2={450,500,750,570};
    drawtext(_T("先手（黑棋）"),&r1,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawtext(_T("后手（白棋）"),&r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    bool ifhadchosen=false;
    ExMessage msg3={0};
    while (ifhadchosen==false) {
        if (peekmessage(&msg3,EX_MOUSE)) {
            switch (msg3.message) {
                case WM_LBUTTONDOWN:{
                    showboard();
                    if ((msg3.x>500)&&(msg3.x<700)&&(msg3.y>300)&&(msg3.y<370)) {
                        bool pl=false;
                        bool visited[BOARD_SIZE][BOARD_SIZE];
                        ifhadchosen=true;
                        while (checkfull()==0) {
                            memset(visited,0,sizeof(visited));
                            play(&pl,r,c,true);
                            showboard();
                            if (checkwin(*r,*c,false)==1) {
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("黑棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }
                            //AI下棋部分
                             for (int i=0;i<BOARD_SIZE;i++) {   //扫描每一个有棋子的位置，只在距有棋子的位置距离小于等于2的位置做评分，以减少计算量
                                 for (int j=0;j<BOARD_SIZE;j++) {
                                     if (board[i][j]!=0) {
                                         for (int a=0;a<2;a++) {
                                             for (int m=0;m<4;m++) {
                                                 if (i+(a+1)*direction[m][0]<BOARD_SIZE&&j+(a+1)*direction[m][1]<BOARD_SIZE&&i+(a+1)*direction[m][0]>=0&&board[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==0&&visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==false) {
                                                     score[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],true);
                                                     score[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]+=1.2*evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],false);
                                                     visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=true;
                                                 }
                                                 if (i-(a+1)*direction[m][0]<BOARD_SIZE&&j-(a+1)*direction[m][1]>=0&&i-(a+1)*direction[m][0]>=0&&board[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==0&&visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==false) {
                                                     score[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],true);
                                                     score[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]+=1.2*evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],false);
                                                     visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=true;
                                                 }
                                             }
                                         }
                                     }
                                 }
                             }
                             int max=0,maxx=-1,maxy=-1;
                             for (int i=0;i<BOARD_SIZE;i++) {
                                 for (int j=0;j<BOARD_SIZE;j++) {
                                     if (score[i][j]>max) {      //找到评分最高的位置下
                                         max=score[i][j];
                                         maxx=i;
                                         maxy=j;
                                     }
                                 }
                             }
                             if (maxx==-1) {      //如果没有评分（前几步时，就往中间下，如果中间被下了，就在靠中间位置随机下一颗）
                                 if (board[BOARD_SIZE/2][BOARD_SIZE/2]==0) {
                                     maxx=BOARD_SIZE/2;
                                     maxy=BOARD_SIZE/2;
                                 }else {
                                     do {
                                         maxx = rand() % BOARD_SIZE;
                                         maxy = rand() % BOARD_SIZE;
                                     } while (board[maxx][maxy] != 0);
                                 }
                             }
                             *r=maxx;
                             *c=maxy;
                            board[*r][*c]=2;
                            changestring(*r,*c);
                            memset(score, 0, sizeof(score));
                            showboard();
                            if (checkwin(*r,*c,true)==2) {
                                Sleep(100);
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("白棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }


                        }
                        if (checkfull()==1){
                            cleardevice();
                            RECT k={520,300,680,400};
                            drawtext(_T("平局！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                        }
                    }
                    else if ((msg3.x>500)&&(msg3.x<700)&&(msg3.y>500)&&(msg3.y<570)) {
                        //选白棋部分
                        bool pl=true;
                        bool visited[BOARD_SIZE][BOARD_SIZE]={false};
                        while (checkfull()==0) {
                            memset(visited,0,sizeof(visited));          //每一个回合后要把visit重置为零
                            for (int i=0;i<BOARD_SIZE;i++) {   //扫描每一个有棋子的位置，只在距有棋子的位置距离小于等于2的位置做评分，以减少计算量
                                for (int j=0;j<BOARD_SIZE;j++) {
                                    if (board[i][j]!=0) {
                                        for (int a=0;a<2;a++) {
                                            for (int m=0;m<4;m++) {
                                                if (i+(a+1)*direction[m][0]<BOARD_SIZE&&j+(a+1)*direction[m][1]<BOARD_SIZE&&i+(a+1)*direction[m][0]>=0&&board[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==0&&visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]==false) {
                                                    score[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],false);
                                                    score[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]+=1.2*evaluate(i+(a+1)*direction[m][0],j+(a+1)*direction[m][1],true);
                                                    visited[i+(a+1)*direction[m][0]][j+(a+1)*direction[m][1]]=true;
                                                }
                                                if (i-(a+1)*direction[m][0]<BOARD_SIZE&&j-(a+1)*direction[m][1]>=0&&i-(a+1)*direction[m][0]>=0&&board[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==0&&visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]==false) {
                                                    score[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],false);
                                                    score[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]+=1.2*evaluate(i-(a+1)*direction[m][0],j-(a+1)*direction[m][1],true);
                                                    visited[i-(a+1)*direction[m][0]][j-(a+1)*direction[m][1]]=true;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            int max=0,maxx=-1,maxy=-1;
                            for (int i=0;i<BOARD_SIZE;i++) {
                                for (int j=0;j<BOARD_SIZE;j++) {
                                    if (score[i][j]>max) {
                                        max=score[i][j];
                                        maxx=i;
                                        maxy=j;
                                    }
                                }
                            }
                            if (maxx==-1) {
                                if (board[BOARD_SIZE/2][BOARD_SIZE/2]==0) {
                                    maxx=BOARD_SIZE/2;
                                    maxy=BOARD_SIZE/2;
                                }else {
                                    do {
                                        maxx = rand() % BOARD_SIZE;
                                        maxy = rand() % BOARD_SIZE;
                                    } while (board[maxx][maxy] != 0);
                                }
                            }
                            *r=maxx;
                            *c=maxy;
                            board[*r][*c]=1;
                            changestring(*r,*c);
                            memset(score, 0, sizeof(score));    //每一回合后要把score重置为零，每一回合重新评估，互不干扰
                            showboard();
                            if (checkwin(*r,*c,false)==1) {
                                Sleep(100);
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("黑棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }
                            play(&pl,r,c,true);
                            showboard();
                            if (checkwin(*r,*c,true)==2) {
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("白棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }

                        }
                        if (checkfull()==1){
                            cleardevice();
                            RECT k={520,300,680,400};
                            drawtext(_T("平局！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                        }
                    }
                    break;
                }
            }
        }
    }
}
void AImidmode(int *r,int *c,int depth) {
    cleardevice();
    createstring();
    outtextxy(480,100,_T("请选择先后手："));
    fillroundrect(450,300,750,370,10,10);
    fillroundrect(450,500,750,570,10,10);
    RECT r1={450,300,750,370};
    RECT r2={450,500,750,570};
    drawtext(_T("先手（黑棋）"),&r1,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawtext(_T("后手（白棋）"),&r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    bool ifhadchosen=false;
    ExMessage msg3={0};
    while (ifhadchosen==false) {
        if (peekmessage(&msg3,EX_MOUSE)) {
            switch (msg3.message) {
                case WM_LBUTTONDOWN: {
                    showboard();
                    if ((msg3.x>500)&&(msg3.x<700)&&(msg3.y>300)&&(msg3.y<370)) {
                        bool pl=false;
                        ifhadchosen=true;
                        while (checkfull()==0) {
                            play(&pl,r,c,true);
                            showboard();
                            if (checkwin(*r,*c,false)==1) {
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("黑棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }
                            //AI下棋部分
                            vector<position> p=candidatepos(true);
                            int maxscore=-99999;
                            position maxpos;
                            for (int i=0;i<p.size();i++) {
                                makemove(p[i],true);
                                int score=minimax(depth,-999999,999999,false,false);
                                cancelmove(p[i]);
                                if (score>maxscore) {
                                    maxscore=score;
                                    maxpos=p[i];
                                }
                            }makemove(maxpos,true);
                            showboard();
                            if (checkwin(maxpos.row,maxpos.col,true)==2) {
                                Sleep(100);
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("白棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }
                        }if (checkfull()==1){
                            cleardevice();
                            RECT k={520,300,680,400};
                            drawtext(_T("平局！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                        }
                    }
                    else if ((msg3.x>500)&&(msg3.x<700)&&(msg3.y>500)&&(msg3.y<570)) {
                        bool pl=true;
                        int turn=0;//当AI执黑时记录轮数，第一轮随机落子（candidatepos函数至少棋盘上要有一颗子才能起作用）
                        while (checkfull()==0) {
                            if (turn==0) {
                                *r=6+rand()%5;
                                *c=6+rand()%5;
                                row[*r][*c]='1';
                                col[*c][*r]='1';
                                youxiehang[BOARD_SIZE-1+r-c][min(*c,*r)]='1';
                                zuoxiehang[*r+*c][min(*r, BOARD_SIZE - 1 - *c)]='1';
                                board[*r][*c]=1;
                                turn++;
                                showboard();
                            }else {
                                vector<position> p=candidatepos(false);
                                int maxscore=-99999;
                                position maxpos;
                                for (int i=0;i<p.size();i++) {
                                    makemove(p[i],false);
                                    int score=minimax(depth,-999999,999999,false,true);
                                    cancelmove(p[i]);
                                    if (score>maxscore) {
                                        maxscore=score;
                                        maxpos=p[i];
                                    }
                                }makemove(maxpos,false);
                                showboard();
                                if (checkwin(maxpos.row,maxpos.col,false)==1) {
                                    Sleep(100);
                                    cleardevice();
                                    RECT k={450,300,750,400};
                                    drawtext(_T("黑棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                    break;
                                }
                            }
                            play(&pl,r,c,true);
                            showboard();
                            if (checkwin(*r,*c,true)==2) {
                                cleardevice();
                                RECT k={450,300,750,400};
                                drawtext(_T("白棋胜利！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                                break;
                            }
                        }
                        if (checkfull()==1){
                            cleardevice();
                            RECT k={520,300,680,400};
                            drawtext(_T("平局！"),&k,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                        }
                    }break;
                }
            }
        }
    }
}
void AImastermode(int *r,int *c) {
    AImidmode(r,c,4);
}