#include <iostream>
#include <iomanip>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include <string>
#include <random>
#include <cwchar>
#include <ctime>
using namespace std;

// 宣告各種函式
void SetColor(int color = 7); // 設定文字顏色
void Gamestartanimation();    // 遊戲開始動畫
void show_frame(char dot[][7]); // 顯示遊戲框架
void initialize(char dot[][7]); // 初始化棋盤
void dot_set(char arrow[7], char dot[][7], bool, bool); // 放置棋子並判斷勝負
void refresh(char arrow[7]); // 重設箭頭
void player1turn(char arrow[7], char dot[][7]); // 玩家1回合
void player2turn(char arrow[7], char dot[][7]); // 玩家2回合或機器人回合
void fullcheck(char dot[][7], char arrow[7]); // 檢查某一行是否已滿
void fullline(char dot[][7], char arrow[7]); // 檢查所有行是否已滿
void END(bool, bool); // 結束遊戲
void gotoxy(int xpos, int ypos); // 移動游標位置
void tie(); // 平手處理
void showMsg(); // 顯示訊息（未實作）
bool changeplayer = false; // 是否換玩家
bool warning = false;      // 是否警告
bool robot = false;        // 是否為機器人模式
int num = 1;               // 棋子數量計數
int count = 0;             // 連線計數
int Skip[7] = {0};         // 記錄每一行是否已滿
int Gap = 0;               // 玩家1超時累積時間
int Gapk = 0;              // 玩家2超時累積時間
int timelimit = 15;        // 每回合時間限制（秒）

int main()
{
    // 初始化 Skip 陣列
    for (int i = 0; i < 7; i++)
    {
        Skip[i] = 0;
    }
    system("color 0E"); // 設定初始顏色
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO CursorInfo;
    GetConsoleCursorInfo(handle, &CursorInfo);
    CursorInfo.bVisible = false; // 隱藏游標
    SetConsoleCursorInfo(handle, &CursorInfo);

    ifstream text;
    char c, arrow[7], dot[6][7];
    string startext, nulltext, modeltext;

    Gamestartanimation(); // 顯示開始動畫
    system("color 0F");   // 設定顏色

    // 遊戲主選單迴圈
    while (1)
    {
        if (kbhit()) // 檢查是否有按鍵輸入
            break;
        text.open("Game_start.txt"); // 讀取開始畫面文字檔
        cout << endl << endl << endl;
        while (!text.eof())
        {
            getline(text, startext); // 逐行讀取並顯示
            cout << "  " << startext << endl;
        }
        Sleep(600);
        text.close();  // 關閉檔案
        system("cls"); // 清除畫面
        Sleep(200);
    }
    // 選擇模式迴圈
    while (1)
    {
        if (kbhit()) // 檢查是否有按鍵輸入
        {
            c = getch();
            if (c == 81 || c == 113) // Q/q：雙人模式
            {
                system("cls");
                initialize(dot); // 初始化棋盤
                robot = false;
                player1turn(arrow, dot); // 玩家1開始
            }
            else if (c == 69 || c == 101) // E/e：機器人模式
            {
                system("cls");
                initialize(dot); // 初始化棋盤
                robot = true;
                player1turn(arrow, dot); // 玩家1開始
            }
        }
        text.open("Model_choose.txt"); // 讀取模式選擇畫面
        cout << endl << endl << endl << endl << endl << endl << endl << endl << endl;
        while (!text.eof())
        {
            getline(text, modeltext); // 逐行讀取並顯示
            cout << "     " << modeltext << endl;
        }
        Sleep(600);
        text.close();  // 關閉檔案
        system("cls"); // 清除畫面
        Sleep(200);
    }
    return 0;
}

