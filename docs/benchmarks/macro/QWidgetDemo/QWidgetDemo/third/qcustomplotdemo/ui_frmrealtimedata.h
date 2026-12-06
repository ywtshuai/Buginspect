/********************************************************************************
** Form generated from reading UI file 'frmrealtimedata.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMREALTIMEDATA_H
#define UI_FRMREALTIMEDATA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_frmRealtimeData
{
public:
    QVBoxLayout *verticalLayout;
    QCustomPlot *customPlot;
    QLabel *label;

    void setupUi(QWidget *frmRealtimeData)
    {
        if (frmRealtimeData->objectName().isEmpty())
            frmRealtimeData->setObjectName(QString::fromUtf8("frmRealtimeData"));
        frmRealtimeData->resize(400, 300);
        verticalLayout = new QVBoxLayout(frmRealtimeData);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        customPlot = new QCustomPlot(frmRealtimeData);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));

        verticalLayout->addWidget(customPlot);

        label = new QLabel(frmRealtimeData);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setFrameShape(QFrame::Box);
        label->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(label);


        retranslateUi(frmRealtimeData);

        QMetaObject::connectSlotsByName(frmRealtimeData);
    } // setupUi

    void retranslateUi(QWidget *frmRealtimeData)
    {
        frmRealtimeData->setWindowTitle(QApplication::translate("frmRealtimeData", "Form", nullptr));
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class frmRealtimeData: public Ui_frmRealtimeData {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMREALTIMEDATA_H
