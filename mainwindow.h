#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btn00_clicked();

    void on_btn01_clicked();

    void on_btn02_clicked();

    void on_btn10_clicked();

    void on_btn11_clicked();

    void on_btn12_clicked();

    void on_btn20_clicked();

    void on_btn21_clicked();

    void on_btn22_clicked();

    void on_btnRestart_clicked();

private:
    Ui::MainWindow *ui;

    char board[3][3];

    void resetGame();
    void aiMove();
    char checkWinner();
    int minimax(bool isMax);
    void updateBoard();
};

#endif // MAINWINDOW_H