// 顯示遊戲框架及棋盤
void show_frame(char dot[][7]) // �@��:�L�X�C�������ѽL�H�θԲӸ��
{
    int i, j, time = 1;

    for (i = 1; i <= 17; i++)
    {
        if (i % 3 == 1)
        {
            cout << "   |";
            for (j = 0; j < 7; j++)
            {
                cout << "       |";
            }
            if (i == 4)
            {
                cout << "   "
                     << "|                |";
            }
            if (i == 7)
            {
                cout << "   "
                     << "|                |";
            }
            if (i == 10)
            {
                cout << "   "
                     << "\\----------------/";
            }
            cout << endl;
        }
        else if (i % 3 == 2)
        {
            cout << "  " << time << "|"; // �C��
            for (j = 0; j < 7; j++)
            {
                // cout << "   " << dot[(i - 2) / 3][j] << "   |"; // �Nchar array��i�Ů椤

                cout << "  ";
                if (dot[(i - 2) / 3][j] == 'X')
                    SetColor(170);
                else if (dot[(i - 2) / 3][j] == 'O')
                    SetColor(187);
                else if (dot[(i - 2) / 3][j] == 'A')
                    SetColor(204);
                cout << "   ";
                SetColor();
                cout << "  |";
            }
            if (i == 8)
            {
                cout << "   "
                     << "|                |";
            }
            if (i == 5)
            {
                cout << "   "
                     << "|                |";
            }
            if (i == 2)
            {
                cout << "   "
                     << "/----------------\\";
            }
            time++;
            cout << endl;
        }
        else if (i % 3 == 0 && robot == false)
        {
            cout << "   |";
            for (j = 0; j < 7; j++)
            {
                cout << ".......|";
            }
            if (i == 3)
            {
                cout << "   "
                     << "| ";
                SetColor(170);
                cout << "   ";
                SetColor();
                cout << " is Player 1|";
            }
            if (i == 6)
            {
                cout << "   "
                     << "| ";
                SetColor(187);
                cout << "   ";
                SetColor();
                cout << " is Player 2|";
            }
            if (i == 9)
            {
                cout << "   "
                     << "| ";
                SetColor(204);
                cout << "   ";
                SetColor();
                cout << " is Endline |";
            }
            if (i == 12)
            {
                cout << "   "
                     << "Player 1 : A / D ";
            }
            if (i == 15)
            {
                cout << "   "
                     << "Player 2 : L / R";
            }
            cout << endl;
        }
        else if (i % 3 == 0 && robot == true)
        {
            cout << "   |";
            for (j = 0; j < 7; j++)
            {
                cout << ".......|";
            }
            if (i == 3)
            {
                cout << "   "
                     << "| ";
                SetColor(170);
                cout << "   ";
                SetColor();
                cout << " is Player  |";
            }
            if (i == 6)
            {
                cout << "   "
                     << "| ";
                SetColor(187);
                cout << "   ";
                SetColor();
                cout << " is Robot   |";
            }
            if (i == 9)
            {
                cout << "   "
                     << "| ";
                SetColor(204);
                cout << "   ";
                SetColor();
                cout << " is Endline |";
            }
            if (i == 12)
            {
                cout << "   "
                     << "Player : A / D ";
            }
            cout << endl;
        }
    }
    cout << "   ";
    for (i = 0; i < 7; i++)
    {
        cout << "|_______";
    }
    cout << "|" << endl;
    cout << "       1";
    for (i = 2; i < 8; i++)
    {
        cout << setw(8) << i; // �U�誺���
    }
    cout << endl;
    return;
}

// 初始化棋盤（全部設為空白）
void initialize(char dot[][7]) // ��l�ƹC��(�Ȧb�C�����}�Y)
{
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            dot[i][j] = ' ';
        }
    }
}

// 重設箭頭（全部設為空白）
void refresh(char arrow[7])
{ // �Q�k:�N�b�Y��s���Ů��Aassignment�b�Y�Ÿ��i�h
    for (int i = 0; i < 7; i++)
    {
        arrow[i] = ' ';
    }
}

