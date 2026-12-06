/********************************************************************************
** Form generated from reading UI file 'frmitem.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMITEM_H
#define UI_FRMITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmItem
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmItem)
    {
        if (frmItem->objectName().isEmpty())
            frmItem->setObjectName(QString::fromUtf8("frmItem"));
        frmItem->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmItem);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmItem);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmItem);

        QMetaObject::connectSlotsByName(frmItem);
    } // setupUi

    void retranslateUi(QWidget *frmItem)
    {
        frmItem->setWindowTitle(QApplication::translate("frmItem", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmItem: public Ui_frmItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMITEM_H
