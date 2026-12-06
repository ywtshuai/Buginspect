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
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmMain
{
public:
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *tab1;
    QHBoxLayout *horizontalLayout;
    QTextEdit *txtMain1;
    QWidget *widget1;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_3;
    QLabel *labListenPort1;
    QLineEdit *txtListenPort1;
    QPushButton *btnListen1;
    QPushButton *btnClear1;
    QLabel *labCount1;
    QListWidget *listWidget1;
    QWidget *tab2;
    QHBoxLayout *horizontalLayout_2;
    QTextEdit *txtMain2;
    QWidget *widget2;
    QGridLayout *gridLayout_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *labListenPort2;
    QLineEdit *txtListenPort2;
    QPushButton *btnListen2;
    QPushButton *btnClear2;
    QLabel *labCount2;
    QListWidget *listWidget2;

    void setupUi(QWidget *frmMain)
    {
        if (frmMain->objectName().isEmpty())
            frmMain->setObjectName(QString::fromUtf8("frmMain"));
        frmMain->resize(800, 600);
        verticalLayout = new QVBoxLayout(frmMain);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        tabWidget = new QTabWidget(frmMain);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab1 = new QWidget();
        tab1->setObjectName(QString::fromUtf8("tab1"));
        horizontalLayout = new QHBoxLayout(tab1);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(6, 6, 6, 6);
        txtMain1 = new QTextEdit(tab1);
        txtMain1->setObjectName(QString::fromUtf8("txtMain1"));
        txtMain1->setReadOnly(true);

        horizontalLayout->addWidget(txtMain1);

        widget1 = new QWidget(tab1);
        widget1->setObjectName(QString::fromUtf8("widget1"));
        widget1->setMaximumSize(QSize(230, 16777215));
        gridLayout = new QGridLayout(widget1);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        labListenPort1 = new QLabel(widget1);
        labListenPort1->setObjectName(QString::fromUtf8("labListenPort1"));

        horizontalLayout_3->addWidget(labListenPort1);

        txtListenPort1 = new QLineEdit(widget1);
        txtListenPort1->setObjectName(QString::fromUtf8("txtListenPort1"));

        horizontalLayout_3->addWidget(txtListenPort1);


        gridLayout->addLayout(horizontalLayout_3, 0, 0, 1, 2);

        btnListen1 = new QPushButton(widget1);
        btnListen1->setObjectName(QString::fromUtf8("btnListen1"));

        gridLayout->addWidget(btnListen1, 1, 0, 1, 1);

        btnClear1 = new QPushButton(widget1);
        btnClear1->setObjectName(QString::fromUtf8("btnClear1"));

        gridLayout->addWidget(btnClear1, 1, 1, 1, 1);

        labCount1 = new QLabel(widget1);
        labCount1->setObjectName(QString::fromUtf8("labCount1"));
        labCount1->setMinimumSize(QSize(0, 25));
        labCount1->setFrameShape(QFrame::Box);
        labCount1->setFrameShadow(QFrame::Sunken);
        labCount1->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(labCount1, 2, 0, 1, 2);

        listWidget1 = new QListWidget(widget1);
        listWidget1->setObjectName(QString::fromUtf8("listWidget1"));

        gridLayout->addWidget(listWidget1, 3, 0, 1, 2);


        horizontalLayout->addWidget(widget1);

        tabWidget->addTab(tab1, QString());
        tab2 = new QWidget();
        tab2->setObjectName(QString::fromUtf8("tab2"));
        horizontalLayout_2 = new QHBoxLayout(tab2);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(6, 6, 6, 6);
        txtMain2 = new QTextEdit(tab2);
        txtMain2->setObjectName(QString::fromUtf8("txtMain2"));
        txtMain2->setReadOnly(true);

        horizontalLayout_2->addWidget(txtMain2);

        widget2 = new QWidget(tab2);
        widget2->setObjectName(QString::fromUtf8("widget2"));
        widget2->setMaximumSize(QSize(230, 16777215));
        gridLayout_2 = new QGridLayout(widget2);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        labListenPort2 = new QLabel(widget2);
        labListenPort2->setObjectName(QString::fromUtf8("labListenPort2"));

        horizontalLayout_4->addWidget(labListenPort2);

        txtListenPort2 = new QLineEdit(widget2);
        txtListenPort2->setObjectName(QString::fromUtf8("txtListenPort2"));

        horizontalLayout_4->addWidget(txtListenPort2);


        gridLayout_2->addLayout(horizontalLayout_4, 0, 0, 1, 2);

        btnListen2 = new QPushButton(widget2);
        btnListen2->setObjectName(QString::fromUtf8("btnListen2"));

        gridLayout_2->addWidget(btnListen2, 1, 0, 1, 1);

        btnClear2 = new QPushButton(widget2);
        btnClear2->setObjectName(QString::fromUtf8("btnClear2"));

        gridLayout_2->addWidget(btnClear2, 1, 1, 1, 1);

        labCount2 = new QLabel(widget2);
        labCount2->setObjectName(QString::fromUtf8("labCount2"));
        labCount2->setMinimumSize(QSize(0, 25));
        labCount2->setFrameShape(QFrame::Box);
        labCount2->setFrameShadow(QFrame::Sunken);
        labCount2->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(labCount2, 2, 0, 1, 2);

        listWidget2 = new QListWidget(widget2);
        listWidget2->setObjectName(QString::fromUtf8("listWidget2"));

        gridLayout_2->addWidget(listWidget2, 3, 0, 1, 2);


        horizontalLayout_2->addWidget(widget2);

        tabWidget->addTab(tab2, QString());

        verticalLayout->addWidget(tabWidget);


        retranslateUi(frmMain);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(frmMain);
    } // setupUi

    void retranslateUi(QWidget *frmMain)
    {
        frmMain->setWindowTitle(QApplication::translate("frmMain", "Form", nullptr));
        labListenPort1->setText(QApplication::translate("frmMain", "\347\233\221\345\220\254\347\253\257\345\217\243", nullptr));
        btnListen1->setText(QApplication::translate("frmMain", "\347\233\221\345\220\254", nullptr));
        btnClear1->setText(QApplication::translate("frmMain", "\346\270\205\347\251\272", nullptr));
        labCount1->setText(QApplication::translate("frmMain", "\345\205\261 0 \344\270\252\350\277\236\346\216\245", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab1), QApplication::translate("frmMain", "\346\234\215\345\212\241\345\231\2501", nullptr));
        labListenPort2->setText(QApplication::translate("frmMain", "\347\233\221\345\220\254\347\253\257\345\217\243", nullptr));
        btnListen2->setText(QApplication::translate("frmMain", "\347\233\221\345\220\254", nullptr));
        btnClear2->setText(QApplication::translate("frmMain", "\346\270\205\347\251\272", nullptr));
        labCount2->setText(QApplication::translate("frmMain", "\345\205\261 0 \344\270\252\350\277\236\346\216\245", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab2), QApplication::translate("frmMain", "\346\234\215\345\212\241\345\231\2502", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmMain: public Ui_frmMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
