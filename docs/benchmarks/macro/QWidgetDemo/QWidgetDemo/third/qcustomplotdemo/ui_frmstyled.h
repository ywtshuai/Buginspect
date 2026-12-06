/********************************************************************************
** Form generated from reading UI file 'frmstyled.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSTYLED_H
#define UI_FRMSTYLED_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmStyled
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmStyled)
    {
        if (frmStyled->objectName().isEmpty())
            frmStyled->setObjectName(QString::fromUtf8("frmStyled"));
        frmStyled->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmStyled);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmStyled);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmStyled);

        QMetaObject::connectSlotsByName(frmStyled);
    } // setupUi

    void retranslateUi(QWidget *frmStyled)
    {
        frmStyled->setWindowTitle(QApplication::translate("frmStyled", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmStyled: public Ui_frmStyled {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSTYLED_H
