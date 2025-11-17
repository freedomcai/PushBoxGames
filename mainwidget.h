#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QFile>
#include <QList>
#include <QString>
#include <QTimer>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPixmap>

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
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void on_pushButton_GameRestart_clicked();
    void on_pushButton_Nextlevel_clicked();

private:
    Ui::MainWidget *ui;

    // 图片资源
    QPixmap groundImage;      // 0.png - 绿色背景空地
    QPixmap wallImage;        // 1.png - 灰色砖墙
    QPixmap targetImage;      // 2.png - 红色圆形目的地

    QPixmap boxImage;         // 4.png - 红色箱子
    QPixmap outsideImage;     // 5.png - 泥土纹理地图外
    QPixmap targetBoxImage;   // 6.png - 到目标的箱子
    QPixmap playerUp;      // 玩家向上图片
    QPixmap playerDown;    // 玩家向下图片
    QPixmap playerLeft;    // 玩家向左图片
    QPixmap playerRight;   // 玩家向右图片
    int playerDirection;   // 玩家当前方向 (0:上, 1:下, 2:左, 3:右)

    int Maps_Array[12][12];     // 当前地图
    int Maps_Array_Backup[12][12]; // 备份地图用于重新开始
    int iPpeople_pos[2];    //人的位置
    int iM_Maps;        //关数
    int WinGame_Flags;  //游戏输赢标记
    QList<int> Maps_pos; // 目的地位置列表

    void DrawPlayer(QPainter *painter, int x, int y, int cellSize);
    void DrawGameMap(QPainter *painter);
    void MovePlayer(int dx, int dy);
    bool CheckWin();
    void RestartLevel();
    void NextLevel();
    bool IsValidPosition(int x, int y);
    void LoadImages(); // 加载图片资源
    void showToast(const QString& message, int duration);
};

#endif // MAINWIDGET_H
