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
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMain
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *frm;
    QGridLayout *gridLayout;
    QToolButton *btnCOMTool;
    QToolButton *btnTCPTool;
    QToolButton *btnCOMTCPTool;
    QToolButton *btnAddressTool;
    QToolButton *btnZhangLiTool;
    QToolButton *btnZhangLi5Tool;
    QToolButton *btnMaiChongTool;
    QToolButton *btnHostTool;
    QToolButton *btnLinkTool;
    QToolButton *btnPlot;
    QToolButton *btnDefence;
    QToolButton *btnConfig;

    void setupUi(QWidget *frmMain)
    {
        if (frmMain->objectName().isEmpty())
            frmMain->setObjectName(QString::fromUtf8("frmMain"));
        frmMain->resize(800, 480);
        frmMain->setStyleSheet(QString::fromUtf8("QWidget#frm{\n"
"background-image: url(:/image/main2.jpg);\n"
"}\n"
"QToolButton{\n"
"font: 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"color:#E7ECF0;\n"
"background-color:rgba(0,0,0,0);\n"
"border-style:none;\n"
"}"));
        verticalLayout = new QVBoxLayout(frmMain);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        frm = new QWidget(frmMain);
        frm->setObjectName(QString::fromUtf8("frm"));
        gridLayout = new QGridLayout(frm);
        gridLayout->setSpacing(6);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(30, 30, 30, 30);
        btnCOMTool = new QToolButton(frm);
        btnCOMTool->setObjectName(QString::fromUtf8("btnCOMTool"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnCOMTool->sizePolicy().hasHeightForWidth());
        btnCOMTool->setSizePolicy(sizePolicy);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/PNG112.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCOMTool->setIcon(icon);
        btnCOMTool->setIconSize(QSize(100, 100));
        btnCOMTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnCOMTool, 0, 0, 1, 1);

        btnTCPTool = new QToolButton(frm);
        btnTCPTool->setObjectName(QString::fromUtf8("btnTCPTool"));
        sizePolicy.setHeightForWidth(btnTCPTool->sizePolicy().hasHeightForWidth());
        btnTCPTool->setSizePolicy(sizePolicy);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/image/PNG100.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnTCPTool->setIcon(icon1);
        btnTCPTool->setIconSize(QSize(100, 100));
        btnTCPTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnTCPTool, 0, 1, 1, 1);

        btnCOMTCPTool = new QToolButton(frm);
        btnCOMTCPTool->setObjectName(QString::fromUtf8("btnCOMTCPTool"));
        sizePolicy.setHeightForWidth(btnCOMTCPTool->sizePolicy().hasHeightForWidth());
        btnCOMTCPTool->setSizePolicy(sizePolicy);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/image/PNG99.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCOMTCPTool->setIcon(icon2);
        btnCOMTCPTool->setIconSize(QSize(100, 100));
        btnCOMTCPTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnCOMTCPTool, 0, 2, 1, 1);

        btnAddressTool = new QToolButton(frm);
        btnAddressTool->setObjectName(QString::fromUtf8("btnAddressTool"));
        sizePolicy.setHeightForWidth(btnAddressTool->sizePolicy().hasHeightForWidth());
        btnAddressTool->setSizePolicy(sizePolicy);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/image/PNG101.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnAddressTool->setIcon(icon3);
        btnAddressTool->setIconSize(QSize(100, 100));
        btnAddressTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnAddressTool, 0, 3, 1, 1);

        btnZhangLiTool = new QToolButton(frm);
        btnZhangLiTool->setObjectName(QString::fromUtf8("btnZhangLiTool"));
        sizePolicy.setHeightForWidth(btnZhangLiTool->sizePolicy().hasHeightForWidth());
        btnZhangLiTool->setSizePolicy(sizePolicy);
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/image/PNG103.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnZhangLiTool->setIcon(icon4);
        btnZhangLiTool->setIconSize(QSize(100, 100));
        btnZhangLiTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnZhangLiTool, 1, 0, 1, 1);

        btnZhangLi5Tool = new QToolButton(frm);
        btnZhangLi5Tool->setObjectName(QString::fromUtf8("btnZhangLi5Tool"));
        sizePolicy.setHeightForWidth(btnZhangLi5Tool->sizePolicy().hasHeightForWidth());
        btnZhangLi5Tool->setSizePolicy(sizePolicy);
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/image/PNG104.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnZhangLi5Tool->setIcon(icon5);
        btnZhangLi5Tool->setIconSize(QSize(100, 100));
        btnZhangLi5Tool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnZhangLi5Tool, 1, 1, 1, 1);

        btnMaiChongTool = new QToolButton(frm);
        btnMaiChongTool->setObjectName(QString::fromUtf8("btnMaiChongTool"));
        sizePolicy.setHeightForWidth(btnMaiChongTool->sizePolicy().hasHeightForWidth());
        btnMaiChongTool->setSizePolicy(sizePolicy);
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/image/PNG105.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnMaiChongTool->setIcon(icon6);
        btnMaiChongTool->setIconSize(QSize(100, 100));
        btnMaiChongTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnMaiChongTool, 1, 2, 1, 1);

        btnHostTool = new QToolButton(frm);
        btnHostTool->setObjectName(QString::fromUtf8("btnHostTool"));
        sizePolicy.setHeightForWidth(btnHostTool->sizePolicy().hasHeightForWidth());
        btnHostTool->setSizePolicy(sizePolicy);
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/image/PNG108.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnHostTool->setIcon(icon7);
        btnHostTool->setIconSize(QSize(100, 100));
        btnHostTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnHostTool, 1, 3, 1, 1);

        btnLinkTool = new QToolButton(frm);
        btnLinkTool->setObjectName(QString::fromUtf8("btnLinkTool"));
        sizePolicy.setHeightForWidth(btnLinkTool->sizePolicy().hasHeightForWidth());
        btnLinkTool->setSizePolicy(sizePolicy);
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/image/PNG109.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnLinkTool->setIcon(icon8);
        btnLinkTool->setIconSize(QSize(100, 100));
        btnLinkTool->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnLinkTool, 2, 0, 1, 1);

        btnPlot = new QToolButton(frm);
        btnPlot->setObjectName(QString::fromUtf8("btnPlot"));
        sizePolicy.setHeightForWidth(btnPlot->sizePolicy().hasHeightForWidth());
        btnPlot->setSizePolicy(sizePolicy);
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/image/PNG110.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPlot->setIcon(icon9);
        btnPlot->setIconSize(QSize(100, 100));
        btnPlot->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnPlot, 2, 1, 1, 1);

        btnDefence = new QToolButton(frm);
        btnDefence->setObjectName(QString::fromUtf8("btnDefence"));
        sizePolicy.setHeightForWidth(btnDefence->sizePolicy().hasHeightForWidth());
        btnDefence->setSizePolicy(sizePolicy);
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/image/PNG111.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDefence->setIcon(icon10);
        btnDefence->setIconSize(QSize(100, 100));
        btnDefence->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnDefence, 2, 2, 1, 1);

        btnConfig = new QToolButton(frm);
        btnConfig->setObjectName(QString::fromUtf8("btnConfig"));
        sizePolicy.setHeightForWidth(btnConfig->sizePolicy().hasHeightForWidth());
        btnConfig->setSizePolicy(sizePolicy);
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/image/PNG114.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnConfig->setIcon(icon11);
        btnConfig->setIconSize(QSize(100, 100));
        btnConfig->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        gridLayout->addWidget(btnConfig, 2, 3, 1, 1);


        verticalLayout->addWidget(frm);


        retranslateUi(frmMain);

        QMetaObject::connectSlotsByName(frmMain);
    } // setupUi

    void retranslateUi(QWidget *frmMain)
    {
        frmMain->setWindowTitle(QApplication::translate("frmMain", "Dialog", nullptr));
        btnCOMTool->setText(QApplication::translate("frmMain", "\346\233\264\346\215\242\350\203\214\346\231\257", nullptr));
        btnTCPTool->setText(QApplication::translate("frmMain", "\351\200\200\345\207\272\347\263\273\347\273\237", nullptr));
        btnCOMTCPTool->setText(QApplication::translate("frmMain", "\344\270\262\345\217\243\350\275\254\347\275\221\347\273\234\345\267\245\345\205\267", nullptr));
        btnAddressTool->setText(QApplication::translate("frmMain", "\350\256\276\345\244\207\350\260\203\350\257\225\345\267\245\345\205\267", nullptr));
        btnZhangLiTool->setText(QApplication::translate("frmMain", "\345\274\240\345\212\233\346\211\271\351\207\217\351\205\215\347\275\256\345\267\245\345\205\267", nullptr));
        btnZhangLi5Tool->setText(QApplication::translate("frmMain", "5\351\201\223\345\274\240\345\212\233\350\260\203\350\257\225\345\267\245\345\205\267", nullptr));
        btnMaiChongTool->setText(QApplication::translate("frmMain", "\350\204\211\345\206\262\344\270\273\346\234\272\350\260\203\350\257\225\345\267\245\345\205\267", nullptr));
        btnHostTool->setText(QApplication::translate("frmMain", "\344\270\273\346\234\272\345\206\205\351\203\250\350\260\203\350\257\225\345\267\245\345\205\267", nullptr));
        btnLinkTool->setText(QApplication::translate("frmMain", "\350\201\224\345\212\250\346\250\241\345\235\227\350\260\203\350\257\225\345\267\245\345\205\267", nullptr));
        btnPlot->setText(QApplication::translate("frmMain", "\345\274\240\345\212\233\346\233\262\347\272\277\345\233\276", nullptr));
        btnDefence->setText(QApplication::translate("frmMain", "\351\230\262\345\214\272\347\256\241\347\220\206", nullptr));
        btnConfig->setText(QApplication::translate("frmMain", "\347\263\273\347\273\237\351\205\215\347\275\256", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmMain: public Ui_frmMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
