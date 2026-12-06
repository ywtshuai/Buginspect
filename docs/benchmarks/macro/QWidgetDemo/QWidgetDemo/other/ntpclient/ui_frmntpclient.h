/********************************************************************************
** Form generated from reading UI file 'frmntpclient.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMNTPCLIENT_H
#define UI_FRMNTPCLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmNtpClient
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QLabel *labNtpIP;
    QLineEdit *txtNtpIP;
    QPushButton *btnGetTime;
    QLabel *labTime;
    QLineEdit *txtTime;

    void setupUi(QWidget *frmNtpClient)
    {
        if (frmNtpClient->objectName().isEmpty())
            frmNtpClient->setObjectName(QString::fromUtf8("frmNtpClient"));
        frmNtpClient->resize(800, 600);
        layoutWidget = new QWidget(frmNtpClient);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 10, 381, 51));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        labNtpIP = new QLabel(layoutWidget);
        labNtpIP->setObjectName(QString::fromUtf8("labNtpIP"));

        gridLayout->addWidget(labNtpIP, 0, 0, 1, 1);

        txtNtpIP = new QLineEdit(layoutWidget);
        txtNtpIP->setObjectName(QString::fromUtf8("txtNtpIP"));

        gridLayout->addWidget(txtNtpIP, 0, 1, 1, 1);

        btnGetTime = new QPushButton(layoutWidget);
        btnGetTime->setObjectName(QString::fromUtf8("btnGetTime"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnGetTime->sizePolicy().hasHeightForWidth());
        btnGetTime->setSizePolicy(sizePolicy);

        gridLayout->addWidget(btnGetTime, 0, 2, 2, 1);

        labTime = new QLabel(layoutWidget);
        labTime->setObjectName(QString::fromUtf8("labTime"));

        gridLayout->addWidget(labTime, 1, 0, 1, 1);

        txtTime = new QLineEdit(layoutWidget);
        txtTime->setObjectName(QString::fromUtf8("txtTime"));

        gridLayout->addWidget(txtTime, 1, 1, 1, 1);


        retranslateUi(frmNtpClient);

        QMetaObject::connectSlotsByName(frmNtpClient);
    } // setupUi

    void retranslateUi(QWidget *frmNtpClient)
    {
        frmNtpClient->setWindowTitle(QApplication::translate("frmNtpClient", "Form", nullptr));
        labNtpIP->setText(QApplication::translate("frmNtpClient", "\346\234\215\345\212\241\345\234\260\345\235\200", nullptr));
        txtNtpIP->setText(QString());
        btnGetTime->setText(QApplication::translate("frmNtpClient", "\350\216\267\345\217\226\346\227\266\351\227\264", nullptr));
        labTime->setText(QApplication::translate("frmNtpClient", "\350\277\224\345\233\236\346\227\266\351\227\264", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmNtpClient: public Ui_frmNtpClient {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMNTPCLIENT_H
