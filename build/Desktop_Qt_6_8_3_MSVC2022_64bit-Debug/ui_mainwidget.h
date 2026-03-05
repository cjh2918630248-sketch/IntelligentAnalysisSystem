/********************************************************************************
** Form generated from reading UI file 'mainwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWIDGET_H
#define UI_MAINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWidget
{
public:
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QWidget *widget_left;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_5;
    QHBoxLayout *horizontalLayout_4;
    QVBoxLayout *verticalLayout_12;
    QLabel *label;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_3;
    QLineEdit *lineEdit;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_4;
    QLineEdit *lineEdit_2;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_5;
    QLineEdit *lineEdit_3;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_6;
    QLineEdit *lineEdit_4;
    QVBoxLayout *verticalLayout_6;
    QLabel *label_7;
    QLineEdit *lineEdit_5;
    QVBoxLayout *verticalLayout_7;
    QLabel *label_8;
    QLineEdit *lineEdit_6;
    QVBoxLayout *verticalLayout_8;
    QLabel *label_9;
    QLineEdit *lineEdit_7;
    QVBoxLayout *verticalLayout_9;
    QLabel *label_10;
    QLineEdit *lineEdit_8;
    QVBoxLayout *verticalLayout_10;
    QLabel *label_11;
    QLineEdit *lineEdit_9;
    QVBoxLayout *verticalLayout_11;
    QLabel *label_12;
    QLineEdit *lineEdit_10;
    QSpacerItem *horizontalSpacer_3;
    QVBoxLayout *verticalLayout;
    QWidget *widget_rightTop;
    QWidget *layoutWidget2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *btnSave;
    QPushButton *btnClear;
    QPushButton *btnSelect;
    QPushButton *btnQuit;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_14;
    QLabel *label_15;
    QWidget *layoutWidget3;
    QHBoxLayout *horizontalLayout_8;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_16;
    QPushButton *btnRemoveThermocouple;
    QPushButton *btnAddThermocouple;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_17;
    QLineEdit *lineEdit_VPipeNum;
    QWidget *layoutWidget4;
    QVBoxLayout *verticalLayout_17;
    QLabel *label_13;
    QHBoxLayout *horizontalLayout_9;
    QPushButton *btnAddRiseThermocouple;
    QPushButton *btnRemoveRiseThermocouple;
    QGridLayout *gridLayout;
    QLabel *label_18;
    QVBoxLayout *verticalLayout_13;
    QLabel *label_19;
    QLineEdit *lineEdit_12;
    QVBoxLayout *verticalLayout_14;
    QLabel *label_20;
    QLineEdit *lineEdit_13;
    QVBoxLayout *verticalLayout_15;
    QLabel *label_21;
    QLineEdit *lineEdit_14;
    QVBoxLayout *verticalLayout_16;
    QLabel *label_22;
    QLineEdit *lineEdit_15;
    QWidget *layoutWidget5;
    QHBoxLayout *GraphicView;
    QPushButton *showChartBtn;
    QPushButton *hideChartBtn;
    QWidget *widget_editThermocouple;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *hLayout_newThermocouple;
    QWidget *widget_rightBottom;

    void setupUi(QWidget *MainWidget)
    {
        if (MainWidget->objectName().isEmpty())
            MainWidget->setObjectName("MainWidget");
        MainWidget->resize(1064, 850);
        layoutWidget = new QWidget(MainWidget);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(9, 9, 1016, 810));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        widget_left = new QWidget(layoutWidget);
        widget_left->setObjectName("widget_left");
        widget_left->setMinimumSize(QSize(200, 800));
        widget_left->setMaximumSize(QSize(150, 800));
        widget_left->setStyleSheet(QString::fromUtf8(""));
        layoutWidget1 = new QWidget(widget_left);
        layoutWidget1->setObjectName("layoutWidget1");
        layoutWidget1->setGeometry(QRect(10, 0, 174, 542));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        verticalLayout_12 = new QVBoxLayout();
        verticalLayout_12->setObjectName("verticalLayout_12");
        label = new QLabel(layoutWidget1);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);

        verticalLayout_12->addWidget(label);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        label_3 = new QLabel(layoutWidget1);
        label_3->setObjectName("label_3");
        label_3->setMinimumSize(QSize(100, 0));
        label_3->setMaximumSize(QSize(100, 16777215));

        verticalLayout_2->addWidget(label_3);

        lineEdit = new QLineEdit(layoutWidget1);
        lineEdit->setObjectName("lineEdit");

        verticalLayout_2->addWidget(lineEdit);


        verticalLayout_12->addLayout(verticalLayout_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_4 = new QLabel(layoutWidget1);
        label_4->setObjectName("label_4");

        verticalLayout_3->addWidget(label_4);

        lineEdit_2 = new QLineEdit(layoutWidget1);
        lineEdit_2->setObjectName("lineEdit_2");

        verticalLayout_3->addWidget(lineEdit_2);


        verticalLayout_12->addLayout(verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        label_5 = new QLabel(layoutWidget1);
        label_5->setObjectName("label_5");

        verticalLayout_4->addWidget(label_5);

        lineEdit_3 = new QLineEdit(layoutWidget1);
        lineEdit_3->setObjectName("lineEdit_3");

        verticalLayout_4->addWidget(lineEdit_3);


        verticalLayout_12->addLayout(verticalLayout_4);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        label_6 = new QLabel(layoutWidget1);
        label_6->setObjectName("label_6");

        verticalLayout_5->addWidget(label_6);

        lineEdit_4 = new QLineEdit(layoutWidget1);
        lineEdit_4->setObjectName("lineEdit_4");

        verticalLayout_5->addWidget(lineEdit_4);


        verticalLayout_12->addLayout(verticalLayout_5);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        label_7 = new QLabel(layoutWidget1);
        label_7->setObjectName("label_7");

        verticalLayout_6->addWidget(label_7);

        lineEdit_5 = new QLineEdit(layoutWidget1);
        lineEdit_5->setObjectName("lineEdit_5");

        verticalLayout_6->addWidget(lineEdit_5);


        verticalLayout_12->addLayout(verticalLayout_6);

        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");
        label_8 = new QLabel(layoutWidget1);
        label_8->setObjectName("label_8");
        label_8->setMinimumSize(QSize(100, 0));
        label_8->setMaximumSize(QSize(100, 16777215));

        verticalLayout_7->addWidget(label_8);

        lineEdit_6 = new QLineEdit(layoutWidget1);
        lineEdit_6->setObjectName("lineEdit_6");

        verticalLayout_7->addWidget(lineEdit_6);


        verticalLayout_12->addLayout(verticalLayout_7);

        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName("verticalLayout_8");
        label_9 = new QLabel(layoutWidget1);
        label_9->setObjectName("label_9");
        label_9->setMinimumSize(QSize(120, 0));
        label_9->setMaximumSize(QSize(120, 16777215));

        verticalLayout_8->addWidget(label_9);

        lineEdit_7 = new QLineEdit(layoutWidget1);
        lineEdit_7->setObjectName("lineEdit_7");

        verticalLayout_8->addWidget(lineEdit_7);


        verticalLayout_12->addLayout(verticalLayout_8);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setObjectName("verticalLayout_9");
        label_10 = new QLabel(layoutWidget1);
        label_10->setObjectName("label_10");
        label_10->setMinimumSize(QSize(120, 0));
        label_10->setMaximumSize(QSize(120, 16777215));

        verticalLayout_9->addWidget(label_10);

        lineEdit_8 = new QLineEdit(layoutWidget1);
        lineEdit_8->setObjectName("lineEdit_8");

        verticalLayout_9->addWidget(lineEdit_8);


        verticalLayout_12->addLayout(verticalLayout_9);

        verticalLayout_10 = new QVBoxLayout();
        verticalLayout_10->setObjectName("verticalLayout_10");
        label_11 = new QLabel(layoutWidget1);
        label_11->setObjectName("label_11");
        label_11->setMinimumSize(QSize(120, 0));
        label_11->setMaximumSize(QSize(120, 16777215));

        verticalLayout_10->addWidget(label_11);

        lineEdit_9 = new QLineEdit(layoutWidget1);
        lineEdit_9->setObjectName("lineEdit_9");

        verticalLayout_10->addWidget(lineEdit_9);


        verticalLayout_12->addLayout(verticalLayout_10);

        verticalLayout_11 = new QVBoxLayout();
        verticalLayout_11->setObjectName("verticalLayout_11");
        label_12 = new QLabel(layoutWidget1);
        label_12->setObjectName("label_12");
        label_12->setMinimumSize(QSize(120, 0));
        label_12->setMaximumSize(QSize(120, 16777215));

        verticalLayout_11->addWidget(label_12);

        lineEdit_10 = new QLineEdit(layoutWidget1);
        lineEdit_10->setObjectName("lineEdit_10");

        verticalLayout_11->addWidget(lineEdit_10);


        verticalLayout_12->addLayout(verticalLayout_11);


        horizontalLayout_4->addLayout(verticalLayout_12);


        horizontalLayout_5->addLayout(horizontalLayout_4);

        horizontalSpacer_3 = new QSpacerItem(50, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        horizontalLayout->addWidget(widget_left);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        widget_rightTop = new QWidget(layoutWidget);
        widget_rightTop->setObjectName("widget_rightTop");
        widget_rightTop->setMinimumSize(QSize(800, 500));
        widget_rightTop->setMaximumSize(QSize(800, 500));
        widget_rightTop->setStyleSheet(QString::fromUtf8(""));
        layoutWidget2 = new QWidget(widget_rightTop);
        layoutWidget2->setObjectName("layoutWidget2");
        layoutWidget2->setGeometry(QRect(10, 10, 480, 27));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget2);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(layoutWidget2);
        label_2->setObjectName("label_2");
        label_2->setMinimumSize(QSize(200, 20));
        label_2->setMaximumSize(QSize(200, 20));
        label_2->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);

        horizontalLayout_3->addWidget(label_2);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        btnSave = new QPushButton(layoutWidget2);
        btnSave->setObjectName("btnSave");
        btnSave->setMinimumSize(QSize(40, 20));
        btnSave->setMaximumSize(QSize(40, 20));

        horizontalLayout_2->addWidget(btnSave);

        btnClear = new QPushButton(layoutWidget2);
        btnClear->setObjectName("btnClear");
        btnClear->setMinimumSize(QSize(40, 20));
        btnClear->setMaximumSize(QSize(40, 20));

        horizontalLayout_2->addWidget(btnClear);

        btnSelect = new QPushButton(layoutWidget2);
        btnSelect->setObjectName("btnSelect");
        btnSelect->setMinimumSize(QSize(40, 20));
        btnSelect->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_2->addWidget(btnSelect);

        btnQuit = new QPushButton(layoutWidget2);
        btnQuit->setObjectName("btnQuit");
        btnQuit->setMinimumSize(QSize(40, 20));
        btnQuit->setMaximumSize(QSize(40, 20));

        horizontalLayout_2->addWidget(btnQuit);


        horizontalLayout_3->addLayout(horizontalLayout_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);

        label_14 = new QLabel(widget_rightTop);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(220, 150, 54, 16));
        label_15 = new QLabel(widget_rightTop);
        label_15->setObjectName("label_15");
        label_15->setGeometry(QRect(420, 150, 54, 16));
        layoutWidget3 = new QWidget(widget_rightTop);
        layoutWidget3->setObjectName("layoutWidget3");
        layoutWidget3->setGeometry(QRect(10, 50, 353, 27));
        horizontalLayout_8 = new QHBoxLayout(layoutWidget3);
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        horizontalLayout_8->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        label_16 = new QLabel(layoutWidget3);
        label_16->setObjectName("label_16");
        label_16->setMaximumSize(QSize(75, 16777215));
        label_16->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_6->addWidget(label_16);

        btnRemoveThermocouple = new QPushButton(layoutWidget3);
        btnRemoveThermocouple->setObjectName("btnRemoveThermocouple");
        btnRemoveThermocouple->setMinimumSize(QSize(15, 0));
        btnRemoveThermocouple->setMaximumSize(QSize(15, 16777215));
        btnRemoveThermocouple->setCheckable(false);

        horizontalLayout_6->addWidget(btnRemoveThermocouple);

        btnAddThermocouple = new QPushButton(layoutWidget3);
        btnAddThermocouple->setObjectName("btnAddThermocouple");
        btnAddThermocouple->setMinimumSize(QSize(15, 0));
        btnAddThermocouple->setMaximumSize(QSize(15, 16777215));

        horizontalLayout_6->addWidget(btnAddThermocouple);


        horizontalLayout_8->addLayout(horizontalLayout_6);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_4);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        label_17 = new QLabel(layoutWidget3);
        label_17->setObjectName("label_17");
        label_17->setMinimumSize(QSize(75, 0));
        label_17->setMaximumSize(QSize(75, 16777215));

        horizontalLayout_7->addWidget(label_17);

        lineEdit_VPipeNum = new QLineEdit(layoutWidget3);
        lineEdit_VPipeNum->setObjectName("lineEdit_VPipeNum");

        horizontalLayout_7->addWidget(lineEdit_VPipeNum);


        horizontalLayout_8->addLayout(horizontalLayout_7);

        layoutWidget4 = new QWidget(widget_rightTop);
        layoutWidget4->setObjectName("layoutWidget4");
        layoutWidget4->setGeometry(QRect(20, 150, 171, 177));
        verticalLayout_17 = new QVBoxLayout(layoutWidget4);
        verticalLayout_17->setObjectName("verticalLayout_17");
        verticalLayout_17->setContentsMargins(0, 0, 0, 0);
        label_13 = new QLabel(layoutWidget4);
        label_13->setObjectName("label_13");
        label_13->setAlignment(Qt::AlignmentFlag::AlignHCenter|Qt::AlignmentFlag::AlignTop);

        verticalLayout_17->addWidget(label_13);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        btnAddRiseThermocouple = new QPushButton(layoutWidget4);
        btnAddRiseThermocouple->setObjectName("btnAddRiseThermocouple");
        btnAddRiseThermocouple->setMinimumSize(QSize(15, 0));
        btnAddRiseThermocouple->setMaximumSize(QSize(15, 16777215));

        horizontalLayout_9->addWidget(btnAddRiseThermocouple);

        btnRemoveRiseThermocouple = new QPushButton(layoutWidget4);
        btnRemoveRiseThermocouple->setObjectName("btnRemoveRiseThermocouple");
        btnRemoveRiseThermocouple->setMinimumSize(QSize(15, 0));
        btnRemoveRiseThermocouple->setMaximumSize(QSize(15, 16777215));
        btnRemoveRiseThermocouple->setCheckable(false);

        horizontalLayout_9->addWidget(btnRemoveRiseThermocouple);


        verticalLayout_17->addLayout(horizontalLayout_9);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label_18 = new QLabel(layoutWidget4);
        label_18->setObjectName("label_18");
        label_18->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label_18, 0, 0, 1, 1);

        verticalLayout_13 = new QVBoxLayout();
        verticalLayout_13->setObjectName("verticalLayout_13");
        label_19 = new QLabel(layoutWidget4);
        label_19->setObjectName("label_19");
        label_19->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_13->addWidget(label_19);

        lineEdit_12 = new QLineEdit(layoutWidget4);
        lineEdit_12->setObjectName("lineEdit_12");

        verticalLayout_13->addWidget(lineEdit_12);


        gridLayout->addLayout(verticalLayout_13, 1, 0, 1, 1);

        verticalLayout_14 = new QVBoxLayout();
        verticalLayout_14->setObjectName("verticalLayout_14");
        label_20 = new QLabel(layoutWidget4);
        label_20->setObjectName("label_20");
        label_20->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_14->addWidget(label_20);

        lineEdit_13 = new QLineEdit(layoutWidget4);
        lineEdit_13->setObjectName("lineEdit_13");

        verticalLayout_14->addWidget(lineEdit_13);


        gridLayout->addLayout(verticalLayout_14, 1, 1, 1, 2);

        verticalLayout_15 = new QVBoxLayout();
        verticalLayout_15->setObjectName("verticalLayout_15");
        label_21 = new QLabel(layoutWidget4);
        label_21->setObjectName("label_21");
        label_21->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_15->addWidget(label_21);

        lineEdit_14 = new QLineEdit(layoutWidget4);
        lineEdit_14->setObjectName("lineEdit_14");

        verticalLayout_15->addWidget(lineEdit_14);


        gridLayout->addLayout(verticalLayout_15, 2, 0, 1, 2);

        verticalLayout_16 = new QVBoxLayout();
        verticalLayout_16->setObjectName("verticalLayout_16");
        label_22 = new QLabel(layoutWidget4);
        label_22->setObjectName("label_22");
        label_22->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_16->addWidget(label_22);

        lineEdit_15 = new QLineEdit(layoutWidget4);
        lineEdit_15->setObjectName("lineEdit_15");

        verticalLayout_16->addWidget(lineEdit_15);


        gridLayout->addLayout(verticalLayout_16, 2, 2, 1, 1);


        verticalLayout_17->addLayout(gridLayout);

        layoutWidget5 = new QWidget(widget_rightTop);
        layoutWidget5->setObjectName("layoutWidget5");
        layoutWidget5->setGeometry(QRect(630, 50, 128, 25));
        GraphicView = new QHBoxLayout(layoutWidget5);
        GraphicView->setObjectName("GraphicView");
        GraphicView->setContentsMargins(0, 0, 0, 0);
        showChartBtn = new QPushButton(layoutWidget5);
        showChartBtn->setObjectName("showChartBtn");
        showChartBtn->setMinimumSize(QSize(60, 0));
        showChartBtn->setMaximumSize(QSize(60, 16777215));

        GraphicView->addWidget(showChartBtn);

        hideChartBtn = new QPushButton(layoutWidget5);
        hideChartBtn->setObjectName("hideChartBtn");
        hideChartBtn->setMinimumSize(QSize(60, 0));
        hideChartBtn->setMaximumSize(QSize(60, 16777215));
        hideChartBtn->setCheckable(false);

        GraphicView->addWidget(hideChartBtn);

        widget_editThermocouple = new QWidget(widget_rightTop);
        widget_editThermocouple->setObjectName("widget_editThermocouple");
        widget_editThermocouple->setGeometry(QRect(20, 80, 500, 60));
        widget_editThermocouple->setMinimumSize(QSize(500, 60));
        widget_editThermocouple->setMaximumSize(QSize(500, 60));
        horizontalLayoutWidget = new QWidget(widget_editThermocouple);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(10, 10, 481, 41));
        hLayout_newThermocouple = new QHBoxLayout(horizontalLayoutWidget);
        hLayout_newThermocouple->setObjectName("hLayout_newThermocouple");
        hLayout_newThermocouple->setContentsMargins(0, 0, 0, 0);

        verticalLayout->addWidget(widget_rightTop);

        widget_rightBottom = new QWidget(layoutWidget);
        widget_rightBottom->setObjectName("widget_rightBottom");
        widget_rightBottom->setMinimumSize(QSize(800, 300));
        widget_rightBottom->setMaximumSize(QSize(800, 300));
        widget_rightBottom->setStyleSheet(QString::fromUtf8(""));

        verticalLayout->addWidget(widget_rightBottom);


        horizontalLayout->addLayout(verticalLayout);


        retranslateUi(MainWidget);

        QMetaObject::connectSlotsByName(MainWidget);
    } // setupUi

    void retranslateUi(QWidget *MainWidget)
    {
        MainWidget->setWindowTitle(QCoreApplication::translate("MainWidget", "MainWidget", nullptr));
        label->setText(QCoreApplication::translate("MainWidget", "\345\217\202\346\225\260\350\256\276\347\275\256", nullptr));
        label_3->setText(QCoreApplication::translate("MainWidget", "\345\215\207\346\270\251\345\211\215\350\242\213\345\206\205\345\216\213\346\240\207\345\207\206", nullptr));
        label_4->setText(QCoreApplication::translate("MainWidget", "\345\233\272\345\214\226\350\277\207\347\250\213\350\242\213\345\206\205\345\216\213\346\240\207\345\207\206", nullptr));
        label_5->setText(QCoreApplication::translate("MainWidget", "\347\273\223\346\235\237\346\270\251\345\272\246\346\234\200\345\244\247\345\200\274", nullptr));
        label_6->setText(QCoreApplication::translate("MainWidget", "\346\227\266\351\227\264\351\227\264\351\232\224", nullptr));
        lineEdit_4->setText(QCoreApplication::translate("MainWidget", "10", nullptr));
        label_7->setText(QCoreApplication::translate("MainWidget", "\351\200\232\345\244\247\346\260\224\345\211\215\350\242\213\345\206\205\345\216\213", nullptr));
        label_8->setText(QCoreApplication::translate("MainWidget", "\351\200\232\345\244\247\346\260\224\345\220\216\351\246\226\344\270\252\347\275\220\345\216\213", nullptr));
        label_9->setText(QCoreApplication::translate("MainWidget", "\344\277\235\346\270\251\347\273\223\346\235\237\345\211\215\347\275\220\345\216\213\344\270\213\351\231\220", nullptr));
        label_10->setText(QCoreApplication::translate("MainWidget", "\344\277\235\346\270\251\347\273\223\346\235\237\345\211\215\347\275\220\345\216\213\344\270\212\351\231\220", nullptr));
        label_11->setText(QCoreApplication::translate("MainWidget", "\351\231\215\346\270\251\350\277\207\347\250\213\347\275\220\345\216\213\344\270\213\351\231\220", nullptr));
        label_12->setText(QCoreApplication::translate("MainWidget", "\351\231\215\346\270\251\350\277\207\347\250\213\347\275\220\345\216\213\344\270\212\351\231\220", nullptr));
        label_2->setText(QCoreApplication::translate("MainWidget", "\350\210\252\347\251\272\345\244\215\345\220\210\346\235\220\346\226\231\346\231\272\350\203\275\345\233\272\345\214\226\345\244\204\347\220\206\347\263\273\347\273\237", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWidget", "Save", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWidget", "Clear", nullptr));
        btnSelect->setText(QCoreApplication::translate("MainWidget", "Select", nullptr));
        btnQuit->setText(QCoreApplication::translate("MainWidget", "Quit", nullptr));
        label_14->setText(QCoreApplication::translate("MainWidget", "\344\277\235\346\270\251\346\256\265", nullptr));
        label_15->setText(QCoreApplication::translate("MainWidget", "\351\231\215\346\270\251\346\256\265", nullptr));
        label_16->setText(QCoreApplication::translate("MainWidget", "\347\203\255\347\224\265\345\201\266\346\250\241\345\235\227", nullptr));
        btnRemoveThermocouple->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        btnAddThermocouple->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        label_17->setText(QCoreApplication::translate("MainWidget", "\347\234\237\347\251\272\347\256\241\351\201\223\345\217\267", nullptr));
        label_13->setText(QCoreApplication::translate("MainWidget", "\345\215\207\346\270\251\346\256\265", nullptr));
        btnAddRiseThermocouple->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        btnRemoveRiseThermocouple->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        label_18->setText(QCoreApplication::translate("MainWidget", "1\346\256\265", nullptr));
        label_19->setText(QCoreApplication::translate("MainWidget", "\345\274\200\345\247\213\346\270\251\345\272\246", nullptr));
        label_20->setText(QCoreApplication::translate("MainWidget", "\347\273\223\346\235\237\346\270\251\345\272\246", nullptr));
        label_21->setText(QCoreApplication::translate("MainWidget", "\346\234\200\345\260\217\344\277\235\346\270\251\346\227\266\351\227\264", nullptr));
        label_22->setText(QCoreApplication::translate("MainWidget", "\346\234\200\345\244\247\344\277\235\346\270\251\346\227\266\351\227\264", nullptr));
        showChartBtn->setText(QCoreApplication::translate("MainWidget", "\346\230\276\347\244\272\345\233\276\350\241\250", nullptr));
        hideChartBtn->setText(QCoreApplication::translate("MainWidget", "\351\232\220\350\227\217\345\233\276\350\241\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWidget: public Ui_MainWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWIDGET_H