void player1turn(char arrow[7], char dot[][7]) // ���a1���^�X
{
    vector<int> full_line1;
    fullline(dot, arrow); // �Y�ɬ���������w��
    refresh(arrow);
    gotoxy(0, 0);
    changeplayer = true;
    bool player1 = true, player2 = false, fault = false;
    int k = 0, i;
    int Ch = 0;
    char c = 33;            // �L��L�ت��A�u�O�n�׶}Space��ASCII code
    arrow[0] = 'V';         // ��l�ƽb�Y����m
    int start = time(NULL); // �i�Ӯɪ�time
    int passtime;
    if (robot == false)
    {
        cout << endl
             << "�m Round Player 1 �n" << endl
             << endl;
    }
    else
    {
        cout << endl
             << "�m Round Player �n" << endl
             << endl;
    }
    cout << setw(8) << arrow[0] << endl; // �L�X�b�Y
    show_frame(dot);                     // ��{����
    if (robot == false)
    {
        if (warning) // warning function�ʴ��O�_��観�T��s�@�u
        {
            gotoxy(0, 25);
            cout << "    Player 2 has 3 in a row !                           ";
        }
    }
    else
    {
        if (warning) // warning function�ʴ��O�_��観�T��s�@�u
        {
            gotoxy(0, 25);
            cout << "    Robot has 3 in a row !                              ";
        }
    }
    while (c != 32) // �j��A������U�ť��� (Space ascii code��32)
    {
        passtime = (time(NULL) - start) + Gap;
        if ((timelimit - passtime) >= 0)
        {
            gotoxy(38, 2);
            cout << "Remaining Time : " << timelimit - passtime << " ";
        }
        else
        {
            for (int i = 0; i < 7; i++)
            {
                if (Skip[i] == 0)
                {
                    full_line1.push_back(i);
                }
            }
            srand(time(NULL));
            k = full_line1[rand() % (full_line1.size())];
            full_line1.clear();
            Sleep(1000); // �q���H���U�Ѯɶ�
            refresh(arrow);
            system("cls");
            arrow[k] = 'V'; // ��s��NK��lassignment�X�b�Y
            if (robot == false)
            {
                cout << endl
                     << "�m Round Player 1 �n" << endl
                     << endl;
            }
            else
            {
                cout << endl
                     << "�m Round Player �n" << endl
                     << endl;
            }
            for (int i = 0; i < 7; i++)
                cout << setw(8) << arrow[i];
            cout << endl;
            show_frame(dot);
            if (num == 42)                         // �ѽL��
                tie();                             // �I�s����e���õ����C��
            dot_set(arrow, dot, player1, player2); // �U�l�çP�_�O�_�s�u�å�bool�P�_�Oplayer1���^�X
            refresh(arrow);
            gotoxy(0, 0);
            num++; // �O���U�X�Ӥl
            player2turn(arrow, dot);
        }
        if (kbhit())
        {
            c = getch(); // getch��Ƨ���L��input
            gotoxy(0, 25);
            cout << "                                          ";
            if (c != 32)
                refresh(arrow); // �]��input�u�঳AD RL space �T�ءA�ҥH���O���ʤ�V�N�O���l
            else                // �O��Space��N���}while�M��U�l�b�̤U�@�h
            {
                break;
            }
            fault = false;
            switch (c)
            {
            case 65:
            case 97: // �� �j�p�gD
                if (k != 0)
                    k--;
                else
                    k = 6; // �Ϥ�V���X�b�Y
                break;
            case 68:
            case 100: // �k  �j�p�gA
                if (k != 6)
                    k++;
                else
                    k = 0; // �Ϥ�V���X�b�Y
                break;
            default:
                fault = true; // �P�_���S�������L����
            }
            gotoxy(0, 0);
            arrow[k] = 'V'; // ��s��NK��lassignment�X�b�Y
            if (robot == false)
            {
                cout << endl
                     << "�m Round Player 1 �n" << endl
                     << endl;
            }
            else
            {
                cout << endl
                     << "�m Round Player �n" << endl
                     << endl;
            }
            for (int i = 0; i < 7; i++)
                cout << setw(8) << arrow[i];
            cout << endl;
            show_frame(dot);
            if (fault)
            {
                // �Y�S����|��bug (�|���������ݨ�U�责�ܦr)
                gotoxy(0, 25);
                cout << "    �m Please only press A / a or D / d �n";
            } /*else
             {
                 gotoxy(0,25);
                 cout << "                                          ";
             }*/
        }
    }
    if (num != 42)             // �D����
        fullcheck(dot, arrow); // �T�{�O�_���� fullcheck�|�^��changeplayer���L�ȨӨM�w�O�_�洫player
    dot_set(arrow, dot, player1, player2);
    refresh(arrow);
    gotoxy(0, 0);
    passtime = time(NULL) - start + Gap;
    if (changeplayer || passtime <= 0)
    {
        num++; // �O���U�X�Ӥl
        Gap = 0;
        player2turn(arrow, dot);
    }
    else
    {
        Gap = passtime;
        player1turn(arrow, dot);
    }
}

