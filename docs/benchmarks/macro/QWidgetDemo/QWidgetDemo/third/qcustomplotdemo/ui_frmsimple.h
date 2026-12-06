/********************************************************************************
** Form generated from reading UI file 'frmsimple.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSIMPLE_H
#define UI_FRMSIMPLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmSimple
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmSimple)
    {
        if (frmSimple->objectName().isEmpty())
            frmSimple->setObjectName(QString::fromUtf8("frmSimple"));
        frmSimple->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmSimple);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmSimple);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmSimple);

        QMetaObject::connectSlotsByName(frmSimple);
    } // setupUi

    void retranslateUi(QWidget *frmSimple)
    {
        frmSimple->setWindowTitle(QApplication::translate("frmSimple", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSimple: public Ui_frmSimple {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSIMPLE_H
