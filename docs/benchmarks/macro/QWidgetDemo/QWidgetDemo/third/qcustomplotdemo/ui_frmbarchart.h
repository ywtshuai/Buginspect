/********************************************************************************
** Form generated from reading UI file 'frmbarchart.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMBARCHART_H
#define UI_FRMBARCHART_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmBarChart
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmBarChart)
    {
        if (frmBarChart->objectName().isEmpty())
            frmBarChart->setObjectName(QString::fromUtf8("frmBarChart"));
        frmBarChart->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmBarChart);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmBarChart);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmBarChart);

        QMetaObject::connectSlotsByName(frmBarChart);
    } // setupUi

    void retranslateUi(QWidget *frmBarChart)
    {
        frmBarChart->setWindowTitle(QApplication::translate("frmBarChart", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmBarChart: public Ui_frmBarChart {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMBARCHART_H
