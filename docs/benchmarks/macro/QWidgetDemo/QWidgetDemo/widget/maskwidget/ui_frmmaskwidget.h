/********************************************************************************
** Form generated from reading UI file 'frmmaskwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMASKWIDGET_H
#define UI_FRMMASKWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMaskWidget
{
public:
    QPushButton *pushButton;

    void setupUi(QWidget *frmMaskWidget)
    {
        if (frmMaskWidget->objectName().isEmpty())
            frmMaskWidget->setObjectName(QString::fromUtf8("frmMaskWidget"));
        frmMaskWidget->resize(800, 600);
        pushButton = new QPushButton(frmMaskWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(10, 10, 92, 28));

        retranslateUi(frmMaskWidget);

        QMetaObject::connectSlotsByName(frmMaskWidget);
    } // setupUi

    void retranslateUi(QWidget *frmMaskWidget)
    {
        frmMaskWidget->setWindowTitle(QApplication::translate("frmMaskWidget", "Form", nullptr));
        pushButton->setText(QApplication::translate("frmMaskWidget", "\345\274\271\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmMaskWidget: public Ui_frmMaskWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMASKWIDGET_H
