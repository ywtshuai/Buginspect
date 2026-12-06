/********************************************************************************
** Form generated from reading UI file 'frmpolarplot.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMPOLARPLOT_H
#define UI_FRMPOLARPLOT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmPolarPlot
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmPolarPlot)
    {
        if (frmPolarPlot->objectName().isEmpty())
            frmPolarPlot->setObjectName(QString::fromUtf8("frmPolarPlot"));
        frmPolarPlot->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmPolarPlot);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmPolarPlot);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmPolarPlot);

        QMetaObject::connectSlotsByName(frmPolarPlot);
    } // setupUi

    void retranslateUi(QWidget *frmPolarPlot)
    {
        frmPolarPlot->setWindowTitle(QApplication::translate("frmPolarPlot", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmPolarPlot: public Ui_frmPolarPlot {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMPOLARPLOT_H
