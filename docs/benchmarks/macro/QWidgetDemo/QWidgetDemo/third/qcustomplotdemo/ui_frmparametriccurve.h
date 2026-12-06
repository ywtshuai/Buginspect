/********************************************************************************
** Form generated from reading UI file 'frmparametriccurve.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMPARAMETRICCURVE_H
#define UI_FRMPARAMETRICCURVE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmParametricCurve
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmParametricCurve)
    {
        if (frmParametricCurve->objectName().isEmpty())
            frmParametricCurve->setObjectName(QString::fromUtf8("frmParametricCurve"));
        frmParametricCurve->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmParametricCurve);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmParametricCurve);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmParametricCurve);

        QMetaObject::connectSlotsByName(frmParametricCurve);
    } // setupUi

    void retranslateUi(QWidget *frmParametricCurve)
    {
        frmParametricCurve->setWindowTitle(QApplication::translate("frmParametricCurve", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmParametricCurve: public Ui_frmParametricCurve {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMPARAMETRICCURVE_H
