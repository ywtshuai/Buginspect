/********************************************************************************
** Form generated from reading UI file 'frmscreenwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSCREENWIDGET_H
#define UI_FRMSCREENWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmScreenWidget
{
public:
    QPushButton *pushButton;

    void setupUi(QWidget *frmScreenWidget)
    {
        if (frmScreenWidget->objectName().isEmpty())
            frmScreenWidget->setObjectName(QString::fromUtf8("frmScreenWidget"));
        frmScreenWidget->resize(800, 600);
        pushButton = new QPushButton(frmScreenWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(10, 10, 92, 28));

        retranslateUi(frmScreenWidget);

        QMetaObject::connectSlotsByName(frmScreenWidget);
    } // setupUi

    void retranslateUi(QWidget *frmScreenWidget)
    {
        frmScreenWidget->setWindowTitle(QApplication::translate("frmScreenWidget", "Form", nullptr));
        pushButton->setText(QApplication::translate("frmScreenWidget", "\345\274\271\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmScreenWidget: public Ui_frmScreenWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSCREENWIDGET_H