void player2turn(char arrow[7], char dot[][7])
{
    vector<int> full_line2;
    fullline(dot, arrow);
    char robot_arrow[7]; // ���q���b�Y���@��
    char player2_arrow[7];
    refresh(robot_arrow);
    gotoxy(0, 0);
    changeplayer = true;
    bool player2 = true, player1 = false, fault = false;
    int k = 0, Ch = 0, i;
    char c = 31;
    arrow[0] = 'T';
    int start = time(NULL);
    int passtime;
    if (robot == false)
    {
        cout << endl
             << "�m Round Player 2 �n" << endl
             << endl;
    }
    else
    {
        cout << endl
             << "�m Round Robot  �n" << endl
             << endl;
    }
    if (num % 2 == 0)
    {
        // system("cls");
        // cout<<endl<<"�m Round Player 2 �n"<<endl<<endl;
        cout << setw(8) << arrow[0] << endl;
    }
    show_frame(dot);
    if (robot == false)
    {
        if (warning)
        {
            gotoxy(0, 25);
            cout << "     Player 1 has 3 in a row !                                     ";
        }
    }
    else
    {
        if (warning)
        {
            gotoxy(0, 25);
            cout << "     Player has 3 in a row !                                      ";
        }
    }

    if (robot == false)
    {

        while (c != 32)
        {
            passtime = (time(NULL) - start) + Gapk;
            if ((timelimit - passtime) >= 0)
            {
                gotoxy(38, 2);
                cout << "Remaining Time : " << timelimit - (passtime) << " ";
            }
            else
            {
                for (int i = 0; i < 7; i++)
                {
                    if (Skip[i] == 0)
                    {
                        full_line2.push_back(i);
                    }
                }
                srand(time(NULL));
                k = full_line2[rand() % (full_line2.size())];
                full_line2.clear();
                Sleep(1000); // �q���H���U�Ѯɶ�
                refresh(arrow);
                system("cls");
                arrow[k] = 'T'; // ��s��NK��lassignment�X�b�Y
                if (robot == false)
                {
                    cout << endl
                         << "�m Round Player 2 �n" << endl
                         << endl;
                }
                else
                {
                    cout << endl
                         << "�m Round Robot  �n" << endl
                         << endl;
                }
                for (int i = 0; i < 7; i++)
                    cout << setw(8) << arrow[i];
                cout << endl;
                show_frame(dot);
                if (num == 42)
                    tie();
                dot_set(arrow, dot, player1, player2);
                refresh(arrow);
                gotoxy(0, 0);
                num++; // �O���U�X�Ӥl
                player1turn(arrow, dot);
            }
            if (kbhit())
            {
                c = getch();
                gotoxy(0, 0);
                gotoxy(0, 25);
                cout << ("                                          ");
                if (c != 32)
                    refresh(arrow);
                else
                {
                    break;
                }
                fault = false;
                switch (c)
                {
                case 75: // ����
                    if (k != 0)
                        k--;
                    else
                        k = 6;
                    break;
                case 77: // �k��
                    if (k != 6)
                        k++;
                    else
                        k = 0;
                    break;
                default:
                    fault = true;
                }
                gotoxy(0, 0);
                arrow[k] = 'V';
                cout << endl
                     << "�m Round Player 2 �n" << endl
                     << endl;
                for (int i = 0; i < 7; i++)
                {
                    player2_arrow[i] = arrow[i];
                    if (player2_arrow[i] == 'V')
                        player2_arrow[i] = 'T';
                }
                for (int i = 0; i < 7; i++)
                    cout << setw(8) << player2_arrow[i];
                cout << endl;
                show_frame(dot);
                if (fault)
                {
                    gotoxy(0, 24);
                    cout << endl
                         << "    �m Please only press Left or Right �n";
                    fault = false;
                }
            }
        }
    }
    else if (robot == true)
    {
        for (int i = 0; i < 7; i++)
        {
            if (Skip[i] == 0)
            {
                full_line2.push_back(i);
            }
        }
        srand(time(NULL));
        k = full_line2[rand() % (full_line2.size())];
        full_line2.clear();
        srand(time(NULL));
        Sleep((rand() % 1501) + 500); // �q���H���U�Ѯɶ� 1.5 ~ 2 sec
        refresh(arrow);
        system("cls");
        arrow[k] = 'V';
        cout << endl
             << "�m Round Robot �n" << endl
             << endl;
        for (int i = 0; i < 7; i++)
        {
            robot_arrow[i] = arrow[i];
            if (robot_arrow[i] == 'V')
                robot_arrow[i] = 'T';
        }
        for (int i = 0; i < 7; i++)
            cout << setw(8) << robot_arrow[i];
        cout << endl;
        show_frame(dot);
    }
    if (num != 42)
        fullcheck(dot, arrow);             // �˴��O�_����
    dot_set(arrow, dot, player1, player2); // �U�l�çP�_player2�O�_�ӥX��bool�P�_�O�_��player2���^�X
    refresh(arrow);
    gotoxy(0, 0);
    passtime = time(NULL) - start + Gapk;
    if (changeplayer || passtime <= 0)
    {
        num++;
        Gapk = 0;
        player1turn(arrow, dot);
    }
    else
    {
        Gapk = passtime;
        player2turn(arrow, dot);
    }
}

