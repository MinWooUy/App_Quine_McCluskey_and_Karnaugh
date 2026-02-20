#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "./ui_mainwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void updateTypewriter();        // Mỗi khi Timer đếm sẽ gọi
    void on_btnSolve_clicked();
    void on_btnGoQMC_clicked();
    void on_btnBackToMenu_clicked();
    void on_btnBackToMenu_2_clicked();
    void on_btnGoKarnaugh_clicked();
    void on_cbNumVars_currentIndexChanged(int index);
    void clearKMap();
    void drawKMap(int numVars);
    void on_truthTableKmap_cellClicked(int row, int column);
    int getMintermFromCoords(int r, int c, int numVars);
    QPair <int, int> getCoordsFromMinterm(int minterm, int numVars);
    void on_btnSolve_2_clicked();
    void on_spinVars_2_valueChanged(int val);
    void refreshKMapDisplay();
    void syncTableWindow(int minterm, QString Val, int outIdx);
    void setupSingleKMapGrid(QGridLayout *layout, int numVars, int outputIdx);

    void on_btnGoKmap_clicked();

    void on_btnGoQMC_2_clicked();

    void on_btnClear_clicked();

    void on_btnClear_2_clicked();

private:
    QTimer *typeTimer;
    QString fullText;               // Nội dung đầy đủ muốn hiển thị
    int currentPos;                 // Vị trí ký tự hiện tại đang in
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
