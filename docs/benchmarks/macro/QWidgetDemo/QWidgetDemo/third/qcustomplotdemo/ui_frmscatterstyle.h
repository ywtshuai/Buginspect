/********************************************************************************
** Form generated from reading UI file 'frmscatterstyle.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSCATTERSTYLE_H
#define UI_FRMSCATTERSTYLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmScatterStyle
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmScatterStyle)
    {
        if (frmScatterStyle->objectName().isEmpty())
            frmScatterStyle->setObjectName(QString::fromUtf8("frmScatterStyle"));
        frmScatterStyle->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmScatterStyle);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmScatterStyle);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmScatterStyle);

        QMetaObject::connectSlotsByName(frmScatterStyle);
    } // setupUi

    void retranslateUi(QWidget *frmScatterStyle)
    {
        frmScatterStyle->setWindowTitle(QApplication::translate("frmScatterStyle", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmScatterStyle: public Ui_frmScatterStyle {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSCATTERSTYLE_H
