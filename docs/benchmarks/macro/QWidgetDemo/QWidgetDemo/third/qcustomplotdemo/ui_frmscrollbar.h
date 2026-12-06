/********************************************************************************
** Form generated from reading UI file 'frmscrollbar.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSCROLLBAR_H
#define UI_FRMSCROLLBAR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmScrollBar
{
public:
    QGridLayout *gridLayout;
    QCustomPlot *customPlot;
    QScrollBar *verticalScrollBar;
    QScrollBar *horizontalScrollBar;

    void setupUi(QWidget *frmScrollBar)
    {
        if (frmScrollBar->objectName().isEmpty())
            frmScrollBar->setObjectName(QString::fromUtf8("frmScrollBar"));
        frmScrollBar->resize(400, 300);
        gridLayout = new QGridLayout(frmScrollBar);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        customPlot = new QCustomPlot(frmScrollBar);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(customPlot->sizePolicy().hasHeightForWidth());
        customPlot->setSizePolicy(sizePolicy);

        gridLayout->addWidget(customPlot, 0, 0, 1, 1);

        verticalScrollBar = new QScrollBar(frmScrollBar);
        verticalScrollBar->setObjectName(QString::fromUtf8("verticalScrollBar"));
        verticalScrollBar->setOrientation(Qt::Vertical);

        gridLayout->addWidget(verticalScrollBar, 0, 1, 1, 1);

        horizontalScrollBar = new QScrollBar(frmScrollBar);
        horizontalScrollBar->setObjectName(QString::fromUtf8("horizontalScrollBar"));
        horizontalScrollBar->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(horizontalScrollBar, 1, 0, 1, 1);


        retranslateUi(frmScrollBar);

        QMetaObject::connectSlotsByName(frmScrollBar);
    } // setupUi

    void retranslateUi(QWidget *frmScrollBar)
    {
        frmScrollBar->setWindowTitle(QApplication::translate("frmScrollBar", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmScrollBar: public Ui_frmScrollBar {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSCROLLBAR_H
