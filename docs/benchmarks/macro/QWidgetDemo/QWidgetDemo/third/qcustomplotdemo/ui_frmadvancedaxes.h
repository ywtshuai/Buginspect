/********************************************************************************
** Form generated from reading UI file 'frmadvancedaxes.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMADVANCEDAXES_H
#define UI_FRMADVANCEDAXES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmAdvancedAxes
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmAdvancedAxes)
    {
        if (frmAdvancedAxes->objectName().isEmpty())
            frmAdvancedAxes->setObjectName(QString::fromUtf8("frmAdvancedAxes"));
        frmAdvancedAxes->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmAdvancedAxes);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmAdvancedAxes);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmAdvancedAxes);

        QMetaObject::connectSlotsByName(frmAdvancedAxes);
    } // setupUi

    void retranslateUi(QWidget *frmAdvancedAxes)
    {
        frmAdvancedAxes->setWindowTitle(QApplication::translate("frmAdvancedAxes", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmAdvancedAxes: public Ui_frmAdvancedAxes {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMADVANCEDAXES_H
