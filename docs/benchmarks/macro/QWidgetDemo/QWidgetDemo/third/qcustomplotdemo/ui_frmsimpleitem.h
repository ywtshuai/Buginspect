/********************************************************************************
** Form generated from reading UI file 'frmsimpleitem.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSIMPLEITEM_H
#define UI_FRMSIMPLEITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmSimpleItem
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmSimpleItem)
    {
        if (frmSimpleItem->objectName().isEmpty())
            frmSimpleItem->setObjectName(QString::fromUtf8("frmSimpleItem"));
        frmSimpleItem->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmSimpleItem);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmSimpleItem);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmSimpleItem);

        QMetaObject::connectSlotsByName(frmSimpleItem);
    } // setupUi

    void retranslateUi(QWidget *frmSimpleItem)
    {
        frmSimpleItem->setWindowTitle(QApplication::translate("frmSimpleItem", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSimpleItem: public Ui_frmSimpleItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSIMPLEITEM_H
