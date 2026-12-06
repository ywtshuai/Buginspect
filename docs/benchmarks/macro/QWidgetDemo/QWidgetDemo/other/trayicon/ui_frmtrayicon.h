/********************************************************************************
** Form generated from reading UI file 'frmtrayicon.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMTRAYICON_H
#define UI_FRMTRAYICON_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmTrayIcon
{
public:
    QPushButton *btnShow;
    QPushButton *btnHide;

    void setupUi(QWidget *frmTrayIcon)
    {
        if (frmTrayIcon->objectName().isEmpty())
            frmTrayIcon->setObjectName(QString::fromUtf8("frmTrayIcon"));
        frmTrayIcon->resize(800, 600);
        btnShow = new QPushButton(frmTrayIcon);
        btnShow->setObjectName(QString::fromUtf8("btnShow"));
        btnShow->setGeometry(QRect(10, 10, 92, 28));
        btnHide = new QPushButton(frmTrayIcon);
        btnHide->setObjectName(QString::fromUtf8("btnHide"));
        btnHide->setGeometry(QRect(10, 50, 92, 28));

        retranslateUi(frmTrayIcon);

        QMetaObject::connectSlotsByName(frmTrayIcon);
    } // setupUi

    void retranslateUi(QWidget *frmTrayIcon)
    {
        frmTrayIcon->setWindowTitle(QApplication::translate("frmTrayIcon", "Form", nullptr));
        btnShow->setText(QApplication::translate("frmTrayIcon", "\346\230\276\347\244\272\346\211\230\347\233\230", nullptr));
        btnHide->setText(QApplication::translate("frmTrayIcon", "\351\232\220\350\227\217\346\211\230\347\233\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmTrayIcon: public Ui_frmTrayIcon {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMTRAYICON_H
