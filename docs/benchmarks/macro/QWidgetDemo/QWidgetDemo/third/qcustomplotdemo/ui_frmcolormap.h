/********************************************************************************
** Form generated from reading UI file 'frmcolormap.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMCOLORMAP_H
#define UI_FRMCOLORMAP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmColorMap
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmColorMap)
    {
        if (frmColorMap->objectName().isEmpty())
            frmColorMap->setObjectName(QString::fromUtf8("frmColorMap"));
        frmColorMap->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmColorMap);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmColorMap);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmColorMap);

        QMetaObject::connectSlotsByName(frmColorMap);
    } // setupUi

    void retranslateUi(QWidget *frmColorMap)
    {
        frmColorMap->setWindowTitle(QApplication::translate("frmColorMap", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmColorMap: public Ui_frmColorMap {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMCOLORMAP_H
