/********************************************************************************
** Form generated from reading UI file 'frmzhtopy.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMZHTOPY_H
#define UI_FRMZHTOPY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmZhToPY
{
public:
    QWidget *widget;
    QGridLayout *gridLayout;
    QPushButton *btnPY;
    QLineEdit *txtChinese;
    QLabel *labChinese;
    QLineEdit *txtResult;
    QLabel *labResult;
    QPushButton *btnJP;

    void setupUi(QWidget *frmZhToPY)
    {
        if (frmZhToPY->objectName().isEmpty())
            frmZhToPY->setObjectName(QString::fromUtf8("frmZhToPY"));
        frmZhToPY->resize(800, 600);
        widget = new QWidget(frmZhToPY);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(11, 11, 481, 63));
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        btnPY = new QPushButton(widget);
        btnPY->setObjectName(QString::fromUtf8("btnPY"));

        gridLayout->addWidget(btnPY, 0, 2, 1, 1);

        txtChinese = new QLineEdit(widget);
        txtChinese->setObjectName(QString::fromUtf8("txtChinese"));

        gridLayout->addWidget(txtChinese, 0, 1, 1, 1);

        labChinese = new QLabel(widget);
        labChinese->setObjectName(QString::fromUtf8("labChinese"));

        gridLayout->addWidget(labChinese, 0, 0, 1, 1);

        txtResult = new QLineEdit(widget);
        txtResult->setObjectName(QString::fromUtf8("txtResult"));

        gridLayout->addWidget(txtResult, 1, 1, 1, 1);

        labResult = new QLabel(widget);
        labResult->setObjectName(QString::fromUtf8("labResult"));

        gridLayout->addWidget(labResult, 1, 0, 1, 1);

        btnJP = new QPushButton(widget);
        btnJP->setObjectName(QString::fromUtf8("btnJP"));

        gridLayout->addWidget(btnJP, 1, 2, 1, 1);


        retranslateUi(frmZhToPY);

        QMetaObject::connectSlotsByName(frmZhToPY);
    } // setupUi

    void retranslateUi(QWidget *frmZhToPY)
    {
        frmZhToPY->setWindowTitle(QApplication::translate("frmZhToPY", "Form", nullptr));
        btnPY->setText(QApplication::translate("frmZhToPY", "\350\275\254\345\205\250\346\213\274", nullptr));
        txtChinese->setText(QApplication::translate("frmZhToPY", "\351\243\236\346\211\254\351\235\222\344\272\221 QQ:517216493", nullptr));
        labChinese->setText(QApplication::translate("frmZhToPY", "\346\261\211\345\255\227", nullptr));
        labResult->setText(QApplication::translate("frmZhToPY", "\347\273\223\346\236\234", nullptr));
        btnJP->setText(QApplication::translate("frmZhToPY", "\350\275\254\347\256\200\346\213\274", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmZhToPY: public Ui_frmZhToPY {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMZHTOPY_H
