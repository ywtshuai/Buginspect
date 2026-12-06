/********************************************************************************
** Form generated from reading UI file 'frmsmoothcurve.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSMOOTHCURVE_H
#define UI_FRMSMOOTHCURVE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmSmoothCurve
{
public:
    QGridLayout *gridLayout;
    QSpacerItem *verticalSpacer;
    QRadioButton *rbtnPathSmooth1;
    QRadioButton *rbtnPathSmooth2;
    QCheckBox *ckShowPoint;
    QSpacerItem *horizontalSpacer;
    QRadioButton *rbtnPathNormal;

    void setupUi(QWidget *frmSmoothCurve)
    {
        if (frmSmoothCurve->objectName().isEmpty())
            frmSmoothCurve->setObjectName(QString::fromUtf8("frmSmoothCurve"));
        frmSmoothCurve->resize(800, 600);
        gridLayout = new QGridLayout(frmSmoothCurve);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalSpacer = new QSpacerItem(20, 473, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 0, 5, 1, 1);

        rbtnPathSmooth1 = new QRadioButton(frmSmoothCurve);
        rbtnPathSmooth1->setObjectName(QString::fromUtf8("rbtnPathSmooth1"));

        gridLayout->addWidget(rbtnPathSmooth1, 1, 2, 1, 1);

        rbtnPathSmooth2 = new QRadioButton(frmSmoothCurve);
        rbtnPathSmooth2->setObjectName(QString::fromUtf8("rbtnPathSmooth2"));

        gridLayout->addWidget(rbtnPathSmooth2, 1, 3, 1, 1);

        ckShowPoint = new QCheckBox(frmSmoothCurve);
        ckShowPoint->setObjectName(QString::fromUtf8("ckShowPoint"));

        gridLayout->addWidget(ckShowPoint, 1, 0, 1, 1);

        horizontalSpacer = new QSpacerItem(549, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 1, 4, 1, 1);

        rbtnPathNormal = new QRadioButton(frmSmoothCurve);
        rbtnPathNormal->setObjectName(QString::fromUtf8("rbtnPathNormal"));
        rbtnPathNormal->setChecked(true);

        gridLayout->addWidget(rbtnPathNormal, 1, 1, 1, 1);


        retranslateUi(frmSmoothCurve);

        QMetaObject::connectSlotsByName(frmSmoothCurve);
    } // setupUi

    void retranslateUi(QWidget *frmSmoothCurve)
    {
        frmSmoothCurve->setWindowTitle(QApplication::translate("frmSmoothCurve", "Widget", nullptr));
        rbtnPathSmooth1->setText(QApplication::translate("frmSmoothCurve", "\345\271\263\346\273\221\346\233\262\347\272\2771", nullptr));
        rbtnPathSmooth2->setText(QApplication::translate("frmSmoothCurve", "\345\271\263\346\273\221\346\233\262\347\272\2772", nullptr));
        ckShowPoint->setText(QApplication::translate("frmSmoothCurve", "\346\230\276\347\244\272\345\235\220\346\240\207\347\202\271", nullptr));
        rbtnPathNormal->setText(QApplication::translate("frmSmoothCurve", "\346\255\243\345\270\270\346\233\262\347\272\277", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSmoothCurve: public Ui_frmSmoothCurve {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSMOOTHCURVE_H
