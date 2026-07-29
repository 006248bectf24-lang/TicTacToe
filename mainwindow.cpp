#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    resetGame();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resetGame()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
        }
    }

    ui->btn00->setText("");
    ui->btn01->setText("");
    ui->btn02->setText("");

    ui->btn10->setText("");
    ui->btn11->setText("");
    ui->btn12->setText("");

    ui->btn20->setText("");
    ui->btn21->setText("");
    ui->btn22->setText("");

    ui->lblResult->setText("Game Started");
}


char MainWindow::checkWinner()
{
    // Rows
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return board[i][0];
        }
    }

    // Columns
    for(int j = 0; j < 3; j++)
    {
        if(board[0][j] != ' ' &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j])
        {
            return board[0][j];
        }
    }

    // Main diagonal
    if(board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return board[0][0];
    }

    // Second diagonal
    if(board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return board[0][2];
    }

    // Draw check
    bool full = true;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] == ' ')
            {
                full = false;
            }
        }
    }

    if(full)
        return 'D';

    return ' ';
}
int MainWindow::minimax(bool isMax)
{
    char winner = checkWinner();

    if(winner == 'O')
        return 10;

    if(winner == 'X')
        return -10;

    if(winner == 'D')
        return 0;

    if(isMax)
    {
        int best = -1000;

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(board[i][j] == ' ')
                {
                    board[i][j] = 'O';

                    int score = minimax(false);

                    board[i][j] = ' ';

                    if(score > best)
                        best = score;
                }
            }
        }

        return best;
    }
    else
    {
        int best = 1000;

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(board[i][j] == ' ')
                {
                    board[i][j] = 'X';

                    int score = minimax(true);

                    board[i][j] = ' ';

                    if(score < best)
                        best = score;
                }
            }
        }

        return best;
    }
}
void MainWindow::aiMove()
{
    int bestScore = -1000;
    int row = -1;
    int col = -1;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] == ' ')
            {
                board[i][j] = 'O';

                int score = minimax(false);

                board[i][j] = ' ';

                if(score > bestScore)
                {
                    bestScore = score;
                    row = i;
                    col = j;
                }
            }
        }
    }

    if(row != -1 && col != -1)
    {
        board[row][col] = 'O';

        if(row == 0 && col == 0) ui->btn00->setText("O");
        if(row == 0 && col == 1) ui->btn01->setText("O");
        if(row == 0 && col == 2) ui->btn02->setText("O");

        if(row == 1 && col == 0) ui->btn10->setText("O");
        if(row == 1 && col == 1) ui->btn11->setText("O");
        if(row == 1 && col == 2) ui->btn12->setText("O");

        if(row == 2 && col == 0) ui->btn20->setText("O");
        if(row == 2 && col == 1) ui->btn21->setText("O");
        if(row == 2 && col == 2) ui->btn22->setText("O");
    }
}
void MainWindow::on_btn00_clicked()
{
    if(board[0][0] == ' ')
    {
        board[0][0] = 'X';
        ui->btn00->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}


void MainWindow::on_btn01_clicked()
{
    if(board[0][1] == ' ')
    {
        board[0][1] = 'X';
        ui->btn01->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");

        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");

        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btn02_clicked()
{
    if(board[0][2] == ' ')
    {
        board[0][2] = 'X';
        ui->btn02->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");

        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");

        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btn10_clicked()
{
    if(board[1][0] == ' ')
    {
        board[1][0] = 'X';
        ui->btn10->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btn11_clicked()
{
    if(board[1][1] == ' ')
    {
        board[1][1] = 'X';
        ui->btn11->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btn12_clicked()
{
    if(board[1][2] == ' ')
    {
        board[1][2] = 'X';
        ui->btn12->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}
void MainWindow::on_btn20_clicked()
{
    if(board[2][0] == ' ')
    {
        board[2][0] = 'X';
        ui->btn20->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}
void MainWindow::on_btn21_clicked()
{
    if(board[2][1] == ' ')
    {
        board[2][1] = 'X';
        ui->btn21->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btn22_clicked()
{
    if(board[2][2] == ' ')
    {
        board[2][2] = 'X';
        ui->btn22->setText("X");

        if(checkWinner() == ' ')
            aiMove();

        char winner = checkWinner();

        if(winner == 'X')
            ui->lblResult->setText("Player Wins!");
        else if(winner == 'O')
            ui->lblResult->setText("Computer Wins!");
        else if(winner == 'D')
            ui->lblResult->setText("Draw!");
    }
}

void MainWindow::on_btnRestart_clicked()
{
    resetGame();
}

