/********************************************************************************
** Form generated from reading UI file 'frmstatistical.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSTATISTICAL_H
#define UI_FRMSTATISTICAL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmStatistical
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmStatistical)
    {
        if (frmStatistical->objectName().isEmpty())
            frmStatistical->setObjectName(QString::fromUtf8("frmStatistical"));
        frmStatistical->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmStatistical);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmStatistical);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmStatistical);

        QMetaObject::connectSlotsByName(frmStatistical);
    } // setupUi

    void retranslateUi(QWidget *frmStatistical)
    {
        frmStatistical->setWindowTitle(QApplication::translate("frmStatistical", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmStatistical: public Ui_frmStatistical {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSTATISTICAL_H
