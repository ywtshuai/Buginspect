/********************************************************************************
** Form generated from reading UI file 'frmvideobox.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMVIDEOBOX_H
#define UI_FRMVIDEOBOX_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmVideoBox
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QLabel *label;

    void setupUi(QWidget *frmVideoBox)
    {
        if (frmVideoBox->objectName().isEmpty())
            frmVideoBox->setObjectName(QString::fromUtf8("frmVideoBox"));
        frmVideoBox->resize(800, 600);
        verticalLayout = new QVBoxLayout(frmVideoBox);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));

        verticalLayout->addLayout(gridLayout);

        label = new QLabel(frmVideoBox);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setFrameShape(QFrame::Box);
        label->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(label);


        retranslateUi(frmVideoBox);

        QMetaObject::connectSlotsByName(frmVideoBox);
    } // setupUi

    void retranslateUi(QWidget *frmVideoBox)
    {
        frmVideoBox->setWindowTitle(QApplication::translate("frmVideoBox", "Form", nullptr));
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class frmVideoBox: public Ui_frmVideoBox {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMVIDEOBOX_H