void dot_set(char arrow[7], char dot[][7], bool player1, bool player2)
{
    int x;
    int y;
    warning = false; // ��l��
    for (int i = 0; i < 7; i++)
    {
        if (*(arrow + i) == 'V' || *(arrow + i) == 'T')
        {
            x = i;
            for (int k = 6; k >= 0; k--)
            {
                if ((*(*(dot + k) + i)) == ' ')
                { // �ѤU���W�P�_�O�_�ศ�l
                    if (player1 && !player2)
                    { // player1���^�X
                        (*(*(dot + k) + i)) = 'X';
                    }
                    else if (player2 && !player1)
                    { // player2���^�X
                        (*(*(dot + k) + i)) = 'O';
                    }
                    y = k;
                    break;
                }
            }
        }
    }
    count = 0;
    int i, j;
    for (i = 0; i < 4; i++) // �H�U���@�s�ꪺ�P�_�s�u�{��
    {
        if (y + i < 6 && x - i >= 0)
        {
            if (dot[y][x] != dot[y + i][x - i]) // ���U
            {
                break;
            }
            else if (x - i == 0 || y + i == 5)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y + i][x - i])
            {
                count++;
            }
        }
    }
    for (i = 1; i < 4; i++)
    {
        if (y + i >= 0 && x + i <= 6)
        {
            if (dot[y][x] != dot[y - i][x + i]) // �k�W
            {
                break;
            }
            else if (x + i == 6 || y - i == 0)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y - i][x + i])
            {
                count++;
            }
        }
    }
    if (count >= 4)
    {
        for (i = 1; i < 7; i++)
        {
            if (x - i >= 0 && y + i <= 6)
            {
                if (dot[y][x] != dot[y + i][x - i]) // ���U
                {
                    break;
                }
                else if (x - i == 0 || y + i == 5)
                {
                    dot[y + i][x - i] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y + i][x - i])
                {
                    dot[y + i][x - i] = 'A';
                }
            }
        }
        for (i = 1; i < 7; i++)
        {
            if (x + i <= 6 && y - i >= 0)
            {
                if (dot[y][x] != dot[y - i][x + i]) // �k�W
                {
                    break;
                }
                else if (x + i == 6 || y - i == 0)
                {
                    dot[y - i][x + i] = 'A'; // �sA�H��K�b����|�l�s�u���ର����
                    break;
                }
                else if (dot[y][x] == dot[y - i][x + i])
                {
                    dot[y - i][x + i] = 'A';
                }
            }
        }
        dot[y][x] = 'A';
        system("cls");
        cout << endl
             << endl
             << endl
             << endl;
        show_frame(dot);
        Sleep(3500);
        system("cls");
        END(player1, player2);
    }
    else if (count == 3)
    {
        warning = true;
        count = 0;
    }
    else
    {
        count = 0;
    }

    for (i = 0; i < 4; i++) // ���W
    {
        if (y - i >= 0 && x - i >= 0)
        {
            if (dot[y][x] != dot[y - i][x - i])
            {
                break;
            }
            else if (x - i == 0 || y - i == 0)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y - i][x - i])
            {
                count++;
            }
        }
    }
    for (i = 1; i < 4; i++)
    {
        if (x + i <= 6 && y + i <= 5)
        {
            if (dot[y][x] != dot[y + i][x + i]) // �k�U
            {
                break;
            }
            else if (x + i == 6 || y + i == 5)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y + i][x + i])
            {
                count++;
            }
        }
    }
    if (count >= 4)
    {
        for (i = 1; i < 4; i++) // ���W
        {
            if (y - i >= 0 && x - i >= 0)
            {
                if (dot[y][x] != dot[y - i][x - i])
                {
                    break;
                }
                else if (x - i == 0 || y - i == 0)
                {
                    dot[y - i][x - i] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y - i][x - i])
                {
                    dot[y - i][x - i] = 'A';
                }
            }
        }
        for (i = 1; i < 4; i++)
        {
            if (x + i <= 6 && y + i <= 5)
            {
                if (dot[y][x] != dot[y + i][x + i]) // �k�U
                {
                    break;
                }
                else if (x + i == 6 || y + i == 5)
                {
                    dot[y + i][x + i] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y + i][x + i])
                {
                    dot[y + i][x + i] = 'A';
                }
            }
        }
        dot[y][x] = 'A';
        system("cls");
        cout << endl
             << endl
             << endl
             << endl;
        show_frame(dot);
        Sleep(3500);
        system("cls");
        END(player1, player2);
    }
    else if (count == 3)
    {
        warning = true;
        count = 0;
    }
    else
    {
        count = 0;
    }
    for (i = 0; i < 4; i++)
    {
        if (x + i <= 6)
        {
            if (dot[y][x] != dot[y][x + i]) // �k
            {
                break;
            }
            else if (x + i == 6)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y][x + i])
            {
                count++;
            }
        }
    }
    for (i = 1; i < 4; i++)
    {
        if (x - i >= 0)
        {
            if (dot[y][x] != dot[y][x - i]) // ��
            {
                break;
            }
            else if (x - i == 0)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y][x - i])
            {
                count++;
            }
        }
    }
    if (count >= 4)
    {
        for (i = 1; i < 4; i++)
        {
            if (x + i <= 6)
            {
                if (dot[y][x] != dot[y][x + i]) // �k
                {
                    break;
                }
                else if (x + i == 6)
                {
                    dot[y][x + i] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y][x + i])
                {
                    dot[y][x + i] = 'A';
                }
            }
        }
        for (i = 1; i < 4; i++)
        {
            if (x - i >= 0)
            {
                if (dot[y][x] != dot[y][x - i]) // ��
                {
                    break;
                }
                else if (x - i == 0)
                {
                    dot[y][x - i] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y][x - i])
                {
                    dot[y][x - i] = 'A';
                }
            }
        }
        dot[y][x] = 'A';
        system("cls");
        cout << endl
             << endl
             << endl
             << endl;
        show_frame(dot);
        Sleep(3500);
        system("cls");
        END(player1, player2);
    }
    else if (count == 3)
    {
        warning = true;
        count = 0;
    }
    else
    {
        count = 0;
    }
    for (i = 0; i < 4; i++)
    {
        if (y - i >= 0)
        {
            if (dot[y][x] != dot[y - i][x]) // �W
            {
                break;
            }
            else if (y - i == 0)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y - i][x])
            {
                count++;
            }
        }
    }
    for (i = 1; i < 4; i++)
    {
        if (y + i <= 5)
        {
            if (dot[y][x] != dot[y + i][x]) // �U
            {
                break;
            }
            else if (y + i == 5)
            {
                count++;
                break;
            }
            else if (dot[y][x] == dot[y + i][x])
            {
                count++;
            }
        }
    }
    if (count >= 4)
    {
        for (i = 1; i < 4; i++)
        {
            if (y - i >= 0)
            {
                if (dot[y][x] != dot[y - i][x]) // �W
                {
                    break;
                }
                else if (y - i == 0)
                {
                    dot[y - i][x] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y - i][x])
                {
                    dot[y - i][x] = 'A';
                }
            }
        }
        for (i = 1; i < 4; i++)
        {
            if (y + i <= 5)
            {
                if (dot[y][x] != dot[y + i][x]) // �U
                {
                    break;
                }
                else if (y + i == 5)
                {
                    dot[y + i][x] = 'A';
                    break;
                }
                else if (dot[y][x] == dot[y + i][x])
                {
                    dot[y + i][x] = 'A';
                }
            }
        }
        dot[y][x] = 'A';
        system("cls");
        cout << endl
             << endl
             << endl
             << endl;
        show_frame(dot);
        Sleep(3000);
        system("cls");
        END(player1, player2);
    }
    else if (count == 3)
    {
        warning = true;
        count = 0;
    }
    else
    {
        count = 0;
    }
    if (num == 42) // �����L�ɪ��P�_
    {
        system("cls");
        cout << endl
             << endl
             << endl;
        show_frame(dot);
        Sleep(1500);
        tie();
    }
}

