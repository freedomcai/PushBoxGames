#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>

#include <QPainter>
#include <QFile>
#include <QList>
#include <QString>
#include <QTimer>
#include <QMouseEvent>
#include <QMessageBox>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWidget;
}
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

    int LoadMapsFunc(); //读取游戏地图

private:
    Ui::MainWidget *ui;

    int Maps_Array[12][12];     //
    int Maps_Array_Maps[12][12];    //记录已遍历的位置
    int iPpeople_pos[2];    //人的位置
    int iM_Maps;        //关数
    int WinGame_Flags;  //游戏输赢标记
    QList<int> Maps_pos;
};
#endif // MAINWIDGET_H
