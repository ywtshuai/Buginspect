/********************************************************************************
** Form generated from reading UI file 'frmsaveruntime.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSAVERUNTIME_H
#define UI_FRMSAVERUNTIME_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmSaveRunTime
{
public:
    QHBoxLayout *horizontalLayout;
    QTextEdit *txtMain;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QCheckBox *checkBox;
    QPushButton *btnAppend;
    QPushButton *btnUpdate;
    QPushButton *btnOpen;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *frmSaveRunTime)
    {
        if (frmSaveRunTime->objectName().isEmpty())
            frmSaveRunTime->setObjectName(QString::fromUtf8("frmSaveRunTime"));
        frmSaveRunTime->resize(800, 600);
        horizontalLayout = new QHBoxLayout(frmSaveRunTime);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        txtMain = new QTextEdit(frmSaveRunTime);
        txtMain->setObjectName(QString::fromUtf8("txtMain"));

        horizontalLayout->addWidget(txtMain);

        frame = new QFrame(frmSaveRunTime);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMinimumSize(QSize(200, 0));
        frame->setMaximumSize(QSize(200, 16777215));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        checkBox = new QCheckBox(frame);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));

        verticalLayout->addWidget(checkBox);

        btnAppend = new QPushButton(frame);
        btnAppend->setObjectName(QString::fromUtf8("btnAppend"));
        btnAppend->setMinimumSize(QSize(130, 0));

        verticalLayout->addWidget(btnAppend);

        btnUpdate = new QPushButton(frame);
        btnUpdate->setObjectName(QString::fromUtf8("btnUpdate"));
        btnUpdate->setMinimumSize(QSize(130, 0));

        verticalLayout->addWidget(btnUpdate);

        btnOpen = new QPushButton(frame);
        btnOpen->setObjectName(QString::fromUtf8("btnOpen"));
        btnOpen->setMinimumSize(QSize(130, 0));

        verticalLayout->addWidget(btnOpen);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(frame);


        retranslateUi(frmSaveRunTime);

        QMetaObject::connectSlotsByName(frmSaveRunTime);
    } // setupUi

    void retranslateUi(QWidget *frmSaveRunTime)
    {
        frmSaveRunTime->setWindowTitle(QApplication::translate("frmSaveRunTime", "Form", nullptr));
        checkBox->setText(QApplication::translate("frmSaveRunTime", "\345\220\257\345\212\250\350\277\220\350\241\214\346\227\266\351\227\264\350\256\260\345\275\225", nullptr));
        btnAppend->setText(QApplication::translate("frmSaveRunTime", "\346\217\222\345\205\245\344\270\200\346\235\241\350\256\260\345\275\225", nullptr));
        btnUpdate->setText(QApplication::translate("frmSaveRunTime", "\346\233\264\346\226\260\344\270\200\346\235\241\350\256\260\345\275\225", nullptr));
        btnOpen->setText(QApplication::translate("frmSaveRunTime", "\346\211\223\345\274\200\350\256\260\345\275\225\346\226\207\344\273\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSaveRunTime: public Ui_frmSaveRunTime {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSAVERUNTIME_H
