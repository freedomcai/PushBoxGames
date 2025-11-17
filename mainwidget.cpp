#include "mainwidget.h"
#include "ui_mainwidget.h"
#include <QKeyEvent>
#include <QDebug>
#include <QDir>
#include <QMessageBox>
#include <QLabel>
#include <QPropertyAnimation>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    this->setWindowTitle("推箱子1.0 - 图片版");
    this->setMinimumSize(900,700);
    this->setMaximumSize(900,700);

    // 加载图片资源
    LoadImages();

    // 设置焦点策略
    this->setFocusPolicy(Qt::StrongFocus);
    this->setFocus();

    // 设置按钮样式
    ui->pushButton_GameRestart->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   border: 2px solid #45a049;"
        "   border-radius: 10px;"
        "   color: white;"
        "   padding: 5px 15px;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #3e8e41;"
        "}"
        );
    ui->pushButton_Nextlevel->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   border: 2px solid #45a049;"
        "   border-radius: 10px;"
        "   color: white;"
        "   padding: 5px 15px;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #3e8e41;"
        "}"
        );

    // 初始化
    iM_Maps = 1;
    WinGame_Flags = 0;

    // 设置默认方向（向下）
    playerDirection = 1;

    //connect(ui->pushButton_GameRestart, &QPushButton::clicked, this, &MainWidget::on_pushButton_GameRestart_clicked);
    //connect(ui->pushButton_Nextlevel, &QPushButton::clicked, this, &MainWidget::on_pushButton_Nextlevel_clicked);

    if(LoadMapsFunc() != 0)
    {
        QMessageBox::warning(this, "错误", "地图文件加载失败！");
        this->close();
    }
}

void MainWidget::LoadImages()
{
    // 使用相对路径，从程序所在目录的上级目录开始查找
    QDir dir(QCoreApplication::applicationDirPath());

    // 如果程序在build/debug或build/release目录中，需要向上两级
    if (dir.dirName() == "debug" || dir.dirName() == "release") {
        dir.cdUp();  // 到Desktop_Qt_6_9_1_MinGW_64_bit-Debug目录
        dir.cdUp();  // 到build目录
        dir.cdUp();  // 到项目根目录 PushBoxGames
    }

    QString basePath = dir.absolutePath() + "/";
    qDebug() << "当前工作目录:" << basePath;

    // 加载图片资源
    if (!groundImage.load(basePath + "images/0.png")) {
        qDebug() << "无法加载0.png，路径:" << basePath + "images/0.png";
    } else {
        qDebug() << "成功加载0.png";
    }

    if (!wallImage.load(basePath + "images/1.png")) {
        qDebug() << "无法加载1.png，路径:" << basePath + "images/1.png";
    } else {
        qDebug() << "成功加载1.png";
    }

    if (!targetImage.load(basePath + "images/2.png")) {
        qDebug() << "无法加载2.png，路径:" << basePath + "images/2.png";
    } else {
        qDebug() << "成功加载2.png";
    }



    if (!boxImage.load(basePath + "images/4.png")) {
        qDebug() << "无法加载4.png，路径:" << basePath + "images/4.png";
    } else {
        qDebug() << "成功加载4.png";
    }

    if (!outsideImage.load(basePath + "images/5.png")) {
        qDebug() << "无法加载5.png，路径:" << basePath + "images/5.png";
    } else {
        qDebug() << "成功加载5.png";
    }

    if (!targetBoxImage.load(basePath + "images/6.png")) {
        qDebug() << "无法加载6.png，路径:" << basePath + "images/6.png";
    } else {
        qDebug() << "成功加载6.png";
    }

    // 加载玩家方向图片
    if(!playerUp.load(basePath + "images/up.png")){
        qDebug() << "无法加载up.png，路径:" << basePath + "images/up.png";
    }else{
        qDebug() << "成功加载up.png";
    }

    if(!playerDown.load(basePath + "images/down.png")){
        qDebug() << "无法加载down.png，路径:" << basePath + "images/down.png";
    }else{
        qDebug() << "成功加载down.png";
    }

    if(!playerLeft.load(basePath + "images/left.png")){
        qDebug() << "无法加载left.png，路径:" << basePath + "images/left.png";
    }else{
        qDebug() << "成功加载left.png";
    }

    if(!playerRight.load(basePath + "images/right.png")){
        qDebug() << "无法加载right.png，路径:" << basePath + "images/right.png";
    }else{
        qDebug() << "成功加载right.png";
    }

}