void fullcheck(char dot[][7], char arrow[7])
{
    int count = 0;
    for (int i = 0; i < 7; i++)
    {
        if (*(arrow + i) == 'V' || *(arrow + i) == 'T')
        {
            for (int k = 6; k >= 0; k--)
            {
                if ((*(*(dot + k) + i)) == 'O' || ((*(*(dot + k) + i)) == 'X')) // �u�ݢݢ檺�ƶq
                    count++;
            }
            if (count == 6)
            {
                Skip[i] = 1;
                gotoxy(0, 24);
                cout << endl
                     << "       �� �� �w �� !                               ";
                changeplayer = false; // �q�s�^�X
            }
            break;
        }
    }
}

void tie()
{
    ifstream text;
    string tietext;
    text.open("TIE.txt");
    system("cls");
    cout << endl
         << endl;
    while (!text.eof())
    {
        getline(text, tietext);
        cout << "      " << tietext << endl; // �L�X����e��
    }
    Sleep(2500);
    exit(1);
}

void END(bool player1, bool player2)
{
    ifstream text;
    string endtext;
    cout << endl
         << endl;
    if (player1 && robot == false)
        text.open("Game_end1.txt"); // Ū�����a1���e��
    else if (player2 && robot == false)
        text.open("Game_end2.txt"); // Ū�����a2���e��
    else if (player1 && robot == true)
        text.open("Player_Win.txt");
    else if (player2 && robot == true)
        text.open("Robot_Win.txt");

    while (!text.eof())
    {
        getline(text, endtext);
        cout << "      " << endtext << endl; // �L�X���a��Ӫ��e��
    }
    Sleep(2500);
    exit(1);
}

