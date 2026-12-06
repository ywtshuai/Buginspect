/********************************************************************************
** Form generated from reading UI file 'frmscatterpixmap.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSCATTERPIXMAP_H
#define UI_FRMSCATTERPIXMAP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmScatterPixmap
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmScatterPixmap)
    {
        if (frmScatterPixmap->objectName().isEmpty())
            frmScatterPixmap->setObjectName(QString::fromUtf8("frmScatterPixmap"));
        frmScatterPixmap->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmScatterPixmap);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmScatterPixmap);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmScatterPixmap);

        QMetaObject::connectSlotsByName(frmScatterPixmap);
    } // setupUi

    void retranslateUi(QWidget *frmScatterPixmap)
    {
        frmScatterPixmap->setWindowTitle(QApplication::translate("frmScatterPixmap", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmScatterPixmap: public Ui_frmScatterPixmap {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSCATTERPIXMAP_H