MainWidget::~MainWidget()
{
    delete ui;
}

int MainWidget::LoadMapsFunc()
{
    // 使用相对路径
    QDir dir(QCoreApplication::applicationDirPath());

    // 如果程序在build/debug或build/release目录中，需要向上两级
    if (dir.dirName() == "debug" || dir.dirName() == "release") {
        dir.cdUp();  // 到Desktop_Qt_6_9_1_MinGW_64_bit-Debug目录
        dir.cdUp();  // 到build目录
        dir.cdUp();  // 到项目根目录 PushBoxGames
    }

    QString maps_dir = dir.absolutePath() + "/maps/" + QString::number(iM_Maps) + ".map";
    qDebug() << "尝试加载地图文件:" << maps_dir;

    QFile qFiles(maps_dir);
    if(!qFiles.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开地图文件:" << maps_dir;
        return -1;
    }

    qDebug() << "成功加载地图文件:" << maps_dir;

    Maps_pos.clear();
    int i_int = 0;

    while(!qFiles.atEnd() && i_int < 12)
    {
        QByteArray data = qFiles.readLine();
        QString line = data;
        // 移除换行符
        line = line.trimmed();
        QStringList strList = line.split(' ');

        for(int j_int = 0; j_int < 12 && j_int < strList.size(); j_int++)
        {
            QString strNum = strList.at(j_int);
            bool ok;
            int value = strNum.toInt(&ok);

            if(ok)
            {
                Maps_Array[i_int][j_int] = value;
                Maps_Array_Backup[i_int][j_int] = value;

                if(value == 3) // 玩家位置
                {
                    iPpeople_pos[0] = i_int;
                    iPpeople_pos[1] = j_int;
                }

                if(value == 2) // 目的地
                {
                    Maps_pos.append(i_int);
                    Maps_pos.append(j_int);
                }
            }
            else
            {
                Maps_Array[i_int][j_int] = 5;
                Maps_Array_Backup[i_int][j_int] = 5;
            }
        }
        i_int++;
    }

    for(; i_int < 12; i_int++)
    {
        for(int j_int = 0; j_int < 12; j_int++)
        {
            Maps_Array[i_int][j_int] = 5;
            Maps_Array_Backup[i_int][j_int] = 5;
        }
    }

    WinGame_Flags = 0;
    update();

    return 0;
}


void MainWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制游戏区域背景
    painter.fillRect(50, 50, 500, 500, QColor(200, 200, 200));

    DrawGameMap(&painter);

    // 绘制标题
    painter.setPen(QColor(0, 0, 0));
    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(250, 30, "推箱子1.0");

    // 显示当前关卡
    painter.setFont(QFont("Arial", 14));
    painter.drawText(440, 75, QString("当前关卡: %1").arg(iM_Maps));
}

void MainWidget::DrawPlayer(QPainter *painter, int x, int y, int cellSize)
{

    switch(playerDirection)
    {
    case 0: // 上
        if(!playerUp.isNull()) {
            painter->drawPixmap(x, y, cellSize, cellSize, playerUp);
        } else {
            painter->setBrush(QColor(0, 0, 255));
            painter->drawEllipse(x + 5, y + 5, cellSize - 10, cellSize - 10);
        }
        break;
    case 1: // 下
        if(!playerDown.isNull()) {
            painter->drawPixmap(x, y, cellSize, cellSize, playerDown);
        } else {
            painter->setBrush(QColor(0, 0, 255));
            painter->drawEllipse(x + 5, y + 5, cellSize - 10, cellSize - 10);
        }
        break;
    case 2: // 左
        if(!playerLeft.isNull()) {
            painter->drawPixmap(x, y, cellSize, cellSize, playerLeft);
        } else {
            painter->setBrush(QColor(0, 0, 255));
            painter->drawEllipse(x + 5, y + 5, cellSize - 10, cellSize - 10);
        }
        break;
    case 3: // 右
        if(!playerRight.isNull()) {
            painter->drawPixmap(x, y, cellSize, cellSize, playerRight);
        } else {
            painter->setBrush(QColor(0, 0, 255));
            painter->drawEllipse(x + 5, y + 5, cellSize - 10, cellSize - 10);
        }
        break;
    }
}

