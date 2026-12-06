/********************************************************************************
** Form generated from reading UI file 'frmtexturebrush.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMTEXTUREBRUSH_H
#define UI_FRMTEXTUREBRUSH_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmTextureBrush
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;

    void setupUi(QWidget *frmTextureBrush)
    {
        if (frmTextureBrush->objectName().isEmpty())
            frmTextureBrush->setObjectName(QString::fromUtf8("frmTextureBrush"));
        frmTextureBrush->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmTextureBrush);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmTextureBrush);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);


        retranslateUi(frmTextureBrush);

        QMetaObject::connectSlotsByName(frmTextureBrush);
    } // setupUi

    void retranslateUi(QWidget *frmTextureBrush)
    {
        frmTextureBrush->setWindowTitle(QApplication::translate("frmTextureBrush", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmTextureBrush: public Ui_frmTextureBrush {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMTEXTUREBRUSH_H