void gotoxy(int xpos, int ypos)
{
    COORD scrn;
    HANDLE hOuput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = xpos;
    scrn.Y = ypos;
    SetConsoleCursorPosition(hOuput, scrn);
}

void Gamestartanimation()
{
    int count = 0;
    ifstream text;
    string startext;
    text.open("Loading.txt"); // ���J�C��Ū���߫}����
    while (count < 20)
    {
        getline(text, startext); // �H�C�����A�L�X�C���e��
        cout << "      " << startext << endl;
        count++;
        if (count == 5 || count == 10 || count == 15)
        {
            Sleep(350);
            system("cls");
            for (int i = 0; i < count - 3; i++)
            {
                cout << endl;
            }
        }
        else if (count == 20)
        {
            Sleep(2500);
            system("cls");
            for (int i = 0; i < count - 3; i++)
            {
                cout << endl;
            }
        }
    }
    system("cls");
    for (int i = 0; i < 7; i++)
    {
        cout << endl;
    }
    while (!text.eof())
    {
        getline(text, startext); // �H�C�����A�L�X�C���e��
        cout << "      " << startext << endl;
    }
    Sleep(3000);
    system("cls");
}
void SetColor(int color)
{
    HANDLE hConsole;
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void fullline(char dot[][7], char arrow[7]) // ���۰ʤU��vector����Ϊ��禡�A�]����fullcheck�[�c���Ӥ@�ˤ���@�ΡA�~�A�g�@��
{
    int count = 0;
    for (int i = 0; i < 7; i++)
    {
        count = 0;
        for (int k = 6; k >= 0; k--)
        {
            if ((*(*(dot + k) + i)) == 'O' || ((*(*(dot + k) + i)) == 'X')) // �u�ݢݢ檺�ƶq
                count++;
        }
        if (count == 6)
        {
            Skip[i] = 1;
        }
    }
}
