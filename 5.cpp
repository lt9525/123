//引用头文件
#include <graphics.h>
#include <stdio.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <time.h>
//预处理替换
#define MODE_ONCE 1      // 只猜一次
#define MODE_UNLIMITED 2 // 直到猜对为止
#define MODE_10_TIMES 3  // 最多猜10次

//全局变量
int gameMode = 0;               // 当前游戏模式
int gameState = 0;              // 游戏状态：0-选择模式，1-游戏中,2-结果界面
int attempt = 1;                // 当前尝试次数
int guess = 0;                  // 用户猜的数
int magic = 0;                  // 计算机生成的答案
int maxAttempts = 10;           // 最大尝试次数
TCHAR inputBuffer[10] = _T(""); // 输入框显示内容
TCHAR history[100][100];        // 历史记录
int historyCount = 0;           // 历史记录条数

//定义按钮结构体
typedef struct
{
    int x, y;           // 按钮左上角坐标
    int width, height;  // 按钮宽高
    TCHAR text[50];     // 按钮文本
    COLORREF color;     // 按钮颜色
} Button;
// 函数原型声明
void InitGraphics();                           // 初始化图形窗口
void DrawMainMenu();                           // 绘制主菜单
void DrawButton(Button btn);                   // 绘制按钮
void DrawGameScreen();                         // 画游戏界面
int IsButtonClicked(Button btn, int x, int y);// 判断鼠标点击按钮
void DrawResultScreen(int result);             // 绘制结果界面
void GenerateNumber();                         // 生成随机数
int IsValidInput(int num);                     // 判断交互数字的合理性
void ModeOnceFunction();                       // 模式一的核心函数
void ModeUnlimitedFunction();                  // 模式二的核心函数
void Mode10TimesFunction();                    // 模式三的核心函数

