/********************************************************************************
** Form generated from reading UI file 'frmmain.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMAIN_H
#define UI_FRMMAIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMain
{
public:
    QGridLayout *gridLayout;
    QToolButton *btn1;
    QToolButton *btn2;
    QToolButton *btn3;
    QToolButton *btn4;
    QToolButton *btn5;
    QToolButton *btn6;

    void setupUi(QWidget *frmMain)
    {
        if (frmMain->objectName().isEmpty())
            frmMain->setObjectName(QString::fromUtf8("frmMain"));
        frmMain->resize(800, 480);
        gridLayout = new QGridLayout(frmMain);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        btn1 = new QToolButton(frmMain);
        btn1->setObjectName(QString::fromUtf8("btn1"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btn1->sizePolicy().hasHeightForWidth());
        btn1->setSizePolicy(sizePolicy);
        btn1->setStyleSheet(QString::fromUtf8(""));
        btn1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn1, 0, 0, 1, 1);

        btn2 = new QToolButton(frmMain);
        btn2->setObjectName(QString::fromUtf8("btn2"));
        sizePolicy.setHeightForWidth(btn2->sizePolicy().hasHeightForWidth());
        btn2->setSizePolicy(sizePolicy);
        btn2->setStyleSheet(QString::fromUtf8(""));
        btn2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn2, 0, 1, 1, 1);

        btn3 = new QToolButton(frmMain);
        btn3->setObjectName(QString::fromUtf8("btn3"));
        sizePolicy.setHeightForWidth(btn3->sizePolicy().hasHeightForWidth());
        btn3->setSizePolicy(sizePolicy);
        btn3->setStyleSheet(QString::fromUtf8(""));
        btn3->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn3, 0, 2, 1, 1);

        btn4 = new QToolButton(frmMain);
        btn4->setObjectName(QString::fromUtf8("btn4"));
        sizePolicy.setHeightForWidth(btn4->sizePolicy().hasHeightForWidth());
        btn4->setSizePolicy(sizePolicy);
        btn4->setStyleSheet(QString::fromUtf8(""));
        btn4->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn4, 1, 0, 1, 1);

        btn5 = new QToolButton(frmMain);
        btn5->setObjectName(QString::fromUtf8("btn5"));
        sizePolicy.setHeightForWidth(btn5->sizePolicy().hasHeightForWidth());
        btn5->setSizePolicy(sizePolicy);
        btn5->setStyleSheet(QString::fromUtf8(""));
        btn5->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn5, 1, 1, 1, 1);

        btn6 = new QToolButton(frmMain);
        btn6->setObjectName(QString::fromUtf8("btn6"));
        sizePolicy.setHeightForWidth(btn6->sizePolicy().hasHeightForWidth());
        btn6->setSizePolicy(sizePolicy);
        btn6->setStyleSheet(QString::fromUtf8(""));
        btn6->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btn6, 1, 2, 1, 1);


        retranslateUi(frmMain);

        QMetaObject::connectSlotsByName(frmMain);
    } // setupUi

    void retranslateUi(QWidget *frmMain)
    {
        frmMain->setWindowTitle(QApplication::translate("frmMain", "Dialog", nullptr));
        btn1->setText(QString());
        btn2->setText(QString());
        btn3->setText(QString());
        btn4->setText(QString());
        btn5->setText(QString());
        btn6->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class frmMain: public Ui_frmMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
