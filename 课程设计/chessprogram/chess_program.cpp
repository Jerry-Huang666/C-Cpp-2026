#include <conio.h>
#include <stdbool.h>
#include <windows.h>
#include <graphics.h>
#include <iostream>
#include "global.h"
using namespace std;
int num=BOARD_SIZE;
int board[BOARD_SIZE][BOARD_SIZE]={0};
void pause(){   //click any button to continue(<conio.h>)
    _getch();
}
void gotoxy(short a,short b){    //移动光标
    HANDLE hconsole=GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X=a;
    pos.Y=b;
    SetConsoleCursorPosition(hconsole,pos);
}
void showboard() {     //显示（更新）棋盘状态
    cleardevice();
    setfillcolor(RGB(242,172,121));
    fillrectangle(305,55,895,645);
    setlinecolor(BLACK);
    setlinestyle(PS_SOLID,2);
    rectangle(320,70,880,630);
    float dis=560/(num-1);
    setlinestyle(PS_SOLID,1);
    for (int i=0;i<num;i++) {
        line(320,70+i*dis,880,70+i*dis);
        line(320+i*dis,70,320+i*dis,630);
    }
    for(int i=0;i<num;i++) {
        for (int j=0;j<num;j++) {
            switch (board[i][j]) {
                case 1:      //黑棋
                    setfillcolor(BLACK);
                    solidcircle(320+i*dis,70+j*dis,15);
                    break;
                case 2:
                    setfillcolor(WHITE);
                    solidcircle(320+i*dis,70+j*dis,15);
                    break;
            }
        }
    }
}

int checkfull() {      //查看棋盘是否被下满了（平局）
    for (int i=0;i<num;i++) {
        for (int j=0;j<num;j++) {
            if (board[i][j]==0) {
                return 0;
            }
        }
    }
    return 1;
}
int checkwin(int row,int col,bool player){  //查看是否有一方获胜了（五子连线）
    int direction[4][2]={{1,0},{0,1},{1,1},{-1,1}};
    int pl=0,count=1;
    if (player==0) {
        pl=1;
    }else pl=2;
    for (int i=0;i<4;i++) {
        count=1;
        int r=row,c=col;
        while ((r+direction[i][0]<num)&&(r+direction[i][0]>=0)&&(c+direction[i][1]<num)) {
           if (board[r+direction[i][0]][c+direction[i][1]]==pl) {
               r+=direction[i][0];
               c+=direction[i][1];
           }else break;
        }
        while ((r-direction[i][0]>=0)&&(r-direction[i][0]<num)&&(c-direction[i][1]>=0)){
            if (board[r-direction[i][0]][c-direction[i][1]]==pl) {
                count++;
                r-=direction[i][0];
                c-=direction[i][1];
            }else break;
        }
        if (count>=5&&player==0) {
            return 1;
        }
        if (count>=5&&player==1) {
            return 2;
        }
    }
    return 0;
}
int main()
{   initgraph(1200,700);    //开始界面
    setbkcolor(RGB(242,172,121));
    cleardevice();
    settextstyle(40,20,_T("仿宋"));
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);
    ExMessage msg={0};
    outtextxy(420,100,_T("欢迎来到五子棋游戏！"));
    outtextxy(340,150,_T("请用鼠标点击您想开启的模式"));
    RECT r1={520,350,680,400};
    RECT r2={400,430,800,500};
    RECT r3={400,520,800,590};
    RECT r4={400,610,800,680};
    setfillcolor(LIGHTBLUE);
    fillroundrect(500,340,700,410,10,10);
    fillroundrect(400,430,800,500,10,10);
    fillroundrect(400,520,800,590,10,10);
    fillroundrect(400,610,800,680,10,10);
    drawtext(_T("双人对战"),&r1,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawtext(_T("人机对战——简单"),&r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawtext(_T("人机对战——中等"),&r3,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawtext(_T("人机对战——困难"),&r4,DT_CENTER|DT_VCENTER|DT_SINGLELINE);

    bool ifplay=true; //开始游戏的主循环
    bool player=false;//执黑设为0，执白设为1
    int r=0,c=0;//记录当前下的位置
    while (ifplay) {
        if (peekmessage(&msg,EX_MOUSE)) {
            switch (msg.message) {
                case WM_LBUTTONDOWN: {
                    if ((msg.x>500)&&(msg.x<700)&&(msg.y>340)&&(msg.y<410)) {
                        twoplayersmode(&player,&r,&c);
                    }
                    else if ((msg.x>400)&&(msg.x<800)&&(msg.y>430)&&(msg.y<500)) {
                        AIeasymode(&r,&c);
                    }
                    else if ((msg.x>400)&&(msg.x<800)&&(msg.y>520)&&(msg.y<590)) {
                        AImidmode(&r,&c,2);
                    }
                    else if ((msg.x>400)&&(msg.x<800)&&(msg.y>610)&&(msg.y<680)) {
                        AImastermode(&r,&c);
                    }
                    break;
                }
            }
        }

    }



    _getch();
    closegraph();
}
