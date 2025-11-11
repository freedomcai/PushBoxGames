#include "mainwidget.h"
#include "ui_mainwidget.h"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    this->setWindowTitle("推箱子1.0");
    this->setMinimumSize(750,600);
    this->setMaximumSize(750,600);

    ui->pushButton_GameRestart->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"  // 绿色背景
        "   border: 2px solid #45a049;"  // 边框
        "   border-radius: 10px;"        // 圆角
        "   color: white;"              // 文字颜色
        "   padding: 5px 15px;"         // 内边距
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"  // 悬停时深绿色
        "}"
        "QPushButton:pressed {"
        "   background-color: #3e8e41;"  // 按下时更深绿色
        "}"
    );
    ui->pushButton_Nextlevel->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"  // 绿色背景
        "   border: 2px solid #45a049;"  // 边框
        "   border-radius: 10px;"        // 圆角
        "   color: white;"              // 文字颜色
        "   padding: 5px 15px;"         // 内边距
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"  // 悬停时深绿色
        "}"
        "QPushButton:pressed {"
        "   background-color: #3e8e41;"  // 按下时更深绿色
        "}"
    );

    //导入地图
    if(LoadMapsFunc() != 0)
    {
        this->close();
    }
}

MainWidget::~MainWidget()
{
    delete ui;
}

int MainWidget::LoadMapsFunc() //读取游戏地图
{
    char maps_dir[20];
    sprintf(maps_dir,"://maps//%d.map",iM_Maps);

    QFile qFiles(maps_dir);
    if(!qFiles.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return -1;
    }

    Maps_pos.clear();
    int i_int = 0;

    while(!qFiles.atEnd())
    {
        QByteArray data = qFiles.readLine();
        QString line = data;
        QStringList strList = line.split(' ');

        for(int j_int = 0;j_int < 12;j_int++)
        {
            QString strNum = strList.at(j_int);
            Maps_Array[i_int][j_int] = strNum.toInt();

            if(Maps_Array[i_int][j_int] == 3)   //判断此元素是人
            {
                iPpeople_pos[0] = i_int;    //x 坐标
                iPpeople_pos[1] = j_int;    //y 坐标
            }

            if(Maps_Array[i_int][j_int] == 2)   //判断此元素是目的地
            {
                Maps_pos.append(i_int);
                Maps_pos.append(j_int);
            }
        }
        i_int++;
    }
    WinGame_Flags = 0;

    return 0;
}
