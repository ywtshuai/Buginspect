/********************************************************************************
** Form generated from reading UI file 'frmudpserver.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMUDPSERVER_H
#define UI_FRMUDPSERVER_H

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

class Ui_frmUdpServer
{
public:
    QGridLayout *gridLayout;
    QTextEdit *txtMain;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QCheckBox *ckHexReceive;
    QCheckBox *ckHexSend;
    QCheckBox *ckAscii;
    QCheckBox *ckShow;
    QCheckBox *ckDebug;
    QCheckBox *ckAutoSend;
    QComboBox *cboxInterval;
    QLabel *labListenIP;
    QComboBox *cboxListenIP;
    QLabel *labListenPort;
    QLineEdit *txtListenPort;
    QPushButton *btnListen;
    QPushButton *btnSave;
    QPushButton *btnClear;
    QPushButton *btnRemove;
    QLabel *labCount;
    QListWidget *listWidget;
    QCheckBox *ckSelectAll;
    QWidget *widget;
    QHBoxLayout *layUdpServer;
    QComboBox *cboxData;
    QPushButton *btnSend;

    void setupUi(QWidget *frmUdpServer)
    {
        if (frmUdpServer->objectName().isEmpty())
            frmUdpServer->setObjectName(QString::fromUtf8("frmUdpServer"));
        frmUdpServer->resize(800, 600);
        gridLayout = new QGridLayout(frmUdpServer);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(6, 6, 6, 6);
        txtMain = new QTextEdit(frmUdpServer);
        txtMain->setObjectName(QString::fromUtf8("txtMain"));
        txtMain->setReadOnly(true);

        gridLayout->addWidget(txtMain, 0, 0, 1, 1);

        frame = new QFrame(frmUdpServer);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMinimumSize(QSize(170, 0));
        frame->setMaximumSize(QSize(170, 16777215));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(6, 6, 6, 6);
        ckHexReceive = new QCheckBox(frame);
        ckHexReceive->setObjectName(QString::fromUtf8("ckHexReceive"));

        verticalLayout->addWidget(ckHexReceive);

        ckHexSend = new QCheckBox(frame);
        ckHexSend->setObjectName(QString::fromUtf8("ckHexSend"));

        verticalLayout->addWidget(ckHexSend);

        ckAscii = new QCheckBox(frame);
        ckAscii->setObjectName(QString::fromUtf8("ckAscii"));

        verticalLayout->addWidget(ckAscii);

        ckShow = new QCheckBox(frame);
        ckShow->setObjectName(QString::fromUtf8("ckShow"));

        verticalLayout->addWidget(ckShow);

        ckDebug = new QCheckBox(frame);
        ckDebug->setObjectName(QString::fromUtf8("ckDebug"));

        verticalLayout->addWidget(ckDebug);

        ckAutoSend = new QCheckBox(frame);
        ckAutoSend->setObjectName(QString::fromUtf8("ckAutoSend"));

        verticalLayout->addWidget(ckAutoSend);

        cboxInterval = new QComboBox(frame);
        cboxInterval->setObjectName(QString::fromUtf8("cboxInterval"));

        verticalLayout->addWidget(cboxInterval);

        labListenIP = new QLabel(frame);
        labListenIP->setObjectName(QString::fromUtf8("labListenIP"));

        verticalLayout->addWidget(labListenIP);

        cboxListenIP = new QComboBox(frame);
        cboxListenIP->setObjectName(QString::fromUtf8("cboxListenIP"));

        verticalLayout->addWidget(cboxListenIP);

        labListenPort = new QLabel(frame);
        labListenPort->setObjectName(QString::fromUtf8("labListenPort"));

        verticalLayout->addWidget(labListenPort);

        txtListenPort = new QLineEdit(frame);
        txtListenPort->setObjectName(QString::fromUtf8("txtListenPort"));

        verticalLayout->addWidget(txtListenPort);

        btnListen = new QPushButton(frame);
        btnListen->setObjectName(QString::fromUtf8("btnListen"));

        verticalLayout->addWidget(btnListen);

        btnSave = new QPushButton(frame);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));

        verticalLayout->addWidget(btnSave);

        btnClear = new QPushButton(frame);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        verticalLayout->addWidget(btnClear);

        btnRemove = new QPushButton(frame);
        btnRemove->setObjectName(QString::fromUtf8("btnRemove"));

        verticalLayout->addWidget(btnRemove);

        labCount = new QLabel(frame);
        labCount->setObjectName(QString::fromUtf8("labCount"));
        labCount->setMinimumSize(QSize(0, 25));
        labCount->setFrameShape(QFrame::Box);
        labCount->setFrameShadow(QFrame::Sunken);
        labCount->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labCount);

        listWidget = new QListWidget(frame);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));

        verticalLayout->addWidget(listWidget);

        ckSelectAll = new QCheckBox(frame);
        ckSelectAll->setObjectName(QString::fromUtf8("ckSelectAll"));

        verticalLayout->addWidget(ckSelectAll);


        gridLayout->addWidget(frame, 0, 1, 2, 1);

        widget = new QWidget(frmUdpServer);
        widget->setObjectName(QString::fromUtf8("widget"));
        layUdpServer = new QHBoxLayout(widget);
        layUdpServer->setObjectName(QString::fromUtf8("layUdpServer"));
        layUdpServer->setContentsMargins(0, 0, 0, 0);
        cboxData = new QComboBox(widget);
        cboxData->setObjectName(QString::fromUtf8("cboxData"));
        QSizePolicy sizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cboxData->sizePolicy().hasHeightForWidth());
        cboxData->setSizePolicy(sizePolicy);
        cboxData->setEditable(true);

        layUdpServer->addWidget(cboxData);

        btnSend = new QPushButton(widget);
        btnSend->setObjectName(QString::fromUtf8("btnSend"));
        btnSend->setMinimumSize(QSize(80, 0));
        btnSend->setMaximumSize(QSize(80, 16777215));

        layUdpServer->addWidget(btnSend);


        gridLayout->addWidget(widget, 1, 0, 1, 1);

        QWidget::setTabOrder(txtMain, cboxData);
        QWidget::setTabOrder(cboxData, btnSend);
        QWidget::setTabOrder(btnSend, ckHexReceive);
        QWidget::setTabOrder(ckHexReceive, ckHexSend);
        QWidget::setTabOrder(ckHexSend, ckAscii);
        QWidget::setTabOrder(ckAscii, ckShow);
        QWidget::setTabOrder(ckShow, ckDebug);
        QWidget::setTabOrder(ckDebug, ckAutoSend);
        QWidget::setTabOrder(ckAutoSend, cboxInterval);
        QWidget::setTabOrder(cboxInterval, cboxListenIP);
        QWidget::setTabOrder(cboxListenIP, txtListenPort);
        QWidget::setTabOrder(txtListenPort, btnListen);
        QWidget::setTabOrder(btnListen, btnSave);
        QWidget::setTabOrder(btnSave, btnClear);
        QWidget::setTabOrder(btnClear, listWidget);
        QWidget::setTabOrder(listWidget, ckSelectAll);

        retranslateUi(frmUdpServer);

        QMetaObject::connectSlotsByName(frmUdpServer);
    } // setupUi

    void retranslateUi(QWidget *frmUdpServer)
    {
        frmUdpServer->setWindowTitle(QApplication::translate("frmUdpServer", "Form", nullptr));
        ckHexReceive->setText(QApplication::translate("frmUdpServer", "16\350\277\233\345\210\266\346\216\245\346\224\266", nullptr));
        ckHexSend->setText(QApplication::translate("frmUdpServer", "16\350\277\233\345\210\266\345\217\221\351\200\201", nullptr));
        ckAscii->setText(QApplication::translate("frmUdpServer", "\346\216\247\345\210\266\345\255\227\347\254\246", nullptr));
        ckShow->setText(QApplication::translate("frmUdpServer", "\346\232\202\345\201\234\346\230\276\347\244\272", nullptr));
        ckDebug->setText(QApplication::translate("frmUdpServer", "\346\250\241\346\213\237\350\256\276\345\244\207", nullptr));
        ckAutoSend->setText(QApplication::translate("frmUdpServer", "\345\256\232\346\227\266\345\217\221\351\200\201", nullptr));
        labListenIP->setText(QApplication::translate("frmUdpServer", "\347\233\221\345\220\254\345\234\260\345\235\200", nullptr));
        labListenPort->setText(QApplication::translate("frmUdpServer", "\347\233\221\345\220\254\347\253\257\345\217\243", nullptr));
        btnListen->setText(QApplication::translate("frmUdpServer", "\347\233\221\345\220\254", nullptr));
        btnSave->setText(QApplication::translate("frmUdpServer", "\344\277\235\345\255\230", nullptr));
        btnClear->setText(QApplication::translate("frmUdpServer", "\346\270\205\347\251\272", nullptr));
        btnRemove->setText(QApplication::translate("frmUdpServer", "\347\247\273\351\231\244", nullptr));
        labCount->setText(QApplication::translate("frmUdpServer", "\345\205\261 0 \344\270\252\345\256\242\346\210\267\347\253\257", nullptr));
        ckSelectAll->setText(QApplication::translate("frmUdpServer", "\345\257\271\346\211\200\346\234\211\345\256\242\346\210\267\347\253\257\345\217\221\351\200\201", nullptr));
        btnSend->setText(QApplication::translate("frmUdpServer", "\345\217\221\351\200\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmUdpServer: public Ui_frmUdpServer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMUDPSERVER_H
