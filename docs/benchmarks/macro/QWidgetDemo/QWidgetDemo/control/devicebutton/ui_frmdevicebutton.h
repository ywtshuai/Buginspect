/********************************************************************************
** Form generated from reading UI file 'frmdevicebutton.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMDEVICEBUTTON_H
#define UI_FRMDEVICEBUTTON_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmDeviceButton
{
public:
    QHBoxLayout *horizontalLayout;
    QLabel *labMap;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QPushButton *btnCircle;
    QPushButton *btnPolice;
    QPushButton *btnBubble;
    QPushButton *btnBubble2;
    QPushButton *btnMsg;
    QPushButton *btnMsg2;
    QFrame *line;
    QPushButton *btnGreen;
    QPushButton *btnBlue;
    QPushButton *btnRed;
    QPushButton *btnGray;
    QPushButton *btnBlack;
    QPushButton *btnPurple;
    QPushButton *btnYellow;
    QCheckBox *ckCanMove;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *frmDeviceButton)
    {
        if (frmDeviceButton->objectName().isEmpty())
            frmDeviceButton->setObjectName(QString::fromUtf8("frmDeviceButton"));
        frmDeviceButton->resize(900, 600);
        horizontalLayout = new QHBoxLayout(frmDeviceButton);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        labMap = new QLabel(frmDeviceButton);
        labMap->setObjectName(QString::fromUtf8("labMap"));
        labMap->setFrameShape(QFrame::Box);
        labMap->setFrameShadow(QFrame::Sunken);
        labMap->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(labMap);

        frame = new QFrame(frmDeviceButton);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMaximumSize(QSize(100, 16777215));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        btnCircle = new QPushButton(frame);
        btnCircle->setObjectName(QString::fromUtf8("btnCircle"));

        verticalLayout->addWidget(btnCircle);

        btnPolice = new QPushButton(frame);
        btnPolice->setObjectName(QString::fromUtf8("btnPolice"));

        verticalLayout->addWidget(btnPolice);

        btnBubble = new QPushButton(frame);
        btnBubble->setObjectName(QString::fromUtf8("btnBubble"));

        verticalLayout->addWidget(btnBubble);

        btnBubble2 = new QPushButton(frame);
        btnBubble2->setObjectName(QString::fromUtf8("btnBubble2"));

        verticalLayout->addWidget(btnBubble2);

        btnMsg = new QPushButton(frame);
        btnMsg->setObjectName(QString::fromUtf8("btnMsg"));

        verticalLayout->addWidget(btnMsg);

        btnMsg2 = new QPushButton(frame);
        btnMsg2->setObjectName(QString::fromUtf8("btnMsg2"));

        verticalLayout->addWidget(btnMsg2);

        line = new QFrame(frame);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(line);

        btnGreen = new QPushButton(frame);
        btnGreen->setObjectName(QString::fromUtf8("btnGreen"));

        verticalLayout->addWidget(btnGreen);

        btnBlue = new QPushButton(frame);
        btnBlue->setObjectName(QString::fromUtf8("btnBlue"));

        verticalLayout->addWidget(btnBlue);

        btnRed = new QPushButton(frame);
        btnRed->setObjectName(QString::fromUtf8("btnRed"));

        verticalLayout->addWidget(btnRed);

        btnGray = new QPushButton(frame);
        btnGray->setObjectName(QString::fromUtf8("btnGray"));

        verticalLayout->addWidget(btnGray);

        btnBlack = new QPushButton(frame);
        btnBlack->setObjectName(QString::fromUtf8("btnBlack"));

        verticalLayout->addWidget(btnBlack);

        btnPurple = new QPushButton(frame);
        btnPurple->setObjectName(QString::fromUtf8("btnPurple"));

        verticalLayout->addWidget(btnPurple);

        btnYellow = new QPushButton(frame);
        btnYellow->setObjectName(QString::fromUtf8("btnYellow"));

        verticalLayout->addWidget(btnYellow);

        ckCanMove = new QCheckBox(frame);
        ckCanMove->setObjectName(QString::fromUtf8("ckCanMove"));

        verticalLayout->addWidget(ckCanMove);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(frame);


        retranslateUi(frmDeviceButton);

        QMetaObject::connectSlotsByName(frmDeviceButton);
    } // setupUi

    void retranslateUi(QWidget *frmDeviceButton)
    {
        frmDeviceButton->setWindowTitle(QApplication::translate("frmDeviceButton", "Form", nullptr));
        labMap->setText(QString());
        btnCircle->setText(QApplication::translate("frmDeviceButton", "\345\234\206\345\275\242", nullptr));
        btnPolice->setText(QApplication::translate("frmDeviceButton", "\350\255\246\345\257\237", nullptr));
        btnBubble->setText(QApplication::translate("frmDeviceButton", "\346\260\224\346\263\241", nullptr));
        btnBubble2->setText(QApplication::translate("frmDeviceButton", "\346\260\224\346\263\2412", nullptr));
        btnMsg->setText(QApplication::translate("frmDeviceButton", "\346\266\210\346\201\257", nullptr));
        btnMsg2->setText(QApplication::translate("frmDeviceButton", "\346\266\210\346\201\2572", nullptr));
        btnGreen->setText(QApplication::translate("frmDeviceButton", "\347\273\277\350\211\262", nullptr));
        btnBlue->setText(QApplication::translate("frmDeviceButton", "\350\223\235\350\211\262", nullptr));
        btnRed->setText(QApplication::translate("frmDeviceButton", "\347\272\242\350\211\262", nullptr));
        btnGray->setText(QApplication::translate("frmDeviceButton", "\347\201\260\350\211\262", nullptr));
        btnBlack->setText(QApplication::translate("frmDeviceButton", "\351\273\221\350\211\262", nullptr));
        btnPurple->setText(QApplication::translate("frmDeviceButton", "\347\264\253\350\211\262", nullptr));
        btnYellow->setText(QApplication::translate("frmDeviceButton", "\351\273\204\350\211\262", nullptr));
        ckCanMove->setText(QApplication::translate("frmDeviceButton", "\345\217\257\347\247\273\345\212\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmDeviceButton: public Ui_frmDeviceButton {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMDEVICEBUTTON_H
