/********************************************************************************
** Form generated from reading UI file 'frmfinancial.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMFINANCIAL_H
#define UI_FRMFINANCIAL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmFinancial
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmFinancial)
    {
        if (frmFinancial->objectName().isEmpty())
            frmFinancial->setObjectName(QString::fromUtf8("frmFinancial"));
        frmFinancial->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmFinancial);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmFinancial);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmFinancial);

        QMetaObject::connectSlotsByName(frmFinancial);
    } // setupUi

    void retranslateUi(QWidget *frmFinancial)
    {
        frmFinancial->setWindowTitle(QApplication::translate("frmFinancial", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmFinancial: public Ui_frmFinancial {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMFINANCIAL_H