void MainWidget::DrawGameMap(QPainter *painter)
{
    int cellSize = 42;
    int offsetX = 50;
    int offsetY = 50;

    for(int i = 0; i < 12; i++)
    {
        for(int j = 0; j < 12; j++)
        {
            int x = offsetX + j * cellSize;
            int y = offsetY + i * cellSize;
            int cellValue = Maps_Array[i][j];

            // 使用图片绘制各个元素
            switch(cellValue)
            {
            case 0: // 空地 - 绿色背景
                if(!groundImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, groundImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(0, 255, 0));
                }
                break;

            case 1: // 墙 - 砖墙
                if(!wallImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, wallImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(100, 100, 100));
                }
                break;

            case 2: // 目的地 - 红色圆形
                if(!targetImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, targetImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(255, 200, 200));
                    painter->setBrush(QColor(255, 0, 0));
                    painter->drawEllipse(x + 10, y + 10, cellSize - 20, cellSize - 20);
                }
                break;

            case 3: // 玩家 - 戴安全帽的工人
                // 先绘制背景
                if(!groundImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, groundImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(0, 255, 0));
                }

                // 再绘制玩家 - 分别检查各个方向图片
                DrawPlayer(painter, x, y, cellSize);
                break;

            case 4: // 箱子 - 红色带X的箱子
                // 先绘制背景
                if(!groundImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, groundImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(0, 255, 0));
                }
                // 再绘制箱子
                if(!boxImage.isNull()) {
                    painter->drawPixmap(x + 5, y + 5, cellSize - 10, cellSize - 10, boxImage);
                } else {
                    painter->setBrush(QColor(255, 0, 0));
                    painter->drawRect(x + 5, y + 5, cellSize - 10, cellSize - 10);
                }
                break;

            case 5: // 地图外 - 泥土纹理
                if(!outsideImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, outsideImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(150, 100, 50));
                }
                break;

            case 6: // 箱子在目的地上
                if(!targetBoxImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, targetBoxImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(100, 100, 100));
                }
                break;

            case 7: // 玩家在目的地上
                // 先绘制目的地背景
                if(!targetImage.isNull()) {
                    painter->drawPixmap(x, y, cellSize, cellSize, targetImage);
                } else {
                    painter->fillRect(x, y, cellSize, cellSize, QColor(255, 200, 200));
                }

                // 再绘制玩家 - 分别检查各个方向图片
                DrawPlayer(painter, x, y, cellSize);
                break;
            }

            // 绘制网格线
            if(cellValue != 5) {
                painter->setPen(QColor(200, 200, 200, 100));
                painter->drawRect(x, y, cellSize, cellSize);
            }
        }
    }
}

// 修改MovePlayer函数，箱子到达目的地后变成墙
void MainWidget::MovePlayer(int dx, int dy)
{
    int newX = iPpeople_pos[0] + dx;
    int newY = iPpeople_pos[1] + dy;

    if(!IsValidPosition(newX, newY))
        return;

    if(Maps_Array[newX][newY] == 1) // 墙
        return;

    int currentPlayerState = Maps_Array[iPpeople_pos[0]][iPpeople_pos[1]];

    // 如果是箱子
    if(Maps_Array[newX][newY] == 4 || Maps_Array[newX][newY] == 6)
    {
        int boxNewX = newX + dx;
        int boxNewY = newY + dy;

        if(!IsValidPosition(boxNewX, boxNewY))
            return;

        // 检查箱子移动的位置是否可移动
        if(Maps_Array[boxNewX][boxNewY] != 0 && Maps_Array[boxNewX][boxNewY] != 2)
            return;

        // 移动箱子
        if(Maps_Array[boxNewX][boxNewY] == 2) {
            // 箱子移动到目的地，变成墙（状态6）
            Maps_Array[boxNewX][boxNewY] = 6;
        } else {
            Maps_Array[boxNewX][boxNewY] = 4;
        }

        // 更新原箱子位置
        if(Maps_Array[newX][newY] == 6) {
            Maps_Array[newX][newY] = 2;
        } else {
            Maps_Array[newX][newY] = 0;
        }
    }

    // 移动玩家
    int oldX = iPpeople_pos[0];
    int oldY = iPpeople_pos[1];

    // 更新玩家新位置
    if(Maps_Array[newX][newY] == 2) {
        Maps_Array[newX][newY] = 7;
    } else {
        Maps_Array[newX][newY] = 3;
    }

    // 更新玩家原位置
    if(currentPlayerState == 7) {
        Maps_Array[oldX][oldY] = 2;
    } else {
        Maps_Array[oldX][oldY] = 0;
    }

    iPpeople_pos[0] = newX;
    iPpeople_pos[1] = newY;

    update();
}

