/********************************************************************************
** Form generated from reading UI file 'frmmain.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMAIN_H
#define UI_FRMMAIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMain
{
public:
    QGridLayout *gridLayout;
    QDateEdit *dateEdit;
    QPushButton *btnOk;
    QCheckBox *ckDate;
    QCheckBox *ckCount;
    QComboBox *cboxCount;
    QPushButton *btnClose;
    QCheckBox *ckRun;
    QComboBox *cboxMin;
    QLabel *label;
    QSpacerItem *verticalSpacer;
    QSpacerItem *horizontalSpacer;

    void setupUi(QWidget *frmMain)
    {
        if (frmMain->objectName().isEmpty())
            frmMain->setObjectName(QString::fromUtf8("frmMain"));
        frmMain->resize(800, 600);
        gridLayout = new QGridLayout(frmMain);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        dateEdit = new QDateEdit(frmMain);
        dateEdit->setObjectName(QString::fromUtf8("dateEdit"));
        dateEdit->setFocusPolicy(Qt::NoFocus);
        dateEdit->setCalendarPopup(true);

        gridLayout->addWidget(dateEdit, 0, 1, 2, 2);

        btnOk = new QPushButton(frmMain);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        btnOk->setMinimumSize(QSize(80, 0));
        btnOk->setFocusPolicy(Qt::NoFocus);
        btnOk->setIconSize(QSize(20, 20));

        gridLayout->addWidget(btnOk, 0, 3, 2, 1);

        ckDate = new QCheckBox(frmMain);
        ckDate->setObjectName(QString::fromUtf8("ckDate"));
        ckDate->setFocusPolicy(Qt::NoFocus);

        gridLayout->addWidget(ckDate, 1, 0, 1, 1);

        ckCount = new QCheckBox(frmMain);
        ckCount->setObjectName(QString::fromUtf8("ckCount"));
        ckCount->setFocusPolicy(Qt::NoFocus);

        gridLayout->addWidget(ckCount, 2, 0, 1, 1);

        cboxCount = new QComboBox(frmMain);
        cboxCount->setObjectName(QString::fromUtf8("cboxCount"));
        cboxCount->setEditable(true);

        gridLayout->addWidget(cboxCount, 2, 1, 1, 2);

        btnClose = new QPushButton(frmMain);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setMinimumSize(QSize(80, 0));
        btnClose->setFocusPolicy(Qt::NoFocus);
        btnClose->setIconSize(QSize(20, 20));

        gridLayout->addWidget(btnClose, 2, 3, 1, 1);

        ckRun = new QCheckBox(frmMain);
        ckRun->setObjectName(QString::fromUtf8("ckRun"));
        ckRun->setFocusPolicy(Qt::NoFocus);

        gridLayout->addWidget(ckRun, 3, 0, 1, 1);

        cboxMin = new QComboBox(frmMain);
        cboxMin->setObjectName(QString::fromUtf8("cboxMin"));
        cboxMin->setEditable(true);

        gridLayout->addWidget(cboxMin, 3, 1, 1, 1);

        label = new QLabel(frmMain);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 3, 2, 1, 1);

        verticalSpacer = new QSpacerItem(20, 24, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 4, 0, 1, 1);

        horizontalSpacer = new QSpacerItem(1, 108, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 4, 5, 1);


        retranslateUi(frmMain);

        QMetaObject::connectSlotsByName(frmMain);
    } // setupUi

    void retranslateUi(QWidget *frmMain)
    {
        dateEdit->setDisplayFormat(QApplication::translate("frmMain", "yyyy\345\271\264MM\346\234\210dd\346\227\245", nullptr));
        btnOk->setText(QApplication::translate("frmMain", "\347\224\237\346\210\220", nullptr));
        ckDate->setText(QApplication::translate("frmMain", "\346\227\266\351\227\264\351\231\220\345\210\266", nullptr));
        ckCount->setText(QApplication::translate("frmMain", "\346\225\260\351\207\217\351\231\220\345\210\266", nullptr));
        btnClose->setText(QApplication::translate("frmMain", "\345\205\263\351\227\255", nullptr));
        ckRun->setText(QApplication::translate("frmMain", "\350\277\220\350\241\214\351\231\220\345\210\266", nullptr));
        label->setText(QApplication::translate("frmMain", "\345\210\206\351\222\237\350\207\252\345\212\250\345\205\263\351\227\255", nullptr));
        Q_UNUSED(frmMain);
    } // retranslateUi

};

namespace Ui {
    class frmMain: public Ui_frmMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
