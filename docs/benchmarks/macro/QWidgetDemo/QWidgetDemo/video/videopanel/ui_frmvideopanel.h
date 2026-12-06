/********************************************************************************
** Form generated from reading UI file 'frmvideopanel.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMVIDEOPANEL_H
#define UI_FRMVIDEOPANEL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "videopanel.h"

QT_BEGIN_NAMESPACE

class Ui_frmVideoPanel
{
public:
    QVBoxLayout *verticalLayout;
    VideoPanel *widget;

    void setupUi(QWidget *frmVideoPanel)
    {
        if (frmVideoPanel->objectName().isEmpty())
            frmVideoPanel->setObjectName(QString::fromUtf8("frmVideoPanel"));
        frmVideoPanel->resize(800, 600);
        verticalLayout = new QVBoxLayout(frmVideoPanel);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widget = new VideoPanel(frmVideoPanel);
        widget->setObjectName(QString::fromUtf8("widget"));

        verticalLayout->addWidget(widget);


        retranslateUi(frmVideoPanel);

        QMetaObject::connectSlotsByName(frmVideoPanel);
    } // setupUi

    void retranslateUi(QWidget *frmVideoPanel)
    {
        frmVideoPanel->setWindowTitle(QApplication::translate("frmVideoPanel", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmVideoPanel: public Ui_frmVideoPanel {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMVIDEOPANEL_H
