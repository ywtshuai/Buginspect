/********************************************************************************
** Form generated from reading UI file 'frminteraction.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMINTERACTION_H
#define UI_FRMINTERACTION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_frmInterAction
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmInterAction)
    {
        if (frmInterAction->objectName().isEmpty())
            frmInterAction->setObjectName(QString::fromUtf8("frmInterAction"));
        frmInterAction->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmInterAction);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmInterAction);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmInterAction);

        QMetaObject::connectSlotsByName(frmInterAction);
    } // setupUi

    void retranslateUi(QWidget *frmInterAction)
    {
        frmInterAction->setWindowTitle(QApplication::translate("frmInterAction", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmInterAction: public Ui_frmInterAction {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMINTERACTION_H
