/********************************************************************************
** Form generated from reading UI file 'frmlightbutton.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMLIGHTBUTTON_H
#define UI_FRMLIGHTBUTTON_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QWidget>
#include "lightbutton.h"

QT_BEGIN_NAMESPACE

class Ui_frmLightButton
{
public:
    QHBoxLayout *horizontalLayout;
    LightButton *lightButton1;
    LightButton *lightButton2;
    LightButton *lightButton3;

    void setupUi(QWidget *frmLightButton)
    {
        if (frmLightButton->objectName().isEmpty())
            frmLightButton->setObjectName(QString::fromUtf8("frmLightButton"));
        frmLightButton->resize(800, 600);
        horizontalLayout = new QHBoxLayout(frmLightButton);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        lightButton1 = new LightButton(frmLightButton);
        lightButton1->setObjectName(QString::fromUtf8("lightButton1"));

        horizontalLayout->addWidget(lightButton1);

        lightButton2 = new LightButton(frmLightButton);
        lightButton2->setObjectName(QString::fromUtf8("lightButton2"));

        horizontalLayout->addWidget(lightButton2);

        lightButton3 = new LightButton(frmLightButton);
        lightButton3->setObjectName(QString::fromUtf8("lightButton3"));

        horizontalLayout->addWidget(lightButton3);


        retranslateUi(frmLightButton);

        QMetaObject::connectSlotsByName(frmLightButton);
    } // setupUi

    void retranslateUi(QWidget *frmLightButton)
    {
        frmLightButton->setWindowTitle(QApplication::translate("frmLightButton", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmLightButton: public Ui_frmLightButton {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMLIGHTBUTTON_H
