/********************************************************************************
** Form generated from reading UI file 'frmquadratic.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMQUADRATIC_H
#define UI_FRMQUADRATIC_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmQuadratic
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmQuadratic)
    {
        if (frmQuadratic->objectName().isEmpty())
            frmQuadratic->setObjectName(QString::fromUtf8("frmQuadratic"));
        frmQuadratic->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmQuadratic);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmQuadratic);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmQuadratic);

        QMetaObject::connectSlotsByName(frmQuadratic);
    } // setupUi

    void retranslateUi(QWidget *frmQuadratic)
    {
        frmQuadratic->setWindowTitle(QApplication::translate("frmQuadratic", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmQuadratic: public Ui_frmQuadratic {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMQUADRATIC_H
