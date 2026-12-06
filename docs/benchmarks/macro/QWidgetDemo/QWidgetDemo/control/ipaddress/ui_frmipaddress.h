/********************************************************************************
** Form generated from reading UI file 'frmipaddress.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMIPADDRESS_H
#define UI_FRMIPADDRESS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>
#include "ipaddress.h"

QT_BEGIN_NAMESPACE

class Ui_frmIPAddress
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    IPAddress *widgetIP;
    QPushButton *btnSetIP;
    QPushButton *btnGetIP;
    QPushButton *btnClear;

    void setupUi(QWidget *frmIPAddress)
    {
        if (frmIPAddress->objectName().isEmpty())
            frmIPAddress->setObjectName(QString::fromUtf8("frmIPAddress"));
        frmIPAddress->resize(800, 600);
        layoutWidget = new QWidget(frmIPAddress);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 10, 281, 71));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widgetIP = new IPAddress(layoutWidget);
        widgetIP->setObjectName(QString::fromUtf8("widgetIP"));

        gridLayout->addWidget(widgetIP, 0, 0, 1, 3);

        btnSetIP = new QPushButton(layoutWidget);
        btnSetIP->setObjectName(QString::fromUtf8("btnSetIP"));

        gridLayout->addWidget(btnSetIP, 1, 0, 1, 1);

        btnGetIP = new QPushButton(layoutWidget);
        btnGetIP->setObjectName(QString::fromUtf8("btnGetIP"));

        gridLayout->addWidget(btnGetIP, 1, 1, 1, 1);

        btnClear = new QPushButton(layoutWidget);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        gridLayout->addWidget(btnClear, 1, 2, 1, 1);


        retranslateUi(frmIPAddress);

        QMetaObject::connectSlotsByName(frmIPAddress);
    } // setupUi

    void retranslateUi(QWidget *frmIPAddress)
    {
        frmIPAddress->setWindowTitle(QApplication::translate("frmIPAddress", "Form", nullptr));
        btnSetIP->setText(QApplication::translate("frmIPAddress", "\345\241\253\345\205\245IP", nullptr));
        btnGetIP->setText(QApplication::translate("frmIPAddress", "\350\216\267\345\217\226IP", nullptr));
        btnClear->setText(QApplication::translate("frmIPAddress", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmIPAddress: public Ui_frmIPAddress {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMIPADDRESS_H
