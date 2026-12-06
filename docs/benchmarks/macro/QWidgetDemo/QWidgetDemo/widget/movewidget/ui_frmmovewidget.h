/********************************************************************************
** Form generated from reading UI file 'frmmovewidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMOVEWIDGET_H
#define UI_FRMMOVEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMoveWidget
{
public:

    void setupUi(QWidget *frmMoveWidget)
    {
        if (frmMoveWidget->objectName().isEmpty())
            frmMoveWidget->setObjectName(QString::fromUtf8("frmMoveWidget"));
        frmMoveWidget->resize(800, 600);

        retranslateUi(frmMoveWidget);

        QMetaObject::connectSlotsByName(frmMoveWidget);
    } // setupUi

    void retranslateUi(QWidget *frmMoveWidget)
    {
        frmMoveWidget->setWindowTitle(QApplication::translate("frmMoveWidget", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmMoveWidget: public Ui_frmMoveWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMOVEWIDGET_H