// 其他函数保持不变...
bool MainWidget::IsValidPosition(int x, int y)
{
    if(x < 0 || x >= 12 || y < 0 || y >= 12)
        return false;
    return (Maps_Array[x][y] != 5);
}

void MainWidget::keyPressEvent(QKeyEvent *event)
{
    if(WinGame_Flags) return;

    int dx = 0, dy = 0;

    switch(event->key())
    {
    case Qt::Key_Up:
    case Qt::Key_W:
        dx = -1;
        playerDirection = 0; // 上面向
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        dx = 1;
        playerDirection = 1; // 下面向
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        dy = -1;
        playerDirection = 2; // 左面向
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        dy = 1;
        playerDirection = 3; // 右面向
        break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }

    MovePlayer(dx, dy);

    if(CheckWin())
    {
        WinGame_Flags = 1;
        showToast(QString("恭喜通过第%1关！").arg(iM_Maps), 2000); // 显示2秒
    }
}

bool MainWidget::CheckWin()
{
    // 检查是否所有箱子都变成了墙（状态6）
    for(int i = 0; i < Maps_pos.size(); i += 2)
    {
        int x = Maps_pos[i];
        int y = Maps_pos[i+1];

        // 目的地应该有已完成的箱子（状态6）
        if(Maps_Array[x][y] != 6)
            return false;
    }
    return true;
}

void MainWidget::on_pushButton_GameRestart_clicked()
{
    RestartLevel();
}

void MainWidget::on_pushButton_Nextlevel_clicked()
{
    NextLevel();
}

void MainWidget::RestartLevel()
{
    for(int i = 0; i < 12; i++)
    {
        for(int j = 0; j < 12; j++)
        {
            Maps_Array[i][j] = Maps_Array_Backup[i][j];
            if(Maps_Array[i][j] == 3)
            {
                iPpeople_pos[0] = i;
                iPpeople_pos[1] = j;
            }
        }
    }

    // 重置玩家方向为默认（向下）
    playerDirection = 1;

    WinGame_Flags = 0;
    update();
}

void MainWidget::NextLevel()
{
    qDebug() << "当前关卡:" << iM_Maps << "，准备切换到下一关";

    iM_Maps++;

    qDebug() << "切换后关卡:" << iM_Maps;

    if(LoadMapsFunc() != 0)
    {
        qDebug() << "关卡" << iM_Maps << "加载失败，回到第一关";

        iM_Maps = 1;
        LoadMapsFunc();
        QMessageBox::information(this, "提示", "已经是最后一关，回到第一关！");
    }
    else
    {
        qDebug() << "成功切换到关卡:" << iM_Maps;
    }

    // 重置玩家方向为默认（向下）
    playerDirection = 1;
}

// 创建自定义Toast组件
void MainWidget::showToast(const QString& message, int duration)
{
    QLabel* toast = new QLabel(this);
    toast->setText(message);
    toast->setStyleSheet(
        "background-color: rgba(0,0,0,200); color: white; padding: 10px; "
        "border-radius: 5px; font-size: 14px;"
        );
    toast->setAlignment(Qt::AlignCenter);

    // 居中显示
    toast->adjustSize();
    toast->move((width() - toast->width()) / 2, height() / 4);
    toast->raise(); // 置顶显示
    toast->show();

    // 设置淡出动画
    QPropertyAnimation* animation = new QPropertyAnimation(toast, "windowOpacity");
    animation->setDuration(500);
    animation->setStartValue(1);
    animation->setEndValue(0);
    animation->setEasingCurve(QEasingCurve::OutCubic);

    // 定时关闭
    QTimer::singleShot(duration, this, [toast, animation]() {
        animation->start();
        QObject::connect(animation, &QPropertyAnimation::finished, toast, &QLabel::deleteLater);
    });
}