//初始化图形窗口
void InitGraphics()
{
    initgraph(500, 600);
    setbkcolor(RGB(240, 240, 245));
    cleardevice();
    settextstyle(20, 0, _T("宋体"));
}
//绘制主菜单
void DrawMainMenu()
{
    cleardevice();

    // 绘制标题 - 居中放置
    settextcolor(RGB(0, 0, 0));
    settextstyle(36, 0, _T("黑体"));
    int titleWidth = textwidth(_T("猜数游戏"));
    int titleX = (500 - titleWidth) / 2;
    outtextxy(titleX, 60, _T("猜数游戏"));

    settextstyle(22, 0, _T("黑体"));
    settextcolor(RGB(20, 20, 20));
    outtextxy(100, 130, _T("请选择游戏模式："));

    // 绘制模式选择按钮
    setbkmode(TRANSPARENT);
    Button btnMode1 = { 100, 200, 300, 60, _T("模式1: 只猜一次"), RGB(100, 200, 100) };
    Button btnMode2 = { 100, 280, 300, 60, _T("模式2: 直到猜对为止"), RGB(100, 150, 200) };
    Button btnMode3 = { 100, 360, 300, 60, _T("模式3: 最多猜10次"), RGB(200, 150, 100) };

    DrawButton(btnMode1);
    DrawButton(btnMode2);
    DrawButton(btnMode3);

    // 绘制游戏规则
    settextstyle(14, 0, _T("宋体"));
    settextcolor(BLUE);
    outtextxy(100, 450, _T("游戏规则："));
    outtextxy(120, 470, _T("1. 计算机随机生成1~100之间的整数"));
    outtextxy(120, 490, _T("2. 你需要在限定次数内猜出这个数"));
    outtextxy(120, 510, _T("3. 每次猜测会提示太大或太小"));
    outtextxy(120, 530, _T("4. 根据模式不同，猜数次数限制不同"));
}
// 绘制按钮函数
void DrawButton(Button btn)
{
    setfillcolor(btn.color);
    fillrectangle(btn.x, btn.y, btn.x + btn.width, btn.y + btn.height);

    setlinecolor(RGB(50, 50, 50));
    rectangle(btn.x, btn.y, btn.x + btn.width, btn.y + btn.height);

    settextcolor(RGB(255, 255, 255));
    settextstyle(18, 0, _T("宋体"));
    setbkmode(TRANSPARENT);

    int textWidth = textwidth(btn.text);
    int textHeight = textheight(btn.text);
    int textX = btn.x + (btn.width - textWidth) / 2;
    int textY = btn.y + (btn.height - textHeight) / 2;

    outtextxy(textX, textY, btn.text);
}
//绘制游戏界面函数
void DrawGameScreen()
{
    cleardevice();

    // 绘制模式标题
    settextcolor(RGB(0, 0, 0));
    settextstyle(24, 0, _T("黑体"));
    if (gameMode == MODE_ONCE)
    {
        outtextxy(120, 30, _T("模式1: 只猜一次"));
    }
    else if (gameMode == MODE_UNLIMITED)
    {
        outtextxy(90, 30, _T("模式2: 直到猜对为止"));
    }
    else if (gameMode == MODE_10_TIMES)
    {
        outtextxy(100, 30, _T("模式3: 最多猜10次"));
    }

    // 绘制尝试次数
    TCHAR attemptText[50];
    _stprintf_s(attemptText, 50, _T("第 %d 次尝试"), attempt);
    settextstyle(18, 0, _T("宋体"));
    settextcolor(RGB(0, 0, 0));
    outtextxy(180, 80, attemptText);

    // 模式3显示剩余次数
    if (gameMode == MODE_10_TIMES)
    {
        TCHAR remainText[50];
        _stprintf_s(remainText, 50, _T("剩余次数：%d"), maxAttempts - attempt + 1);
        outtextxy(180, 110, remainText);
    }

    // 绘制输入框
    setfillcolor(WHITE);
    solidrectangle(150, 150, 350, 200);
    setlinecolor(RGB(100, 100, 100));
    rectangle(150, 150, 350, 200);

    // 输入框中的显示内容
    settextstyle(28, 0, _T("Arial"));
    settextcolor(RGB(0, 0, 0));
    outtextxy(190, 158, inputBuffer);

    // 提示文字
    settextstyle(14, 0, _T("宋体"));
    settextcolor(RGB(0, 0, 0));
    outtextxy(150, 210, _T("请点击【输入数字】按钮开始猜数"));

    // 三个功能按钮
    Button btnInput = { 350, 400, 100, 40, _T("输入数字"), RGB(100, 200, 100) };
    Button btnReset = { 350, 450, 100, 40, _T("重置"), RGB(200, 150, 100) };
    Button btnBack = { 350, 500, 100, 40, _T("返回"), RGB(200, 100, 100) };

    DrawButton(btnInput);
    DrawButton(btnReset);
    DrawButton(btnBack);

    // 历史记录区域标题
    settextstyle(14, 0, _T("宋体"));
    settextcolor(BLUE);
    outtextxy(50, 250, _T("历史记录："));

    // 显示历史记录
    settextcolor(RGB(0, 0, 0));
    int startY = 280;
    int maxDisplay = 8;
    int startIdx = (historyCount > maxDisplay) ? (historyCount - maxDisplay) : 0;
    for (int i = startIdx; i < historyCount; i++)
    {
        outtextxy(70, startY, history[i]);
        startY += 25;
    }
}
//绘制结果界面函数
void DrawResultScreen(int result)
{
    cleardevice();
    settextcolor(RGB(0, 0, 0));
    settextstyle(28, 0, _T("黑体"));

    TCHAR text[100]; // 临时存放文字
    int textWidth;   // 储存文字宽度
    int textX;       // 储存文字坐标

    if (result == 1) // 如果正确了
    {
        _tcscpy_s(text, 100, _T("正确！"));
        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 100, text);

        settextstyle(20, 0, _T("Arial"));

        _stprintf_s(text, 100, _T("答案: %d"), magic);
        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 160, text);

        _stprintf_s(text, 100, _T("共尝试了 %d 次"), attempt);
        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 200, text);
    }
    else
    {
        _tcscpy_s(text, 100, _T("游戏结束！"));
        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 100, text);

        settextstyle(20, 0, _T("Arial"));

        _stprintf_s(text, 100, _T("正确答案: %d"), magic);
        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 160, text);

        if (gameMode == MODE_ONCE)
        {
            _tcscpy_s(text, 100, _T("只猜一次模式结束"));
        }
        else if (gameMode == MODE_10_TIMES)
        {
            _tcscpy_s(text, 100, _T("10次机会已用完"));
        }
        else
        {
            _tcscpy_s(text, 100, _T("游戏结束"));
        }

        textWidth = textwidth(text);
        textX = (500 - textWidth) / 2;
        outtextxy(textX, 200, text);
    }

    int btnX = (500 - 150) / 2;
    Button btnPlayAgain = { btnX, 350, 150, 50, _T("再玩一次"), RGB(100, 200, 100) };
    Button btnBackToMenu = { btnX, 420, 150, 50, _T("返回菜单"), RGB(200, 150, 100) };

    DrawButton(btnPlayAgain);
    DrawButton(btnBackToMenu);
}
//生成随机数函数
void GenerateNumber()
{
    magic = rand() % 100 + 1;
}
//判断数字合法性函数
int IsValidInput(int num)
{
    return (num >= 1 && num <= 100);
}
//模式一的核心函数，实现只猜一次逻辑的函数
void ModeOnceFunction()
{
    TCHAR inputStr[10] = _T("");
    InputBox(inputStr, 10, _T("请输入1~100之间的整数"), _T("猜数游戏"));

    // 用户取消输入或没输入任何内容
    if (_tcslen(inputStr) == 0)
    {
        return;
    }

    guess = _ttoi(inputStr);
    if (!IsValidInput(guess))
    {
        MessageBox(NULL, _T("请输入1~100之间的整数！"), _T("输入无效"), MB_OK | MB_ICONWARNING);
        return;
    }

    // 保存输入框显示内容
    _tcscpy_s(inputBuffer, 10, inputStr);

    // 写入历史记录
    if (guess == magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 正确！"), attempt, guess);
    }
    else if (guess > magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太大了"), attempt, guess);
    }
    else
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太小了"), attempt, guess);
    }

    historyCount++;

    // 只猜一次，所以无论对错都结束
    if (guess == magic)
    {
        DrawResultScreen(1);
    }
    else
    {
        DrawResultScreen(0);
    }

    gameState = 2;
}
//模式二的核心函数，实现直到猜对为止
void ModeUnlimitedFunction()
{
    TCHAR inputStr[10] = _T("");
    InputBox(inputStr, 10, _T("请输入1~100之间的整数"), _T("猜数游戏"));

    // 用户取消输入或没输入任何内容
    if (_tcslen(inputStr) == 0)
    {
        return;
    }

    guess = _ttoi(inputStr);

    // 判断输入是否合法
    if (!IsValidInput(guess))
    {
        MessageBox(NULL, _T("请输入1~100之间的整数！"), _T("输入无效"), MB_OK | MB_ICONWARNING);
        return;
    }

    // 保存输入框显示内容
    _tcscpy_s(inputBuffer, 10, inputStr);

    // 写入历史记录
    if (guess == magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 正确！"), attempt, guess);
    }
    else if (guess > magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太大了"), attempt, guess);
    }
    else
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太小了"), attempt, guess);
    }

    historyCount++;

    // 模式2：猜对才结束，猜错继续
    if (guess == magic)
    {
        DrawResultScreen(1);
        gameState = 2;
    }
    else
    {
        attempt++;
        DrawGameScreen();
    }
}
//模式三的核心函数，实现最多猜10次
void Mode10TimesFunction()
{
    TCHAR inputStr[10] = _T("");
    InputBox(inputStr, 10, _T("请输入1~100之间的整数"), _T("猜数游戏"));

    // 用户取消输入或没输入任何内容
    if (_tcslen(inputStr) == 0)
    {
        return;
    }

    guess = _ttoi(inputStr);

    // 判断输入是否合法
    if (!IsValidInput(guess))
    {
        MessageBox(NULL, _T("请输入1~100之间的整数！"), _T("输入无效"), MB_OK | MB_ICONWARNING);
        return;
    }

    // 保存输入框显示内容
    _tcscpy_s(inputBuffer, 10, inputStr);

    // 写入历史记录
    if (guess == magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 正确！"), attempt, guess);
    }
    else if (guess > magic)
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太大了"), attempt, guess);
    }
    else
    {
        _stprintf_s(history[historyCount], 100, _T("第%d次: %d -> 错误！太小了"), attempt, guess);
    }

    historyCount++;

    // 模式3：猜对直接结束
    if (guess == magic)
    {
        DrawResultScreen(1);
        gameState = 2;
    }
    else
    {
        // 如果已经达到最大次数，失败结束
        if (attempt >= maxAttempts)
        {
            DrawResultScreen(0);
            gameState = 2;
        }
        else
        {
            // 还有机会，继续游戏
            attempt++;
            DrawGameScreen();
        }
    }
}
//检查按钮是否被点击函数
int IsButtonClicked(Button btn, int x, int y)
{
    return (x >= btn.x && x <= btn.x + btn.width &&
        y >= btn.y && y <= btn.y + btn.height);
}
//主函数
int main()
{
    srand((unsigned)time(NULL)); // 随机种子
    InitGraphics();
    DrawMainMenu();

    while (true)
    {
        if (MouseHit())
        {
            MOUSEMSG msg = GetMouseMsg(); // 获取鼠标信息
            if (msg.uMsg == WM_LBUTTONDOWN)
            {
                int x = msg.x;
                int y = msg.y;

                // 主菜单界面
                if (gameState == 0)
                {
                    Button btnMode1 = { 100, 200, 300, 60, _T("模式1: 只猜一次"), RGB(100, 200, 100) };
                    Button btnMode2 = { 100, 280, 300, 60, _T("模式2: 直到猜对为止"), RGB(100, 150, 200) };
                    Button btnMode3 = { 100, 360, 300, 60, _T("模式3: 最多猜10次"), RGB(200, 150, 100) };

                    if (IsButtonClicked(btnMode1, x, y))
                    {
                        gameMode = MODE_ONCE;
                        maxAttempts = 1;
                        attempt = 1;
                        historyCount = 0;
                        inputBuffer[0] = _T('\0');
                        GenerateNumber();
                        gameState = 1;
                        DrawGameScreen();
                    }
                    else if (IsButtonClicked(btnMode2, x, y))
                    {
                        gameMode = MODE_UNLIMITED;
                        maxAttempts = 100;
                        attempt = 1;
                        historyCount = 0;
                        inputBuffer[0] = _T('\0');
                        GenerateNumber();
                        gameState = 1;
                        DrawGameScreen();
                    }
                    else if (IsButtonClicked(btnMode3, x, y))
                    {
                        gameMode = MODE_10_TIMES;
                        maxAttempts = 10;
                        attempt = 1;
                        historyCount = 0;
                        inputBuffer[0] = _T('\0');
                        GenerateNumber();
                        gameState = 1;
                        DrawGameScreen();
                    }
                }
                // 游戏界面
                else if (gameState == 1)
                {
                    Button btnInput = { 350, 400, 100, 40, _T("输入数字"), RGB(100, 200, 100) };
                    Button btnReset = { 350, 450, 100, 40, _T("重置"), RGB(200, 150, 100) };
                    Button btnBack = { 350, 500, 100, 40, _T("返回"), RGB(200, 100, 100) };

                    if (IsButtonClicked(btnBack, x, y))
                    {
                        gameState = 0;
                        DrawMainMenu();
                    }
                    else if (IsButtonClicked(btnInput, x, y))
                    {
                        if (gameMode == MODE_ONCE)
                        {
                            ModeOnceFunction();
                        }
                        else if (gameMode == MODE_UNLIMITED)
                        {
                            ModeUnlimitedFunction();
                        }
                        else if (gameMode == MODE_10_TIMES)
                        {
                            Mode10TimesFunction();
                        }
                    }
                    else if (IsButtonClicked(btnReset, x, y))
                    {
                        GenerateNumber();
                        attempt = 1;
                        historyCount = 0;
                        inputBuffer[0] = _T('\0');
                        DrawGameScreen();
                    }
                }
                // 结果界面
                else if (gameState == 2)
                {
                    int btnX = (500 - 150) / 2;
                    Button btnPlayAgain = { btnX, 350, 150, 50, _T("再玩一次"), RGB(100, 200, 100) };
                    Button btnBackToMenu = { btnX, 420, 150, 50, _T("返回菜单"), RGB(200, 150, 100) };

                    if (IsButtonClicked(btnPlayAgain, x, y))
                    {
                        attempt = 1;
                        historyCount = 0;
                        inputBuffer[0] = _T('\0');
                        GenerateNumber();
                        gameState = 1;
                        DrawGameScreen();
                    }
                    else if (IsButtonClicked(btnBackToMenu, x, y))
                    {
                        gameState = 0;
                        DrawMainMenu();
                    }
                }
            }
        }

        Sleep(10);
    }

    closegraph();
    return 0;
}