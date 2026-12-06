/********************************************************************************
** Form generated from reading UI file 'frmflatui.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMFLATUI_H
#define UI_FRMFLATUI_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QSlider>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmFlatUI
{
public:
    QGridLayout *gridLayout;
    QRadioButton *rbtn1;
    QPushButton *btn3;
    QLineEdit *txt3;
    QPushButton *btn2;
    QSlider *slider3;
    QRadioButton *rbtn2;
    QProgressBar *bar2;
    QScrollBar *horizontalScrollBar;
    QRadioButton *rbtn4;
    QRadioButton *rbtn3;
    QPushButton *btn4;
    QLineEdit *txt2;
    QLineEdit *txt4;
    QPushButton *btn1;
    QLineEdit *txt1;
    QProgressBar *bar1;
    QScrollBar *verticalScrollBar;
    QSlider *slider1;
    QSlider *slider2;
    QTableWidget *tableWidget;

    void setupUi(QWidget *frmFlatUI)
    {
        if (frmFlatUI->objectName().isEmpty())
            frmFlatUI->setObjectName(QString::fromUtf8("frmFlatUI"));
        frmFlatUI->resize(800, 600);
        frmFlatUI->setStyleSheet(QString::fromUtf8(""));
        gridLayout = new QGridLayout(frmFlatUI);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        rbtn1 = new QRadioButton(frmFlatUI);
        rbtn1->setObjectName(QString::fromUtf8("rbtn1"));
        rbtn1->setChecked(true);

        gridLayout->addWidget(rbtn1, 7, 0, 1, 1);

        btn3 = new QPushButton(frmFlatUI);
        btn3->setObjectName(QString::fromUtf8("btn3"));
        btn3->setStyleSheet(QString::fromUtf8(""));

        gridLayout->addWidget(btn3, 0, 2, 1, 1);

        txt3 = new QLineEdit(frmFlatUI);
        txt3->setObjectName(QString::fromUtf8("txt3"));

        gridLayout->addWidget(txt3, 1, 2, 1, 1);

        btn2 = new QPushButton(frmFlatUI);
        btn2->setObjectName(QString::fromUtf8("btn2"));
        btn2->setStyleSheet(QString::fromUtf8(""));

        gridLayout->addWidget(btn2, 0, 1, 1, 1);

        slider3 = new QSlider(frmFlatUI);
        slider3->setObjectName(QString::fromUtf8("slider3"));
        slider3->setOrientation(Qt::Vertical);
        slider3->setInvertedControls(false);
        slider3->setTickPosition(QSlider::NoTicks);

        gridLayout->addWidget(slider3, 0, 4, 9, 1);

        rbtn2 = new QRadioButton(frmFlatUI);
        rbtn2->setObjectName(QString::fromUtf8("rbtn2"));

        gridLayout->addWidget(rbtn2, 7, 1, 1, 1);

        bar2 = new QProgressBar(frmFlatUI);
        bar2->setObjectName(QString::fromUtf8("bar2"));
        bar2->setMinimumSize(QSize(0, 16));
        bar2->setValue(24);

        gridLayout->addWidget(bar2, 2, 2, 1, 2);

        horizontalScrollBar = new QScrollBar(frmFlatUI);
        horizontalScrollBar->setObjectName(QString::fromUtf8("horizontalScrollBar"));
        horizontalScrollBar->setStyleSheet(QString::fromUtf8(""));
        horizontalScrollBar->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(horizontalScrollBar, 5, 0, 1, 4);

        rbtn4 = new QRadioButton(frmFlatUI);
        rbtn4->setObjectName(QString::fromUtf8("rbtn4"));

        gridLayout->addWidget(rbtn4, 7, 3, 1, 1);

        rbtn3 = new QRadioButton(frmFlatUI);
        rbtn3->setObjectName(QString::fromUtf8("rbtn3"));

        gridLayout->addWidget(rbtn3, 7, 2, 1, 1);

        btn4 = new QPushButton(frmFlatUI);
        btn4->setObjectName(QString::fromUtf8("btn4"));
        btn4->setStyleSheet(QString::fromUtf8(""));

        gridLayout->addWidget(btn4, 0, 3, 1, 1);

        txt2 = new QLineEdit(frmFlatUI);
        txt2->setObjectName(QString::fromUtf8("txt2"));

        gridLayout->addWidget(txt2, 1, 1, 1, 1);

        txt4 = new QLineEdit(frmFlatUI);
        txt4->setObjectName(QString::fromUtf8("txt4"));

        gridLayout->addWidget(txt4, 1, 3, 1, 1);

        btn1 = new QPushButton(frmFlatUI);
        btn1->setObjectName(QString::fromUtf8("btn1"));
        btn1->setStyleSheet(QString::fromUtf8(""));

        gridLayout->addWidget(btn1, 0, 0, 1, 1);

        txt1 = new QLineEdit(frmFlatUI);
        txt1->setObjectName(QString::fromUtf8("txt1"));

        gridLayout->addWidget(txt1, 1, 0, 1, 1);

        bar1 = new QProgressBar(frmFlatUI);
        bar1->setObjectName(QString::fromUtf8("bar1"));
        bar1->setMinimumSize(QSize(0, 16));
        bar1->setValue(24);

        gridLayout->addWidget(bar1, 2, 0, 1, 2);

        verticalScrollBar = new QScrollBar(frmFlatUI);
        verticalScrollBar->setObjectName(QString::fromUtf8("verticalScrollBar"));
        verticalScrollBar->setOrientation(Qt::Vertical);

        gridLayout->addWidget(verticalScrollBar, 0, 5, 9, 1);

        slider1 = new QSlider(frmFlatUI);
        slider1->setObjectName(QString::fromUtf8("slider1"));
        slider1->setMinimumSize(QSize(0, 20));
        slider1->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(slider1, 3, 0, 1, 2);

        slider2 = new QSlider(frmFlatUI);
        slider2->setObjectName(QString::fromUtf8("slider2"));
        slider2->setMinimumSize(QSize(0, 20));
        slider2->setMaximum(255);
        slider2->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(slider2, 3, 2, 1, 2);

        tableWidget = new QTableWidget(frmFlatUI);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setStyleSheet(QString::fromUtf8(""));
        tableWidget->setGridStyle(Qt::DashDotLine);

        gridLayout->addWidget(tableWidget, 9, 0, 1, 6);


        retranslateUi(frmFlatUI);

        QMetaObject::connectSlotsByName(frmFlatUI);
    } // setupUi

    void retranslateUi(QWidget *frmFlatUI)
    {
        frmFlatUI->setWindowTitle(QApplication::translate("frmFlatUI", "Form", nullptr));
        rbtn1->setText(QApplication::translate("frmFlatUI", "\350\257\255\346\226\207", nullptr));
        btn3->setText(QApplication::translate("frmFlatUI", "\346\265\213\350\257\225\346\214\211\351\222\256", nullptr));
        btn2->setText(QApplication::translate("frmFlatUI", "\346\265\213\350\257\225\346\214\211\351\222\256", nullptr));
        rbtn2->setText(QApplication::translate("frmFlatUI", "\350\213\261\350\257\255", nullptr));
        rbtn4->setText(QApplication::translate("frmFlatUI", "\345\216\206\345\217\262", nullptr));
        rbtn3->setText(QApplication::translate("frmFlatUI", "\346\225\260\345\255\246", nullptr));
        btn4->setText(QApplication::translate("frmFlatUI", "\346\265\213\350\257\225\346\214\211\351\222\256", nullptr));
        btn1->setText(QApplication::translate("frmFlatUI", "\346\265\213\350\257\225\346\214\211\351\222\256", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmFlatUI: public Ui_frmFlatUI {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMFLATUI_H
