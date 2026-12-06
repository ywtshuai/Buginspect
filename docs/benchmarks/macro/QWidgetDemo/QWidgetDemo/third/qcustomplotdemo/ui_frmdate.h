/********************************************************************************
** Form generated from reading UI file 'frmdate.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMDATE_H
#define UI_FRMDATE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmDate
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmDate)
    {
        if (frmDate->objectName().isEmpty())
            frmDate->setObjectName(QString::fromUtf8("frmDate"));
        frmDate->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmDate);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmDate);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmDate);

        QMetaObject::connectSlotsByName(frmDate);
    } // setupUi

    void retranslateUi(QWidget *frmDate)
    {
        frmDate->setWindowTitle(QApplication::translate("frmDate", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmDate: public Ui_frmDate {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMDATE_H
