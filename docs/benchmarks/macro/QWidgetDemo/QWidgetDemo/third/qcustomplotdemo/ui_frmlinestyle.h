/********************************************************************************
** Form generated from reading UI file 'frmlinestyle.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMLINESTYLE_H
#define UI_FRMLINESTYLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmLineStyle
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmLineStyle)
    {
        if (frmLineStyle->objectName().isEmpty())
            frmLineStyle->setObjectName(QString::fromUtf8("frmLineStyle"));
        frmLineStyle->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmLineStyle);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmLineStyle);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmLineStyle);

        QMetaObject::connectSlotsByName(frmLineStyle);
    } // setupUi

    void retranslateUi(QWidget *frmLineStyle)
    {
        frmLineStyle->setWindowTitle(QApplication::translate("frmLineStyle", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmLineStyle: public Ui_frmLineStyle {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMLINESTYLE_H
