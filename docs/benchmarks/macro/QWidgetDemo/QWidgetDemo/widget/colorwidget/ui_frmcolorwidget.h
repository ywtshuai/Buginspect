/********************************************************************************
** Form generated from reading UI file 'frmcolorwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMCOLORWIDGET_H
#define UI_FRMCOLORWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmColorWidget
{
public:
    QPushButton *pushButton;

    void setupUi(QWidget *frmColorWidget)
    {
        if (frmColorWidget->objectName().isEmpty())
            frmColorWidget->setObjectName(QString::fromUtf8("frmColorWidget"));
        frmColorWidget->resize(800, 600);
        pushButton = new QPushButton(frmColorWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(10, 10, 92, 28));

        retranslateUi(frmColorWidget);

        QMetaObject::connectSlotsByName(frmColorWidget);
    } // setupUi

    void retranslateUi(QWidget *frmColorWidget)
    {
        frmColorWidget->setWindowTitle(QApplication::translate("frmColorWidget", "Form", nullptr));
        pushButton->setText(QApplication::translate("frmColorWidget", "\345\274\271\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmColorWidget: public Ui_frmColorWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMCOLORWIDGET_H
