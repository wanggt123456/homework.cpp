
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <random>
#include <limits>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

class TicTacToe
{
private:
    // 棋盘：X代表玩家1，O代表玩家2
    char board[3][3];

    // 玩家与计算机的棋子
    char human;
    char computer;

    // 当前落子方
    char currentPlayer;

    // 对局记录
    struct Move
    {
        int row;
        int col;
        char player;
    };

    vector<Move> history;

    // 随机数生成器
    mt19937 rng{ random_device{}() };

public:

    TicTacToe()
    {
        reset();
    }

    // 初始化棋盘
    void reset()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                board[i][j] = ' ';
            }
        }

        history.clear();
        currentPlayer = 'X';
    }

    // 设置先后手
    void setFirst(bool first)
    {
        human = first ? 'X' : 'O';
        computer = first ? 'O' : 'X';
    }

    // 显示棋盘
    void displayBoard()
    {
        cout << "\n";
        cout << "       井字棋\n\n";

        for (int i = 0; i < 3; i++)
        {
            cout << "     ";

            for (int j = 0; j < 3; j++)
            {
                char c = board[i][j];

                // 空位置显示对应编号
                if (c == ' ')
                    cout << i * 3 + j + 1;
                else
                    cout << c;

                if (j < 2)
                    cout << " | ";
            }

            cout << "\n";

            if (i < 2)
                cout << "    ---+---+---\n";
        }

        cout << "\n";
    }

    // 检查某个位置是否合法
    bool isValid(int row, int col)
    {
        return row >= 0 && row < 3 &&
               col >= 0 && col < 3 &&
               board[row][col] == ' ';
    }

    // 检查是否有人获胜
    char checkWinner()
    {
        // 检查行
        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] != ' ' &&
                board[i][0] == board[i][1] &&
                board[i][1] == board[i][2])
            {
                return board[i][0];
            }
        }

        // 检查列
        for (int j = 0; j < 3; j++)
        {
            if (board[0][j] != ' ' &&
                board[0][j] == board[1][j] &&
                board[1][j] == board[2][j])
            {
                return board[0][j];
            }
        }

        // 检查主对角线
        if (board[0][0] != ' ' &&
            board[0][0] == board[1][1] &&
            board[1][1] == board[2][2])
        {
            return board[0][0];
        }

        // 检查副对角线
        if (board[0][2] != ' ' &&
            board[0][2] == board[1][1] &&
            board[1][1] == board[2][0])
        {
            return board[0][2];
        }

        return ' ';
    }

    // 判断棋盘是否已满
    bool isFull()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                    return false;
            }
        }

        return true;
    }

    // 执行一次落子
    bool makeMove(int row, int col, char player)
    {
        if (!isValid(row, col))
            return false;

        board[row][col] = player;

        history.push_back({ row, col, player });

        currentPlayer = (player == 'X') ? 'O' : 'X';

        return true;
    }

    // 随机落子策略
    void randomMove()
    {
        vector<pair<int, int>> available;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    available.push_back({ i, j });
                }
            }
        }

        if (available.empty())
            return;

        uniform_int_distribution<int> dist(
            0, static_cast<int>(available.size()) - 1
        );

        auto pos = available[dist(rng)];

        makeMove(pos.first, pos.second, computer);

        cout << "计算机随机落子："
             << pos.first * 3 + pos.second + 1 << "\n";
    }

    // 极大极小搜索
    // 评分始终从计算机的角度定义
    int minimax(int depth, bool maximizing, int alpha, int beta)
    {
        char winner = checkWinner();

        // 计算机获胜
        if (winner == computer)
            return 10 - depth;

        // 玩家获胜
        if (winner == human)
            return depth - 10;

        // 平局
        if (isFull())
            return 0;

        if (maximizing)
        {
            // 计算机选择最大评分
            int bestScore = numeric_limits<int>::min();

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    if (board[i][j] == ' ')
                    {
                        // 尝试落子
                        board[i][j] = computer;

                        int score = minimax(
                            depth + 1, false, alpha, beta
                        );

                        // 恢复棋盘
                        board[i][j] = ' ';

                        bestScore = max(bestScore, score);

                        alpha = max(alpha, bestScore);

                        // Alpha-Beta剪枝
                        if (beta <= alpha)
                            return bestScore;
                    }
                }
            }

            return bestScore;
        }
        else
        {
            // 玩家选择最小评分
            int bestScore = numeric_limits<int>::max();

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    if (board[i][j] == ' ')
                    {
                        // 尝试玩家落子
                        board[i][j] = human;

                        int score = minimax(
                            depth + 1, true, alpha, beta
                        );

                        // 恢复棋盘
                        board[i][j] = ' ';

                        bestScore = min(bestScore, score);

                        beta = min(beta, bestScore);

                        // Alpha-Beta剪枝
                        if (beta <= alpha)
                            return bestScore;
                    }
                }
            }

            return bestScore;
        }
    }

    // 搜索落子策略
    void searchMove()
    {
        int bestScore = numeric_limits<int>::min();

        int bestRow = -1;
        int bestCol = -1;

        int alpha = numeric_limits<int>::min();
        int beta = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    // 假设计算机在此处落子
                    board[i][j] = computer;

                    int score = minimax(
                        1, false, alpha, beta
                    );

                    // 恢复棋盘
                    board[i][j] = ' ';

                    if (score > bestScore)
                    {
                        bestScore = score;
                        bestRow = i;
                        bestCol = j;
                    }

                    alpha = max(alpha, bestScore);
                }
            }
        }

        if (bestRow != -1)
        {
            makeMove(bestRow, bestCol, computer);

            cout << "计算机搜索落子："
                 << bestRow * 3 + bestCol + 1 << "\n";
        }
    }

    // 保存对局
    void saveGame()
    {
        ofstream file("tictactoe.txt");

        if (!file)
        {
            cout << "文件保存失败！\n";
            return;
        }

        file << "TICTACTOE1\n";

        for (const Move& move : history)
        {
            file << move.player << " "
                 << move.row << " "
                 << move.col << "\n";
        }

        file.close();

        cout << "对局已保存到 tictactoe.txt\n";
    }

    // 回放当前对局
    void replay()
    {
        char replayBoard[3][3];

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                replayBoard[i][j] = ' ';

        cout << "\n========== 对局回放 ==========\n";

        displayReplayBoard(replayBoard);

        for (const Move& move : history)
        {
            replayBoard[move.row][move.col] = move.player;

            cout << "\n" << move.player << " 落子："
                 << move.row * 3 + move.col + 1 << "\n";

            displayReplayBoard(replayBoard);

            // 控制回放速度
            this_thread::sleep_for(
                chrono::milliseconds(500)
            );
        }

        cout << "\n========== 回放结束 ==========\n";
    }

    // 显示回放棋盘
    void displayReplayBoard(char b[3][3])
    {
        cout << "\n";

        for (int i = 0; i < 3; i++)
        {
            cout << "     ";

            for (int j = 0; j < 3; j++)
            {
                if (b[i][j] == ' ')
                    cout << i * 3 + j + 1;
                else
                    cout << b[i][j];

                if (j < 2)
                    cout << " | ";
            }

            cout << "\n";

            if (i < 2)
                cout << "    ---+---+---\n";
        }

        cout << "\n";
    }

    // 获取玩家输入
    int getPlayerInput()
    {
        int choice;

        while (true)
        {
            cout << "请输入落子位置（1-9）：";

            if (cin >> choice)
            {
                if (choice >= 1 && choice <= 9)
                {
                    int row = (choice - 1) / 3;
                    int col = (choice - 1) % 3;

                    if (isValid(row, col))
                        return choice;

                    cout << "该位置已经有棋子，请重新输入！\n";
                }
                else
                {
                    cout << "输入范围错误，请输入1-9！\n";
                }
            }
            else
            {
                cout << "输入无效，请输入整数！\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );
            }
        }
    }

    // 游戏主流程
    void play()
    {
        reset();

        cout << "\n========== 井字棋 ==========\n";

        cout << "请选择先后手：\n";
        cout << "1. 玩家先手\n";
        cout << "2. 计算机先手\n";

        int first;

        while (!(cin >> first) || (first != 1 && first != 2))
        {
            cout << "请输入1或2：";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
        }

        setFirst(first == 1);

        cout << "\n请选择计算机策略：\n";
        cout << "1. 随机落子\n";
        cout << "2. 极大极小搜索（Alpha-Beta剪枝）\n";

        int mode;

        while (!(cin >> mode) || (mode != 1 && mode != 2))
        {
            cout << "请输入1或2：";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
        }

        cout << "\n你的棋子：" << human
             << "，计算机棋子：" << computer << "\n";

        while (true)
        {
            displayBoard();

            if (currentPlayer == human)
            {
                int choice = getPlayerInput();

                int row = (choice - 1) / 3;
                int col = (choice - 1) % 3;

                makeMove(row, col, human);
            }
            else
            {
                if (mode == 1)
                    randomMove();
                else
                    searchMove();
            }

            char winner = checkWinner();

            if (winner != ' ')
            {
                displayBoard();

                if (winner == human)
                    cout << "恭喜你，获得胜利！\n";
                else
                    cout << "计算机获得胜利！\n";

                break;
            }

            if (isFull())
            {
                displayBoard();

                cout << "棋盘已满，双方平局！\n";

                break;
            }
        }

        cout << "\n是否保存本局对战？(1.是 0.否)：";

        int save;

        if (cin >> save && save == 1)
            saveGame();

        cout << "\n是否回放本局对战？(1.是 0.否)：";

        int replayChoice;

        if (cin >> replayChoice && replayChoice == 1)
            replay();
    }
};

int main()
{
    TicTacToe game;

    while (true)
    {
        cout << "\n========== 游戏菜单 ==========\n";
        cout << "1. 开始游戏\n";
        cout << "0. 退出游戏\n";
        cout << "请选择：";

        int choice;

        if (!(cin >> choice))
        {
            cout << "输入无效！\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            continue;
        }

        if (choice == 1)
        {
            game.play();
        }
        else if (choice == 0)
        {
            cout << "感谢游玩，再见！\n";
            break;
        }
        else
        {
            cout << "无效选项，请重新选择！\n";
        }
    }

    return 0;
}