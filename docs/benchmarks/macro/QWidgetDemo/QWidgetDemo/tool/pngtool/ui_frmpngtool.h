/********************************************************************************
** Form generated from reading UI file 'frmpngtool.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMPNGTOOL_H
#define UI_FRMPNGTOOL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmPngTool
{
public:
    QGridLayout *gridLayout;
    QLineEdit *txtFile;
    QPushButton *btnOk;
    QLineEdit *txtDir;
    QPushButton *btnDir;
    QPushButton *btnFile;
    QProgressBar *progress;
    QTextEdit *txtMain;

    void setupUi(QWidget *frmPngTool)
    {
        if (frmPngTool->objectName().isEmpty())
            frmPngTool->setObjectName(QString::fromUtf8("frmPngTool"));
        frmPngTool->resize(800, 600);
        gridLayout = new QGridLayout(frmPngTool);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        txtFile = new QLineEdit(frmPngTool);
        txtFile->setObjectName(QString::fromUtf8("txtFile"));

        gridLayout->addWidget(txtFile, 0, 0, 1, 1);

        btnOk = new QPushButton(frmPngTool);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));

        gridLayout->addWidget(btnOk, 2, 1, 1, 1);

        txtDir = new QLineEdit(frmPngTool);
        txtDir->setObjectName(QString::fromUtf8("txtDir"));

        gridLayout->addWidget(txtDir, 1, 0, 1, 1);

        btnDir = new QPushButton(frmPngTool);
        btnDir->setObjectName(QString::fromUtf8("btnDir"));

        gridLayout->addWidget(btnDir, 1, 1, 1, 1);

        btnFile = new QPushButton(frmPngTool);
        btnFile->setObjectName(QString::fromUtf8("btnFile"));

        gridLayout->addWidget(btnFile, 0, 1, 1, 1);

        progress = new QProgressBar(frmPngTool);
        progress->setObjectName(QString::fromUtf8("progress"));
        progress->setValue(0);
        progress->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(progress, 2, 0, 1, 1);

        txtMain = new QTextEdit(frmPngTool);
        txtMain->setObjectName(QString::fromUtf8("txtMain"));

        gridLayout->addWidget(txtMain, 3, 0, 1, 2);


        retranslateUi(frmPngTool);

        QMetaObject::connectSlotsByName(frmPngTool);
    } // setupUi

    void retranslateUi(QWidget *frmPngTool)
    {
        frmPngTool->setWindowTitle(QApplication::translate("frmPngTool", "Form", nullptr));
        btnOk->setText(QApplication::translate("frmPngTool", "\346\211\247\350\241\214\350\275\254\346\215\242", nullptr));
        btnDir->setText(QApplication::translate("frmPngTool", "\351\200\211\346\213\251\347\233\256\345\275\225", nullptr));
        btnFile->setText(QApplication::translate("frmPngTool", "\351\200\211\346\213\251\346\226\207\344\273\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmPngTool: public Ui_frmPngTool {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMPNGTOOL_H
