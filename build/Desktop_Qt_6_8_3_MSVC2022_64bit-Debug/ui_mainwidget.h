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
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWidget
{
public:
    QHBoxLayout *horizontalLayout;
    QScrollArea *scrollArea_params;
    QWidget *scrollContents_params;
    QVBoxLayout *verticalLayout_left;
    QLabel *label;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_3;
    QLineEdit *lineEdit_StandardPressure;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_4;
    QLineEdit *lineEdit_2;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_5;
    QLineEdit *lineEdit_endTempMax;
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
    QLineEdit *lineEdit_holdTmpPressureMin;
    QVBoxLayout *verticalLayout_9;
    QLabel *label_10;
    QLineEdit *lineEdit_holdTmpPressureMax;
    QVBoxLayout *verticalLayout_10;
    QLabel *label_11;
    QLineEdit *lineEdit_reduceTmpPressureMin;
    QVBoxLayout *verticalLayout_11;
    QLabel *label_12;
    QLineEdit *lineEdit_reduceTmpPressureMax;
    QSpacerItem *verticalSpacer_left;
    QVBoxLayout *verticalLayout_right;
    QWidget *widget_rightTop;
    QVBoxLayout *verticalLayout_rightTop;
    QHBoxLayout *horizontalLayout_row1;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer_title;
    QPushButton *btnSave;
    QPushButton *btnClear;
    QPushButton *btnSelect;
    QPushButton *btnQuit;
    QHBoxLayout *horizontalLayout_row2;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_16;
    QPushButton *btnRemoveThermocouple;
    QPushButton *btnAddThermocouple;
    QSpacerItem *horizontalSpacer_tc;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_17;
    QLineEdit *lineEdit_VPipeNum;
    QSpacerItem *horizontalSpacer_vpipe;
    QHBoxLayout *GraphicView;
    QPushButton *btnReport;
    QPushButton *showChartBtn;
    QPushButton *hideChartBtn;
    QWidget *widget_editThermocouple;
    QHBoxLayout *hLayout_newThermocouple;
    QHBoxLayout *horizontalLayout_row4;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_18;
    QPushButton *btnRemoveRisenTmp;
    QPushButton *btnAddRisenTmp;
    QSpacerItem *horizontalSpacer_5;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_14;
    QPushButton *btnRemoveHoldTmp;
    QPushButton *btnAddHoldTmp;
    QSpacerItem *horizontalSpacer_6;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_15;
    QPushButton *btnRemoveReduceTmp;
    QPushButton *btnAddReduceTmp;
    QHBoxLayout *horizontalLayout_row5;
    QScrollArea *scrollArea_RisenTmp;
    QWidget *scrollAreaWidgetContents;
    QScrollArea *scrollArea_HoldTmp;
    QWidget *scrollAreaWidgetContents_2;
    QScrollArea *scrollArea_ReduceTmp;
    QWidget *scrollAreaWidgetContents_3;
    QWidget *widget_rightBottom;
    QVBoxLayout *verticalLayout_rightBottom;
    QLabel *label_dataTable;
    QTableWidget *tableWidget_data;

    void setupUi(QWidget *MainWidget)
    {
        if (MainWidget->objectName().isEmpty())
            MainWidget->setObjectName("MainWidget");
        MainWidget->resize(1100, 860);
        MainWidget->setMinimumSize(QSize(900, 600));
        horizontalLayout = new QHBoxLayout(MainWidget);
#ifndef Q_OS_MAC
        horizontalLayout->setSpacing(6);
#endif
        horizontalLayout->setContentsMargins(8, 8, 8, 8);
        horizontalLayout->setObjectName("horizontalLayout");
        scrollArea_params = new QScrollArea(MainWidget);
        scrollArea_params->setObjectName("scrollArea_params");
        scrollArea_params->setMinimumSize(QSize(165, 0));
        scrollArea_params->setMaximumSize(QSize(165, 16777215));
        scrollArea_params->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        scrollArea_params->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        scrollArea_params->setWidgetResizable(true);
        scrollContents_params = new QWidget();
        scrollContents_params->setObjectName("scrollContents_params");
        scrollContents_params->setGeometry(QRect(0, 0, 163, 842));
        verticalLayout_left = new QVBoxLayout(scrollContents_params);
#ifndef Q_OS_MAC
        verticalLayout_left->setSpacing(6);
#endif
        verticalLayout_left->setContentsMargins(6, 6, 6, 6);
        verticalLayout_left->setObjectName("verticalLayout_left");
        label = new QLabel(scrollContents_params);
        label->setObjectName("label");

        verticalLayout_left->addWidget(label);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        label_3 = new QLabel(scrollContents_params);
        label_3->setObjectName("label_3");

        verticalLayout_2->addWidget(label_3);

        lineEdit_StandardPressure = new QLineEdit(scrollContents_params);
        lineEdit_StandardPressure->setObjectName("lineEdit_StandardPressure");

        verticalLayout_2->addWidget(lineEdit_StandardPressure);


        verticalLayout_left->addLayout(verticalLayout_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_4 = new QLabel(scrollContents_params);
        label_4->setObjectName("label_4");

        verticalLayout_3->addWidget(label_4);

        lineEdit_2 = new QLineEdit(scrollContents_params);
        lineEdit_2->setObjectName("lineEdit_2");

        verticalLayout_3->addWidget(lineEdit_2);


        verticalLayout_left->addLayout(verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        label_5 = new QLabel(scrollContents_params);
        label_5->setObjectName("label_5");

        verticalLayout_4->addWidget(label_5);

        lineEdit_endTempMax = new QLineEdit(scrollContents_params);
        lineEdit_endTempMax->setObjectName("lineEdit_endTempMax");

        verticalLayout_4->addWidget(lineEdit_endTempMax);


        verticalLayout_left->addLayout(verticalLayout_4);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        label_6 = new QLabel(scrollContents_params);
        label_6->setObjectName("label_6");

        verticalLayout_5->addWidget(label_6);

        lineEdit_4 = new QLineEdit(scrollContents_params);
        lineEdit_4->setObjectName("lineEdit_4");

        verticalLayout_5->addWidget(lineEdit_4);


        verticalLayout_left->addLayout(verticalLayout_5);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        label_7 = new QLabel(scrollContents_params);
        label_7->setObjectName("label_7");

        verticalLayout_6->addWidget(label_7);

        lineEdit_5 = new QLineEdit(scrollContents_params);
        lineEdit_5->setObjectName("lineEdit_5");

        verticalLayout_6->addWidget(lineEdit_5);


        verticalLayout_left->addLayout(verticalLayout_6);

        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");
        label_8 = new QLabel(scrollContents_params);
        label_8->setObjectName("label_8");

        verticalLayout_7->addWidget(label_8);

        lineEdit_6 = new QLineEdit(scrollContents_params);
        lineEdit_6->setObjectName("lineEdit_6");

        verticalLayout_7->addWidget(lineEdit_6);


        verticalLayout_left->addLayout(verticalLayout_7);

        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName("verticalLayout_8");
        label_9 = new QLabel(scrollContents_params);
        label_9->setObjectName("label_9");

        verticalLayout_8->addWidget(label_9);

        lineEdit_holdTmpPressureMin = new QLineEdit(scrollContents_params);
        lineEdit_holdTmpPressureMin->setObjectName("lineEdit_holdTmpPressureMin");

        verticalLayout_8->addWidget(lineEdit_holdTmpPressureMin);


        verticalLayout_left->addLayout(verticalLayout_8);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setObjectName("verticalLayout_9");
        label_10 = new QLabel(scrollContents_params);
        label_10->setObjectName("label_10");

        verticalLayout_9->addWidget(label_10);

        lineEdit_holdTmpPressureMax = new QLineEdit(scrollContents_params);
        lineEdit_holdTmpPressureMax->setObjectName("lineEdit_holdTmpPressureMax");

        verticalLayout_9->addWidget(lineEdit_holdTmpPressureMax);


        verticalLayout_left->addLayout(verticalLayout_9);

        verticalLayout_10 = new QVBoxLayout();
        verticalLayout_10->setObjectName("verticalLayout_10");
        label_11 = new QLabel(scrollContents_params);
        label_11->setObjectName("label_11");

        verticalLayout_10->addWidget(label_11);

        lineEdit_reduceTmpPressureMin = new QLineEdit(scrollContents_params);
        lineEdit_reduceTmpPressureMin->setObjectName("lineEdit_reduceTmpPressureMin");

        verticalLayout_10->addWidget(lineEdit_reduceTmpPressureMin);


        verticalLayout_left->addLayout(verticalLayout_10);

        verticalLayout_11 = new QVBoxLayout();
        verticalLayout_11->setObjectName("verticalLayout_11");
        label_12 = new QLabel(scrollContents_params);
        label_12->setObjectName("label_12");

        verticalLayout_11->addWidget(label_12);

        lineEdit_reduceTmpPressureMax = new QLineEdit(scrollContents_params);
        lineEdit_reduceTmpPressureMax->setObjectName("lineEdit_reduceTmpPressureMax");

        verticalLayout_11->addWidget(lineEdit_reduceTmpPressureMax);


        verticalLayout_left->addLayout(verticalLayout_11);

        verticalSpacer_left = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_left->addItem(verticalSpacer_left);

        scrollArea_params->setWidget(scrollContents_params);

        horizontalLayout->addWidget(scrollArea_params);

        verticalLayout_right = new QVBoxLayout();
        verticalLayout_right->setSpacing(6);
        verticalLayout_right->setObjectName("verticalLayout_right");
        widget_rightTop = new QWidget(MainWidget);
        widget_rightTop->setObjectName("widget_rightTop");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(widget_rightTop->sizePolicy().hasHeightForWidth());
        widget_rightTop->setSizePolicy(sizePolicy);
        widget_rightTop->setMinimumSize(QSize(0, 400));
        verticalLayout_rightTop = new QVBoxLayout(widget_rightTop);
#ifndef Q_OS_MAC
        verticalLayout_rightTop->setSpacing(6);
#endif
        verticalLayout_rightTop->setContentsMargins(6, 6, 6, 6);
        verticalLayout_rightTop->setObjectName("verticalLayout_rightTop");
        horizontalLayout_row1 = new QHBoxLayout();
        horizontalLayout_row1->setObjectName("horizontalLayout_row1");
        label_2 = new QLabel(widget_rightTop);
        label_2->setObjectName("label_2");

        horizontalLayout_row1->addWidget(label_2);

        horizontalSpacer_title = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_row1->addItem(horizontalSpacer_title);

        btnSave = new QPushButton(widget_rightTop);
        btnSave->setObjectName("btnSave");
        btnSave->setMinimumSize(QSize(70, 0));
        btnSave->setMaximumSize(QSize(70, 24));

        horizontalLayout_row1->addWidget(btnSave);

        btnClear = new QPushButton(widget_rightTop);
        btnClear->setObjectName("btnClear");
        btnClear->setMinimumSize(QSize(70, 0));
        btnClear->setMaximumSize(QSize(70, 24));

        horizontalLayout_row1->addWidget(btnClear);

        btnSelect = new QPushButton(widget_rightTop);
        btnSelect->setObjectName("btnSelect");
        btnSelect->setMinimumSize(QSize(70, 0));
        btnSelect->setMaximumSize(QSize(70, 24));

        horizontalLayout_row1->addWidget(btnSelect);

        btnQuit = new QPushButton(widget_rightTop);
        btnQuit->setObjectName("btnQuit");
        btnQuit->setMinimumSize(QSize(70, 0));
        btnQuit->setMaximumSize(QSize(70, 24));

        horizontalLayout_row1->addWidget(btnQuit);


        verticalLayout_rightTop->addLayout(horizontalLayout_row1);

        horizontalLayout_row2 = new QHBoxLayout();
        horizontalLayout_row2->setObjectName("horizontalLayout_row2");
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        label_16 = new QLabel(widget_rightTop);
        label_16->setObjectName("label_16");
        label_16->setMaximumSize(QSize(75, 16777215));
        label_16->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_6->addWidget(label_16);

        btnRemoveThermocouple = new QPushButton(widget_rightTop);
        btnRemoveThermocouple->setObjectName("btnRemoveThermocouple");
        btnRemoveThermocouple->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_6->addWidget(btnRemoveThermocouple);

        btnAddThermocouple = new QPushButton(widget_rightTop);
        btnAddThermocouple->setObjectName("btnAddThermocouple");
        btnAddThermocouple->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_6->addWidget(btnAddThermocouple);


        horizontalLayout_row2->addLayout(horizontalLayout_6);

        horizontalSpacer_tc = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_row2->addItem(horizontalSpacer_tc);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        label_17 = new QLabel(widget_rightTop);
        label_17->setObjectName("label_17");
        label_17->setMaximumSize(QSize(75, 16777215));

        horizontalLayout_7->addWidget(label_17);

        lineEdit_VPipeNum = new QLineEdit(widget_rightTop);
        lineEdit_VPipeNum->setObjectName("lineEdit_VPipeNum");
        lineEdit_VPipeNum->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_7->addWidget(lineEdit_VPipeNum);


        horizontalLayout_row2->addLayout(horizontalLayout_7);

        horizontalSpacer_vpipe = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_row2->addItem(horizontalSpacer_vpipe);

        GraphicView = new QHBoxLayout();
        GraphicView->setObjectName("GraphicView");
        btnReport = new QPushButton(widget_rightTop);
        btnReport->setObjectName("btnReport");
        btnReport->setMinimumSize(QSize(100, 0));
        btnReport->setMaximumSize(QSize(100, 16777215));

        GraphicView->addWidget(btnReport);

        showChartBtn = new QPushButton(widget_rightTop);
        showChartBtn->setObjectName("showChartBtn");
        showChartBtn->setMinimumSize(QSize(100, 0));
        showChartBtn->setMaximumSize(QSize(100, 16777215));

        GraphicView->addWidget(showChartBtn);

        hideChartBtn = new QPushButton(widget_rightTop);
        hideChartBtn->setObjectName("hideChartBtn");
        hideChartBtn->setMinimumSize(QSize(100, 0));
        hideChartBtn->setMaximumSize(QSize(100, 16777215));

        GraphicView->addWidget(hideChartBtn);


        horizontalLayout_row2->addLayout(GraphicView);


        verticalLayout_rightTop->addLayout(horizontalLayout_row2);

        widget_editThermocouple = new QWidget(widget_rightTop);
        widget_editThermocouple->setObjectName("widget_editThermocouple");
        widget_editThermocouple->setMinimumSize(QSize(0, 50));
        widget_editThermocouple->setMaximumSize(QSize(16777215, 50));
        hLayout_newThermocouple = new QHBoxLayout(widget_editThermocouple);
        hLayout_newThermocouple->setSpacing(4);
        hLayout_newThermocouple->setContentsMargins(2, 2, 2, 2);
        hLayout_newThermocouple->setObjectName("hLayout_newThermocouple");

        verticalLayout_rightTop->addWidget(widget_editThermocouple);

        horizontalLayout_row4 = new QHBoxLayout();
        horizontalLayout_row4->setObjectName("horizontalLayout_row4");
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        label_18 = new QLabel(widget_rightTop);
        label_18->setObjectName("label_18");

        horizontalLayout_9->addWidget(label_18);

        btnRemoveRisenTmp = new QPushButton(widget_rightTop);
        btnRemoveRisenTmp->setObjectName("btnRemoveRisenTmp");
        btnRemoveRisenTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_9->addWidget(btnRemoveRisenTmp);

        btnAddRisenTmp = new QPushButton(widget_rightTop);
        btnAddRisenTmp->setObjectName("btnAddRisenTmp");
        btnAddRisenTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_9->addWidget(btnAddRisenTmp);


        horizontalLayout_row4->addLayout(horizontalLayout_9);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_row4->addItem(horizontalSpacer_5);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        label_14 = new QLabel(widget_rightTop);
        label_14->setObjectName("label_14");

        horizontalLayout_10->addWidget(label_14);

        btnRemoveHoldTmp = new QPushButton(widget_rightTop);
        btnRemoveHoldTmp->setObjectName("btnRemoveHoldTmp");
        btnRemoveHoldTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_10->addWidget(btnRemoveHoldTmp);

        btnAddHoldTmp = new QPushButton(widget_rightTop);
        btnAddHoldTmp->setObjectName("btnAddHoldTmp");
        btnAddHoldTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_10->addWidget(btnAddHoldTmp);


        horizontalLayout_row4->addLayout(horizontalLayout_10);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_row4->addItem(horizontalSpacer_6);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        label_15 = new QLabel(widget_rightTop);
        label_15->setObjectName("label_15");

        horizontalLayout_11->addWidget(label_15);

        btnRemoveReduceTmp = new QPushButton(widget_rightTop);
        btnRemoveReduceTmp->setObjectName("btnRemoveReduceTmp");
        btnRemoveReduceTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_11->addWidget(btnRemoveReduceTmp);

        btnAddReduceTmp = new QPushButton(widget_rightTop);
        btnAddReduceTmp->setObjectName("btnAddReduceTmp");
        btnAddReduceTmp->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_11->addWidget(btnAddReduceTmp);


        horizontalLayout_row4->addLayout(horizontalLayout_11);


        verticalLayout_rightTop->addLayout(horizontalLayout_row4);

        horizontalLayout_row5 = new QHBoxLayout();
        horizontalLayout_row5->setObjectName("horizontalLayout_row5");
        scrollArea_RisenTmp = new QScrollArea(widget_rightTop);
        scrollArea_RisenTmp->setObjectName("scrollArea_RisenTmp");
        scrollArea_RisenTmp->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 293, 249));
        scrollArea_RisenTmp->setWidget(scrollAreaWidgetContents);

        horizontalLayout_row5->addWidget(scrollArea_RisenTmp);

        scrollArea_HoldTmp = new QScrollArea(widget_rightTop);
        scrollArea_HoldTmp->setObjectName("scrollArea_HoldTmp");
        scrollArea_HoldTmp->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName("scrollAreaWidgetContents_2");
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 293, 249));
        scrollArea_HoldTmp->setWidget(scrollAreaWidgetContents_2);

        horizontalLayout_row5->addWidget(scrollArea_HoldTmp);

        scrollArea_ReduceTmp = new QScrollArea(widget_rightTop);
        scrollArea_ReduceTmp->setObjectName("scrollArea_ReduceTmp");
        scrollArea_ReduceTmp->setWidgetResizable(true);
        scrollAreaWidgetContents_3 = new QWidget();
        scrollAreaWidgetContents_3->setObjectName("scrollAreaWidgetContents_3");
        scrollAreaWidgetContents_3->setGeometry(QRect(0, 0, 293, 249));
        scrollArea_ReduceTmp->setWidget(scrollAreaWidgetContents_3);

        horizontalLayout_row5->addWidget(scrollArea_ReduceTmp);


        verticalLayout_rightTop->addLayout(horizontalLayout_row5);


        verticalLayout_right->addWidget(widget_rightTop);

        widget_rightBottom = new QWidget(MainWidget);
        widget_rightBottom->setObjectName("widget_rightBottom");
        sizePolicy.setHeightForWidth(widget_rightBottom->sizePolicy().hasHeightForWidth());
        widget_rightBottom->setSizePolicy(sizePolicy);
        widget_rightBottom->setMinimumSize(QSize(0, 200));
        verticalLayout_rightBottom = new QVBoxLayout(widget_rightBottom);
        verticalLayout_rightBottom->setSpacing(4);
        verticalLayout_rightBottom->setContentsMargins(4, 4, 4, 4);
        verticalLayout_rightBottom->setObjectName("verticalLayout_rightBottom");
        label_dataTable = new QLabel(widget_rightBottom);
        label_dataTable->setObjectName("label_dataTable");

        verticalLayout_rightBottom->addWidget(label_dataTable);

        tableWidget_data = new QTableWidget(widget_rightBottom);
        if (tableWidget_data->columnCount() < 1)
            tableWidget_data->setColumnCount(1);
        if (tableWidget_data->rowCount() < 1)
            tableWidget_data->setRowCount(1);
        tableWidget_data->setObjectName("tableWidget_data");
        sizePolicy.setHeightForWidth(tableWidget_data->sizePolicy().hasHeightForWidth());
        tableWidget_data->setSizePolicy(sizePolicy);
        tableWidget_data->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        tableWidget_data->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        tableWidget_data->setAlternatingRowColors(true);

        verticalLayout_rightBottom->addWidget(tableWidget_data);


        verticalLayout_right->addWidget(widget_rightBottom);


        horizontalLayout->addLayout(verticalLayout_right);


        retranslateUi(MainWidget);

        QMetaObject::connectSlotsByName(MainWidget);
    } // setupUi

    void retranslateUi(QWidget *MainWidget)
    {
        MainWidget->setWindowTitle(QCoreApplication::translate("MainWidget", "\350\210\252\347\251\272\345\244\215\345\220\210\346\235\220\346\226\231\346\231\272\350\203\275\345\233\272\345\214\226\345\244\204\347\220\206\347\263\273\347\273\237", nullptr));
        label->setStyleSheet(QCoreApplication::translate("MainWidget", "font-weight:bold;", nullptr));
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
        label_2->setStyleSheet(QCoreApplication::translate("MainWidget", "font-size:14px; font-weight:bold;", nullptr));
        label_2->setText(QCoreApplication::translate("MainWidget", "\350\210\252\347\251\272\345\244\215\345\220\210\346\235\220\346\226\231\346\231\272\350\203\275\345\233\272\345\214\226\345\244\204\347\220\206\347\263\273\347\273\237", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWidget", "Save", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWidget", "Clear", nullptr));
        btnSelect->setText(QCoreApplication::translate("MainWidget", "Select", nullptr));
        btnQuit->setText(QCoreApplication::translate("MainWidget", "Quit", nullptr));
        label_16->setText(QCoreApplication::translate("MainWidget", "\347\203\255\347\224\265\345\201\266\346\250\241\345\235\227", nullptr));
        btnRemoveThermocouple->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        btnAddThermocouple->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        label_17->setText(QCoreApplication::translate("MainWidget", "\347\234\237\347\251\272\347\256\241\351\201\223\345\217\267", nullptr));
        btnReport->setText(QCoreApplication::translate("MainWidget", "\346\237\245\347\234\213\346\212\245\350\241\250", nullptr));
        showChartBtn->setText(QCoreApplication::translate("MainWidget", "\346\230\276\347\244\272\345\233\276\350\241\250", nullptr));
        hideChartBtn->setText(QCoreApplication::translate("MainWidget", "\351\232\220\350\227\217\345\233\276\350\241\250", nullptr));
        label_18->setText(QCoreApplication::translate("MainWidget", "\345\215\207\346\270\251\346\256\265", nullptr));
        btnRemoveRisenTmp->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        btnAddRisenTmp->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        label_14->setText(QCoreApplication::translate("MainWidget", "\344\277\235\346\270\251\346\256\265", nullptr));
        btnRemoveHoldTmp->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        btnAddHoldTmp->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        label_15->setText(QCoreApplication::translate("MainWidget", "\351\231\215\346\270\251\346\256\265", nullptr));
        btnRemoveReduceTmp->setText(QCoreApplication::translate("MainWidget", "-", nullptr));
        btnAddReduceTmp->setText(QCoreApplication::translate("MainWidget", "+", nullptr));
        label_dataTable->setStyleSheet(QCoreApplication::translate("MainWidget", "font-weight:bold;", nullptr));
        label_dataTable->setText(QCoreApplication::translate("MainWidget", "\345\216\237\345\247\213\346\225\260\346\215\256\351\242\204\350\247\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWidget: public Ui_MainWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWIDGET_H
