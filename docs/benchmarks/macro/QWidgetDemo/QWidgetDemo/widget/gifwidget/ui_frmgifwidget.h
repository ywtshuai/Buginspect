/********************************************************************************
** Form generated from reading UI file 'frmgifwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMGIFWIDGET_H
#define UI_FRMGIFWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmGifWidget
{
public:
    QPushButton *pushButton;

    void setupUi(QWidget *frmGifWidget)
    {
        if (frmGifWidget->objectName().isEmpty())
            frmGifWidget->setObjectName(QString::fromUtf8("frmGifWidget"));
        frmGifWidget->resize(800, 600);
        pushButton = new QPushButton(frmGifWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(10, 10, 92, 28));

        retranslateUi(frmGifWidget);

        QMetaObject::connectSlotsByName(frmGifWidget);
    } // setupUi

    void retranslateUi(QWidget *frmGifWidget)
    {
        frmGifWidget->setWindowTitle(QApplication::translate("frmGifWidget", "Form", nullptr));
        pushButton->setText(QApplication::translate("frmGifWidget", "\345\274\271\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmGifWidget: public Ui_frmGifWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMGIFWIDGET_H
