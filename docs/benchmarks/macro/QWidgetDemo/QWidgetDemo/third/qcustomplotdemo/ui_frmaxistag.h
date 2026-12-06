/********************************************************************************
** Form generated from reading UI file 'frmaxistag.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMAXISTAG_H
#define UI_FRMAXISTAG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_frmAxisTag
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmAxisTag)
    {
        if (frmAxisTag->objectName().isEmpty())
            frmAxisTag->setObjectName(QString::fromUtf8("frmAxisTag"));
        frmAxisTag->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmAxisTag);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmAxisTag);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmAxisTag);

        QMetaObject::connectSlotsByName(frmAxisTag);
    } // setupUi

    void retranslateUi(QWidget *frmAxisTag)
    {
        frmAxisTag->setWindowTitle(QApplication::translate("frmAxisTag", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmAxisTag: public Ui_frmAxisTag {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMAXISTAG_H
