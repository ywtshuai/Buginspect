/********************************************************************************
** Form generated from reading UI file 'frmsavelog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSAVELOG_H
#define UI_FRMSAVELOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmSaveLog
{
public:
    QHBoxLayout *horizontalLayout;
    QTextEdit *txtMain;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QComboBox *cboxSize;
    QComboBox *cboxRow;
    QComboBox *cboxType;
    QLabel *labSize;
    QLabel *labRow;
    QLabel *labType;
    QLabel *labPort;
    QLineEdit *txtPort;
    QListWidget *listType;
    QCheckBox *ckSave;
    QCheckBox *ckNet;
    QCheckBox *ckTimer;
    QPushButton *btnLog;

    void setupUi(QWidget *frmSaveLog)
    {
        if (frmSaveLog->objectName().isEmpty())
            frmSaveLog->setObjectName(QString::fromUtf8("frmSaveLog"));
        frmSaveLog->resize(800, 600);
        horizontalLayout = new QHBoxLayout(frmSaveLog);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        txtMain = new QTextEdit(frmSaveLog);
        txtMain->setObjectName(QString::fromUtf8("txtMain"));

        horizontalLayout->addWidget(txtMain);

        frame = new QFrame(frmSaveLog);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMinimumSize(QSize(200, 0));
        frame->setMaximumSize(QSize(200, 16777215));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        cboxSize = new QComboBox(frame);
        cboxSize->setObjectName(QString::fromUtf8("cboxSize"));

        gridLayout->addWidget(cboxSize, 1, 1, 1, 1);

        cboxRow = new QComboBox(frame);
        cboxRow->setObjectName(QString::fromUtf8("cboxRow"));

        gridLayout->addWidget(cboxRow, 2, 1, 1, 1);

        cboxType = new QComboBox(frame);
        cboxType->setObjectName(QString::fromUtf8("cboxType"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cboxType->sizePolicy().hasHeightForWidth());
        cboxType->setSizePolicy(sizePolicy);

        gridLayout->addWidget(cboxType, 0, 1, 1, 1);

        labSize = new QLabel(frame);
        labSize->setObjectName(QString::fromUtf8("labSize"));

        gridLayout->addWidget(labSize, 1, 0, 1, 1);

        labRow = new QLabel(frame);
        labRow->setObjectName(QString::fromUtf8("labRow"));

        gridLayout->addWidget(labRow, 2, 0, 1, 1);

        labType = new QLabel(frame);
        labType->setObjectName(QString::fromUtf8("labType"));

        gridLayout->addWidget(labType, 0, 0, 1, 1);

        labPort = new QLabel(frame);
        labPort->setObjectName(QString::fromUtf8("labPort"));

        gridLayout->addWidget(labPort, 3, 0, 1, 1);

        txtPort = new QLineEdit(frame);
        txtPort->setObjectName(QString::fromUtf8("txtPort"));

        gridLayout->addWidget(txtPort, 3, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        listType = new QListWidget(frame);
        listType->setObjectName(QString::fromUtf8("listType"));

        verticalLayout->addWidget(listType);

        ckSave = new QCheckBox(frame);
        ckSave->setObjectName(QString::fromUtf8("ckSave"));

        verticalLayout->addWidget(ckSave);

        ckNet = new QCheckBox(frame);
        ckNet->setObjectName(QString::fromUtf8("ckNet"));

        verticalLayout->addWidget(ckNet);

        ckTimer = new QCheckBox(frame);
        ckTimer->setObjectName(QString::fromUtf8("ckTimer"));

        verticalLayout->addWidget(ckTimer);

        btnLog = new QPushButton(frame);
        btnLog->setObjectName(QString::fromUtf8("btnLog"));

        verticalLayout->addWidget(btnLog);


        horizontalLayout->addWidget(frame);


        retranslateUi(frmSaveLog);

        QMetaObject::connectSlotsByName(frmSaveLog);
    } // setupUi

    void retranslateUi(QWidget *frmSaveLog)
    {
        frmSaveLog->setWindowTitle(QApplication::translate("frmSaveLog", "Form", nullptr));
        labSize->setText(QApplication::translate("frmSaveLog", "\346\226\207\344\273\266\345\244\247\345\260\217", nullptr));
        labRow->setText(QApplication::translate("frmSaveLog", "\346\226\207\344\273\266\350\241\214\346\225\260", nullptr));
        labType->setText(QApplication::translate("frmSaveLog", "\346\266\210\346\201\257\347\261\273\345\236\213", nullptr));
        labPort->setText(QApplication::translate("frmSaveLog", "\347\233\221\345\220\254\347\253\257\345\217\243", nullptr));
        txtPort->setText(QApplication::translate("frmSaveLog", "6000", nullptr));
        ckSave->setText(QApplication::translate("frmSaveLog", "\345\274\200\345\220\257\346\227\245\345\277\227\351\207\215\345\256\232\345\220\221", nullptr));
        ckNet->setText(QApplication::translate("frmSaveLog", "\346\227\245\345\277\227\350\276\223\345\207\272\345\210\260\347\275\221\347\273\234", nullptr));
        ckTimer->setText(QApplication::translate("frmSaveLog", "\345\256\232\346\227\266\345\231\250\346\211\223\345\215\260\346\266\210\346\201\257", nullptr));
        btnLog->setText(QApplication::translate("frmSaveLog", "\346\211\213\345\212\250\346\217\222\345\205\245\346\266\210\346\201\257", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSaveLog: public Ui_frmSaveLog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSAVELOG_H
