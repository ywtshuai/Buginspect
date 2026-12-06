/********************************************************************************
** Form generated from reading UI file 'frmmultiaxis.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMULTIAXIS_H
#define UI_FRMMULTIAXIS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmMultiAxis
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmMultiAxis)
    {
        if (frmMultiAxis->objectName().isEmpty())
            frmMultiAxis->setObjectName(QString::fromUtf8("frmMultiAxis"));
        frmMultiAxis->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmMultiAxis);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmMultiAxis);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmMultiAxis);

        QMetaObject::connectSlotsByName(frmMultiAxis);
    } // setupUi

    void retranslateUi(QWidget *frmMultiAxis)
    {
        frmMultiAxis->setWindowTitle(QApplication::translate("frmMultiAxis", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmMultiAxis: public Ui_frmMultiAxis {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMULTIAXIS_H
