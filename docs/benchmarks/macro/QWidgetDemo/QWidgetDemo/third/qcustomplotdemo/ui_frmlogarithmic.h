/********************************************************************************
** Form generated from reading UI file 'frmlogarithmic.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMLOGARITHMIC_H
#define UI_FRMLOGARITHMIC_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmLogarithmic
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmLogarithmic)
    {
        if (frmLogarithmic->objectName().isEmpty())
            frmLogarithmic->setObjectName(QString::fromUtf8("frmLogarithmic"));
        frmLogarithmic->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmLogarithmic);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmLogarithmic);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmLogarithmic);

        QMetaObject::connectSlotsByName(frmLogarithmic);
    } // setupUi

    void retranslateUi(QWidget *frmLogarithmic)
    {
        frmLogarithmic->setWindowTitle(QApplication::translate("frmLogarithmic", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmLogarithmic: public Ui_frmLogarithmic {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMLOGARITHMIC_H
