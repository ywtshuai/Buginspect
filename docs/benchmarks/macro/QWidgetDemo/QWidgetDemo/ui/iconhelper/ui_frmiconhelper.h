/********************************************************************************
** Form generated from reading UI file 'frmiconhelper.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMICONHELPER_H
#define UI_FRMICONHELPER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <panelwidget.h>

QT_BEGIN_NAMESPACE

class Ui_frmIconHelper
{
public:
    QVBoxLayout *verticalLayout_6;
    QTabWidget *tabWidget;
    QWidget *tabNav;
    QVBoxLayout *verticalLayout_5;
    QWidget *widget;
    QGridLayout *gridLayout;
    QWidget *widget1;
    QVBoxLayout *verticalLayout;
    QToolButton *btn11;
    QToolButton *btn12;
    QToolButton *btn13;
    QToolButton *btn14;
    QSpacerItem *verticalSpacer1;
    QWidget *widget2;
    QVBoxLayout *verticalLayout_2;
    QToolButton *btn21;
    QToolButton *btn22;
    QToolButton *btn23;
    QToolButton *btn24;
    QSpacerItem *verticalSpacer2;
    QWidget *widget3;
    QVBoxLayout *verticalLayout_3;
    QToolButton *btn31;
    QToolButton *btn32;
    QToolButton *btn33;
    QToolButton *btn34;
    QSpacerItem *verticalSpacer3;
    QWidget *widget4;
    QVBoxLayout *verticalLayout_4;
    QToolButton *btn41;
    QToolButton *btn42;
    QToolButton *btn43;
    QToolButton *btn44;
    QSpacerItem *verticalSpacer4;
    QSpacerItem *horizontalSpacer;
    QLabel *labInfo1;
    QLabel *labInfo2;
    QLabel *labInfo3;
    QLabel *labInfo4;
    QWidget *widget5;
    QHBoxLayout *horizontalLayout;
    QToolButton *btn51;
    QToolButton *btn52;
    QToolButton *btn53;
    QToolButton *btn54;
    QSpacerItem *horizontalSpacer1;
    QWidget *widget6;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer2;
    QToolButton *btn61;
    QToolButton *btn62;
    QToolButton *btn63;
    QToolButton *btn64;
    QWidget *tabFont;
    QHBoxLayout *horizontalLayout_3;
    PanelWidget *widgetFontPanel;
    QWidget *widgetRight;
    QVBoxLayout *verticalLayout_7;
    QRadioButton *rbtnFontAwesome;
    QRadioButton *rbtnFontAwesome6;
    QRadioButton *rbtnFontAliBaBa;
    QRadioButton *rbtnFontWeather;
    QLabel *labCount;
    QLabel *labValue;
    QLabel *labIcon;
    QLabel *labImage;
    QPushButton *btnIcon;
    QToolButton *btnImage;
    QPushButton *btnTest1;
    QPushButton *btnTest2;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *frmIconHelper)
    {
        if (frmIconHelper->objectName().isEmpty())
            frmIconHelper->setObjectName(QString::fromUtf8("frmIconHelper"));
        frmIconHelper->resize(800, 600);
        verticalLayout_6 = new QVBoxLayout(frmIconHelper);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(0, 0, 0, 0);
        tabWidget = new QTabWidget(frmIconHelper);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabNav = new QWidget();
        tabNav->setObjectName(QString::fromUtf8("tabNav"));
        verticalLayout_5 = new QVBoxLayout(tabNav);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        widget = new QWidget(tabNav);
        widget->setObjectName(QString::fromUtf8("widget"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widget1 = new QWidget(widget);
        widget1->setObjectName(QString::fromUtf8("widget1"));
        widget1->setMinimumSize(QSize(120, 0));
        widget1->setMaximumSize(QSize(120, 16777215));
        verticalLayout = new QVBoxLayout(widget1);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        btn11 = new QToolButton(widget1);
        btn11->setObjectName(QString::fromUtf8("btn11"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(btn11->sizePolicy().hasHeightForWidth());
        btn11->setSizePolicy(sizePolicy1);

        verticalLayout->addWidget(btn11);

        btn12 = new QToolButton(widget1);
        btn12->setObjectName(QString::fromUtf8("btn12"));
        sizePolicy1.setHeightForWidth(btn12->sizePolicy().hasHeightForWidth());
        btn12->setSizePolicy(sizePolicy1);

        verticalLayout->addWidget(btn12);

        btn13 = new QToolButton(widget1);
        btn13->setObjectName(QString::fromUtf8("btn13"));
        sizePolicy1.setHeightForWidth(btn13->sizePolicy().hasHeightForWidth());
        btn13->setSizePolicy(sizePolicy1);

        verticalLayout->addWidget(btn13);

        btn14 = new QToolButton(widget1);
        btn14->setObjectName(QString::fromUtf8("btn14"));
        sizePolicy1.setHeightForWidth(btn14->sizePolicy().hasHeightForWidth());
        btn14->setSizePolicy(sizePolicy1);

        verticalLayout->addWidget(btn14);

        verticalSpacer1 = new QSpacerItem(20, 366, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer1);


        gridLayout->addWidget(widget1, 0, 0, 1, 1);

        widget2 = new QWidget(widget);
        widget2->setObjectName(QString::fromUtf8("widget2"));
        widget2->setMinimumSize(QSize(120, 0));
        widget2->setMaximumSize(QSize(120, 16777215));
        verticalLayout_2 = new QVBoxLayout(widget2);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        btn21 = new QToolButton(widget2);
        btn21->setObjectName(QString::fromUtf8("btn21"));
        sizePolicy1.setHeightForWidth(btn21->sizePolicy().hasHeightForWidth());
        btn21->setSizePolicy(sizePolicy1);

        verticalLayout_2->addWidget(btn21);

        btn22 = new QToolButton(widget2);
        btn22->setObjectName(QString::fromUtf8("btn22"));
        sizePolicy1.setHeightForWidth(btn22->sizePolicy().hasHeightForWidth());
        btn22->setSizePolicy(sizePolicy1);

        verticalLayout_2->addWidget(btn22);

        btn23 = new QToolButton(widget2);
        btn23->setObjectName(QString::fromUtf8("btn23"));
        sizePolicy1.setHeightForWidth(btn23->sizePolicy().hasHeightForWidth());
        btn23->setSizePolicy(sizePolicy1);

        verticalLayout_2->addWidget(btn23);

        btn24 = new QToolButton(widget2);
        btn24->setObjectName(QString::fromUtf8("btn24"));
        sizePolicy1.setHeightForWidth(btn24->sizePolicy().hasHeightForWidth());
        btn24->setSizePolicy(sizePolicy1);

        verticalLayout_2->addWidget(btn24);

        verticalSpacer2 = new QSpacerItem(20, 366, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer2);


        gridLayout->addWidget(widget2, 0, 1, 1, 1);

        widget3 = new QWidget(widget);
        widget3->setObjectName(QString::fromUtf8("widget3"));
        widget3->setMinimumSize(QSize(120, 0));
        widget3->setMaximumSize(QSize(120, 16777215));
        verticalLayout_3 = new QVBoxLayout(widget3);
        verticalLayout_3->setSpacing(0);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        btn31 = new QToolButton(widget3);
        btn31->setObjectName(QString::fromUtf8("btn31"));
        sizePolicy1.setHeightForWidth(btn31->sizePolicy().hasHeightForWidth());
        btn31->setSizePolicy(sizePolicy1);

        verticalLayout_3->addWidget(btn31);

        btn32 = new QToolButton(widget3);
        btn32->setObjectName(QString::fromUtf8("btn32"));
        sizePolicy1.setHeightForWidth(btn32->sizePolicy().hasHeightForWidth());
        btn32->setSizePolicy(sizePolicy1);

        verticalLayout_3->addWidget(btn32);

        btn33 = new QToolButton(widget3);
        btn33->setObjectName(QString::fromUtf8("btn33"));
        sizePolicy1.setHeightForWidth(btn33->sizePolicy().hasHeightForWidth());
        btn33->setSizePolicy(sizePolicy1);

        verticalLayout_3->addWidget(btn33);

        btn34 = new QToolButton(widget3);
        btn34->setObjectName(QString::fromUtf8("btn34"));
        sizePolicy1.setHeightForWidth(btn34->sizePolicy().hasHeightForWidth());
        btn34->setSizePolicy(sizePolicy1);

        verticalLayout_3->addWidget(btn34);

        verticalSpacer3 = new QSpacerItem(20, 366, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer3);


        gridLayout->addWidget(widget3, 0, 2, 1, 1);

        widget4 = new QWidget(widget);
        widget4->setObjectName(QString::fromUtf8("widget4"));
        widget4->setMinimumSize(QSize(120, 0));
        widget4->setMaximumSize(QSize(120, 16777215));
        verticalLayout_4 = new QVBoxLayout(widget4);
        verticalLayout_4->setSpacing(0);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        btn41 = new QToolButton(widget4);
        btn41->setObjectName(QString::fromUtf8("btn41"));
        sizePolicy1.setHeightForWidth(btn41->sizePolicy().hasHeightForWidth());
        btn41->setSizePolicy(sizePolicy1);

        verticalLayout_4->addWidget(btn41);

        btn42 = new QToolButton(widget4);
        btn42->setObjectName(QString::fromUtf8("btn42"));
        sizePolicy1.setHeightForWidth(btn42->sizePolicy().hasHeightForWidth());
        btn42->setSizePolicy(sizePolicy1);

        verticalLayout_4->addWidget(btn42);

        btn43 = new QToolButton(widget4);
        btn43->setObjectName(QString::fromUtf8("btn43"));
        sizePolicy1.setHeightForWidth(btn43->sizePolicy().hasHeightForWidth());
        btn43->setSizePolicy(sizePolicy1);

        verticalLayout_4->addWidget(btn43);

        btn44 = new QToolButton(widget4);
        btn44->setObjectName(QString::fromUtf8("btn44"));
        sizePolicy1.setHeightForWidth(btn44->sizePolicy().hasHeightForWidth());
        btn44->setSizePolicy(sizePolicy1);

        verticalLayout_4->addWidget(btn44);

        verticalSpacer4 = new QSpacerItem(20, 366, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer4);


        gridLayout->addWidget(widget4, 0, 3, 1, 1);

        horizontalSpacer = new QSpacerItem(261, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 4, 1, 1);

        labInfo1 = new QLabel(widget);
        labInfo1->setObjectName(QString::fromUtf8("labInfo1"));
        labInfo1->setFrameShape(QFrame::Box);
        labInfo1->setFrameShadow(QFrame::Sunken);
        labInfo1->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(labInfo1, 1, 0, 1, 1);

        labInfo2 = new QLabel(widget);
        labInfo2->setObjectName(QString::fromUtf8("labInfo2"));
        labInfo2->setFrameShape(QFrame::Box);
        labInfo2->setFrameShadow(QFrame::Sunken);
        labInfo2->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(labInfo2, 1, 1, 1, 1);

        labInfo3 = new QLabel(widget);
        labInfo3->setObjectName(QString::fromUtf8("labInfo3"));
        labInfo3->setFrameShape(QFrame::Box);
        labInfo3->setFrameShadow(QFrame::Sunken);
        labInfo3->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(labInfo3, 1, 2, 1, 1);

        labInfo4 = new QLabel(widget);
        labInfo4->setObjectName(QString::fromUtf8("labInfo4"));
        labInfo4->setFrameShape(QFrame::Box);
        labInfo4->setFrameShadow(QFrame::Sunken);
        labInfo4->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(labInfo4, 1, 3, 1, 1);


        verticalLayout_5->addWidget(widget);

        widget5 = new QWidget(tabNav);
        widget5->setObjectName(QString::fromUtf8("widget5"));
        widget5->setMinimumSize(QSize(0, 75));
        widget5->setMaximumSize(QSize(16777215, 75));
        horizontalLayout = new QHBoxLayout(widget5);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        btn51 = new QToolButton(widget5);
        btn51->setObjectName(QString::fromUtf8("btn51"));
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(btn51->sizePolicy().hasHeightForWidth());
        btn51->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btn51);

        btn52 = new QToolButton(widget5);
        btn52->setObjectName(QString::fromUtf8("btn52"));
        sizePolicy2.setHeightForWidth(btn52->sizePolicy().hasHeightForWidth());
        btn52->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btn52);

        btn53 = new QToolButton(widget5);
        btn53->setObjectName(QString::fromUtf8("btn53"));
        sizePolicy2.setHeightForWidth(btn53->sizePolicy().hasHeightForWidth());
        btn53->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btn53);

        btn54 = new QToolButton(widget5);
        btn54->setObjectName(QString::fromUtf8("btn54"));
        sizePolicy2.setHeightForWidth(btn54->sizePolicy().hasHeightForWidth());
        btn54->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btn54);

        horizontalSpacer1 = new QSpacerItem(413, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer1);


        verticalLayout_5->addWidget(widget5);

        widget6 = new QWidget(tabNav);
        widget6->setObjectName(QString::fromUtf8("widget6"));
        widget6->setMinimumSize(QSize(0, 75));
        widget6->setMaximumSize(QSize(16777215, 75));
        horizontalLayout_2 = new QHBoxLayout(widget6);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer2 = new QSpacerItem(413, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer2);

        btn61 = new QToolButton(widget6);
        btn61->setObjectName(QString::fromUtf8("btn61"));
        sizePolicy2.setHeightForWidth(btn61->sizePolicy().hasHeightForWidth());
        btn61->setSizePolicy(sizePolicy2);

        horizontalLayout_2->addWidget(btn61);

        btn62 = new QToolButton(widget6);
        btn62->setObjectName(QString::fromUtf8("btn62"));
        sizePolicy2.setHeightForWidth(btn62->sizePolicy().hasHeightForWidth());
        btn62->setSizePolicy(sizePolicy2);

        horizontalLayout_2->addWidget(btn62);

        btn63 = new QToolButton(widget6);
        btn63->setObjectName(QString::fromUtf8("btn63"));
        sizePolicy2.setHeightForWidth(btn63->sizePolicy().hasHeightForWidth());
        btn63->setSizePolicy(sizePolicy2);

        horizontalLayout_2->addWidget(btn63);

        btn64 = new QToolButton(widget6);
        btn64->setObjectName(QString::fromUtf8("btn64"));
        sizePolicy2.setHeightForWidth(btn64->sizePolicy().hasHeightForWidth());
        btn64->setSizePolicy(sizePolicy2);

        horizontalLayout_2->addWidget(btn64);


        verticalLayout_5->addWidget(widget6);

        tabWidget->addTab(tabNav, QString());
        tabFont = new QWidget();
        tabFont->setObjectName(QString::fromUtf8("tabFont"));
        horizontalLayout_3 = new QHBoxLayout(tabFont);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        widgetFontPanel = new PanelWidget(tabFont);
        widgetFontPanel->setObjectName(QString::fromUtf8("widgetFontPanel"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(widgetFontPanel->sizePolicy().hasHeightForWidth());
        widgetFontPanel->setSizePolicy(sizePolicy3);

        horizontalLayout_3->addWidget(widgetFontPanel);

        widgetRight = new QWidget(tabFont);
        widgetRight->setObjectName(QString::fromUtf8("widgetRight"));
        widgetRight->setMinimumSize(QSize(130, 0));
        verticalLayout_7 = new QVBoxLayout(widgetRight);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        verticalLayout_7->setContentsMargins(0, 0, 0, 0);
        rbtnFontAwesome = new QRadioButton(widgetRight);
        rbtnFontAwesome->setObjectName(QString::fromUtf8("rbtnFontAwesome"));
        rbtnFontAwesome->setChecked(true);

        verticalLayout_7->addWidget(rbtnFontAwesome);

        rbtnFontAwesome6 = new QRadioButton(widgetRight);
        rbtnFontAwesome6->setObjectName(QString::fromUtf8("rbtnFontAwesome6"));

        verticalLayout_7->addWidget(rbtnFontAwesome6);

        rbtnFontAliBaBa = new QRadioButton(widgetRight);
        rbtnFontAliBaBa->setObjectName(QString::fromUtf8("rbtnFontAliBaBa"));

        verticalLayout_7->addWidget(rbtnFontAliBaBa);

        rbtnFontWeather = new QRadioButton(widgetRight);
        rbtnFontWeather->setObjectName(QString::fromUtf8("rbtnFontWeather"));

        verticalLayout_7->addWidget(rbtnFontWeather);

        labCount = new QLabel(widgetRight);
        labCount->setObjectName(QString::fromUtf8("labCount"));
        labCount->setMinimumSize(QSize(0, 35));
        labCount->setFrameShape(QFrame::Box);
        labCount->setFrameShadow(QFrame::Sunken);
        labCount->setAlignment(Qt::AlignCenter);

        verticalLayout_7->addWidget(labCount);

        labValue = new QLabel(widgetRight);
        labValue->setObjectName(QString::fromUtf8("labValue"));
        labValue->setMinimumSize(QSize(0, 35));
        labValue->setFrameShape(QFrame::Box);
        labValue->setFrameShadow(QFrame::Sunken);
        labValue->setAlignment(Qt::AlignCenter);

        verticalLayout_7->addWidget(labValue);

        labIcon = new QLabel(widgetRight);
        labIcon->setObjectName(QString::fromUtf8("labIcon"));
        labIcon->setMinimumSize(QSize(0, 70));
        labIcon->setFrameShape(QFrame::Box);
        labIcon->setFrameShadow(QFrame::Sunken);
        labIcon->setAlignment(Qt::AlignCenter);

        verticalLayout_7->addWidget(labIcon);

        labImage = new QLabel(widgetRight);
        labImage->setObjectName(QString::fromUtf8("labImage"));
        labImage->setMinimumSize(QSize(0, 70));
        labImage->setFrameShape(QFrame::Box);
        labImage->setFrameShadow(QFrame::Sunken);
        labImage->setAlignment(Qt::AlignCenter);

        verticalLayout_7->addWidget(labImage);

        btnIcon = new QPushButton(widgetRight);
        btnIcon->setObjectName(QString::fromUtf8("btnIcon"));
        btnIcon->setMinimumSize(QSize(0, 70));

        verticalLayout_7->addWidget(btnIcon);

        btnImage = new QToolButton(widgetRight);
        btnImage->setObjectName(QString::fromUtf8("btnImage"));
        QSizePolicy sizePolicy4(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(btnImage->sizePolicy().hasHeightForWidth());
        btnImage->setSizePolicy(sizePolicy4);
        btnImage->setMinimumSize(QSize(0, 70));

        verticalLayout_7->addWidget(btnImage);

        btnTest1 = new QPushButton(widgetRight);
        btnTest1->setObjectName(QString::fromUtf8("btnTest1"));

        verticalLayout_7->addWidget(btnTest1);

        btnTest2 = new QPushButton(widgetRight);
        btnTest2->setObjectName(QString::fromUtf8("btnTest2"));

        verticalLayout_7->addWidget(btnTest2);

        verticalSpacer = new QSpacerItem(20, 105, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_7->addItem(verticalSpacer);


        horizontalLayout_3->addWidget(widgetRight);

        tabWidget->addTab(tabFont, QString());

        verticalLayout_6->addWidget(tabWidget);


        retranslateUi(frmIconHelper);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(frmIconHelper);
    } // setupUi

    void retranslateUi(QWidget *frmIconHelper)
    {
        frmIconHelper->setWindowTitle(QApplication::translate("frmIconHelper", "Dialog", nullptr));
        btn11->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn12->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn13->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn14->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        btn21->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn22->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn23->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn24->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        btn31->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn32->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn33->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn34->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        btn41->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn42->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn43->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn44->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        labInfo1->setText(QString());
        labInfo2->setText(QString());
        labInfo3->setText(QString());
        labInfo4->setText(QString());
        btn51->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn52->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn53->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn54->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        btn61->setText(QApplication::translate("frmIconHelper", "\350\256\277\345\256\242\347\231\273\350\256\260", nullptr));
        btn62->setText(QApplication::translate("frmIconHelper", "\350\256\260\345\275\225\346\237\245\350\257\242", nullptr));
        btn63->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        btn64->setText(QApplication::translate("frmIconHelper", "\347\263\273\347\273\237\351\207\215\345\220\257", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabNav), QApplication::translate("frmIconHelper", "\344\275\277\347\224\250\347\244\272\344\276\213", nullptr));
        rbtnFontAwesome->setText(QApplication::translate("frmIconHelper", "FontAwesome", nullptr));
        rbtnFontAwesome6->setText(QApplication::translate("frmIconHelper", "FontAwesome6", nullptr));
        rbtnFontAliBaBa->setText(QApplication::translate("frmIconHelper", "FontAliBaBa", nullptr));
        rbtnFontWeather->setText(QApplication::translate("frmIconHelper", "FontWeather", nullptr));
        labCount->setText(QString());
        labValue->setText(QString());
        labIcon->setText(QApplication::translate("frmIconHelper", "\346\240\207\347\255\276\346\226\207\345\255\227", nullptr));
        labImage->setText(QApplication::translate("frmIconHelper", "\346\240\207\347\255\276\345\233\276\347\211\207", nullptr));
        btnIcon->setText(QApplication::translate("frmIconHelper", "\346\214\211\351\222\256\346\226\207\345\255\227", nullptr));
        btnImage->setText(QApplication::translate("frmIconHelper", "\346\214\211\351\222\256\345\233\276\346\240\207", nullptr));
        btnTest1->setText(QApplication::translate("frmIconHelper", "\346\265\213\350\257\225\345\233\276\346\240\207", nullptr));
        btnTest2->setText(QApplication::translate("frmIconHelper", "\346\265\213\350\257\225\345\233\276\346\240\207", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabFont), QApplication::translate("frmIconHelper", "\345\233\276\345\275\242\345\255\227\344\275\223", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmIconHelper: public Ui_frmIconHelper {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMICONHELPER_H
