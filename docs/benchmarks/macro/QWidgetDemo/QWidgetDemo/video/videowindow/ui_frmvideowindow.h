/********************************************************************************
** Form generated from reading UI file 'frmvideowindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMVIDEOWINDOW_H
#define UI_FRMVIDEOWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>
#include "videowindow.h"

QT_BEGIN_NAMESPACE

class Ui_frmVideoWindow
{
public:
    QGridLayout *gridLayout;
    VideoWindow *videoWindow2;
    VideoWindow *videoWindow1;
    VideoWindow *videoWindow4;
    VideoWindow *videoWindow3;
    QLabel *label;

    void setupUi(QWidget *frmVideoWindow)
    {
        if (frmVideoWindow->objectName().isEmpty())
            frmVideoWindow->setObjectName(QString::fromUtf8("frmVideoWindow"));
        frmVideoWindow->resize(800, 600);
        gridLayout = new QGridLayout(frmVideoWindow);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        videoWindow2 = new VideoWindow(frmVideoWindow);
        videoWindow2->setObjectName(QString::fromUtf8("videoWindow2"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(videoWindow2->sizePolicy().hasHeightForWidth());
        videoWindow2->setSizePolicy(sizePolicy);

        gridLayout->addWidget(videoWindow2, 0, 1, 1, 1);

        videoWindow1 = new VideoWindow(frmVideoWindow);
        videoWindow1->setObjectName(QString::fromUtf8("videoWindow1"));
        sizePolicy.setHeightForWidth(videoWindow1->sizePolicy().hasHeightForWidth());
        videoWindow1->setSizePolicy(sizePolicy);

        gridLayout->addWidget(videoWindow1, 0, 0, 1, 1);

        videoWindow4 = new VideoWindow(frmVideoWindow);
        videoWindow4->setObjectName(QString::fromUtf8("videoWindow4"));
        sizePolicy.setHeightForWidth(videoWindow4->sizePolicy().hasHeightForWidth());
        videoWindow4->setSizePolicy(sizePolicy);

        gridLayout->addWidget(videoWindow4, 1, 1, 1, 1);

        videoWindow3 = new VideoWindow(frmVideoWindow);
        videoWindow3->setObjectName(QString::fromUtf8("videoWindow3"));
        sizePolicy.setHeightForWidth(videoWindow3->sizePolicy().hasHeightForWidth());
        videoWindow3->setSizePolicy(sizePolicy);

        gridLayout->addWidget(videoWindow3, 1, 0, 1, 1);

        label = new QLabel(frmVideoWindow);
        label->setObjectName(QString::fromUtf8("label"));
        label->setFrameShape(QFrame::Box);
        label->setFrameShadow(QFrame::Sunken);

        gridLayout->addWidget(label, 2, 0, 1, 2);


        retranslateUi(frmVideoWindow);

        QMetaObject::connectSlotsByName(frmVideoWindow);
    } // setupUi

    void retranslateUi(QWidget *frmVideoWindow)
    {
        frmVideoWindow->setWindowTitle(QApplication::translate("frmVideoWindow", "Form", nullptr));
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class frmVideoWindow: public Ui_frmVideoWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMVIDEOWINDOW_H
