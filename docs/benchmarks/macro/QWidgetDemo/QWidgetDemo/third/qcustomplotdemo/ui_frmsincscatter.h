/********************************************************************************
** Form generated from reading UI file 'frmsincscatter.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSINCSCATTER_H
#define UI_FRMSINCSCATTER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmSincScatter
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmSincScatter)
    {
        if (frmSincScatter->objectName().isEmpty())
            frmSincScatter->setObjectName(QString::fromUtf8("frmSincScatter"));
        frmSincScatter->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmSincScatter);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmSincScatter);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmSincScatter);

        QMetaObject::connectSlotsByName(frmSincScatter);
    } // setupUi

    void retranslateUi(QWidget *frmSincScatter)
    {
        frmSincScatter->setWindowTitle(QApplication::translate("frmSincScatter", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSincScatter: public Ui_frmSincScatter {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSINCSCATTER_H
