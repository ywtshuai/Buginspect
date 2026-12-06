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
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMain
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *frame;
    QGridLayout *gridLayout;
    QPushButton *btnOk;
    QPushButton *btnStart;
    QPushButton *btnReset;
    QLineEdit *txtAppName;
    QLabel *labInfo;
    QLabel *labCount;

    void setupUi(QWidget *frmMain)
    {
        if (frmMain->objectName().isEmpty())
            frmMain->setObjectName(QString::fromUtf8("frmMain"));
        frmMain->resize(288, 125);
        frmMain->setProperty("sizeGripEnabled", QVariant(false));
        verticalLayout = new QVBoxLayout(frmMain);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(6, 6, 6, 6);
        frame = new QFrame(frmMain);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        gridLayout = new QGridLayout(frame);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        btnOk = new QPushButton(frame);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        btnOk->setMinimumSize(QSize(70, 0));

        gridLayout->addWidget(btnOk, 3, 0, 1, 1);

        btnStart = new QPushButton(frame);
        btnStart->setObjectName(QString::fromUtf8("btnStart"));
        btnStart->setMinimumSize(QSize(70, 0));

        gridLayout->addWidget(btnStart, 3, 1, 1, 1);

        btnReset = new QPushButton(frame);
        btnReset->setObjectName(QString::fromUtf8("btnReset"));

        gridLayout->addWidget(btnReset, 3, 2, 1, 1);

        txtAppName = new QLineEdit(frame);
        txtAppName->setObjectName(QString::fromUtf8("txtAppName"));

        gridLayout->addWidget(txtAppName, 2, 0, 1, 3);

        labInfo = new QLabel(frame);
        labInfo->setObjectName(QString::fromUtf8("labInfo"));

        gridLayout->addWidget(labInfo, 1, 0, 1, 3);

        labCount = new QLabel(frame);
        labCount->setObjectName(QString::fromUtf8("labCount"));

        gridLayout->addWidget(labCount, 0, 0, 1, 3);


        verticalLayout->addWidget(frame);

        QWidget::setTabOrder(txtAppName, btnOk);
        QWidget::setTabOrder(btnOk, btnStart);
        QWidget::setTabOrder(btnStart, btnReset);

        retranslateUi(frmMain);

        QMetaObject::connectSlotsByName(frmMain);
    } // setupUi

    void retranslateUi(QWidget *frmMain)
    {
        btnOk->setText(QApplication::translate("frmMain", "\345\272\224\347\224\250", nullptr));
        btnStart->setText(QApplication::translate("frmMain", "\346\232\202\345\201\234", nullptr));
        btnReset->setText(QApplication::translate("frmMain", "\351\207\215\347\275\256", nullptr));
        labInfo->setText(QApplication::translate("frmMain", "\346\234\200\345\220\216\344\270\200\346\254\241\351\207\215\345\220\257\345\234\250", nullptr));
        labCount->setText(QApplication::translate("frmMain", "\345\267\262\351\207\215\345\220\257 0 \346\254\241", nullptr));
        Q_UNUSED(frmMain);
    } // retranslateUi

};

namespace Ui {
    class frmMain: public Ui_frmMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
