/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QGridLayout *gridLayout_3;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QWidget *widget;
    QGridLayout *gridLayout;
    QLineEdit *txtMoneyAll;
    QLabel *labYear;
    QLabel *labRate;
    QComboBox *cboxType;
    QLineEdit *txtValue;
    QLineEdit *txtMoneyCurrent;
    QPushButton *btnCalc;
    QLineEdit *txtValue1;
    QLabel *labMoneyCurrent;
    QComboBox *cboxYear;
    QLabel *labYears;
    QLabel *labType;
    QRadioButton *rbtn2;
    QLineEdit *txtValue2;
    QLineEdit *txtRate;
    QRadioButton *rbtn1;
    QLabel *labMoneyAll;
    QLabel *labValue;
    QLineEdit *txtYears;
    QSpacerItem *horizontalSpacer;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_4;
    QLabel *labRate2;
    QLabel *labMoney2;
    QPushButton *btnCalc2;
    QLineEdit *txtRate3;
    QLabel *labEnd;
    QLabel *labRate3;
    QLineEdit *txtRate4;
    QDateEdit *dateStart;
    QDateEdit *dateEnd;
    QLineEdit *txtMoney2;
    QLineEdit *txtRate2;
    QLabel *labStart;
    QLabel *labRate4;
    QLabel *labValue2;
    QLineEdit *txtResult2;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName(QString::fromUtf8("Widget"));
        Widget->resize(800, 600);
        gridLayout_3 = new QGridLayout(Widget);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        groupBox = new QGroupBox(Widget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_2 = new QGridLayout(groupBox);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        widget = new QWidget(groupBox);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setMaximumSize(QSize(600, 16777215));
        gridLayout = new QGridLayout(widget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        txtMoneyAll = new QLineEdit(widget);
        txtMoneyAll->setObjectName(QString::fromUtf8("txtMoneyAll"));

        gridLayout->addWidget(txtMoneyAll, 2, 3, 1, 1);

        labYear = new QLabel(widget);
        labYear->setObjectName(QString::fromUtf8("labYear"));

        gridLayout->addWidget(labYear, 1, 0, 1, 1);

        labRate = new QLabel(widget);
        labRate->setObjectName(QString::fromUtf8("labRate"));

        gridLayout->addWidget(labRate, 0, 2, 1, 1);

        cboxType = new QComboBox(widget);
        cboxType->addItem(QString());
        cboxType->addItem(QString());
        cboxType->setObjectName(QString::fromUtf8("cboxType"));

        gridLayout->addWidget(cboxType, 2, 1, 1, 1);

        txtValue = new QLineEdit(widget);
        txtValue->setObjectName(QString::fromUtf8("txtValue"));

        gridLayout->addWidget(txtValue, 2, 6, 1, 1);

        txtMoneyCurrent = new QLineEdit(widget);
        txtMoneyCurrent->setObjectName(QString::fromUtf8("txtMoneyCurrent"));

        gridLayout->addWidget(txtMoneyCurrent, 0, 1, 1, 1);

        btnCalc = new QPushButton(widget);
        btnCalc->setObjectName(QString::fromUtf8("btnCalc"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnCalc->sizePolicy().hasHeightForWidth());
        btnCalc->setSizePolicy(sizePolicy);

        gridLayout->addWidget(btnCalc, 0, 4, 3, 1);

        txtValue1 = new QLineEdit(widget);
        txtValue1->setObjectName(QString::fromUtf8("txtValue1"));

        gridLayout->addWidget(txtValue1, 0, 6, 1, 1);

        labMoneyCurrent = new QLabel(widget);
        labMoneyCurrent->setObjectName(QString::fromUtf8("labMoneyCurrent"));

        gridLayout->addWidget(labMoneyCurrent, 0, 0, 1, 1);

        cboxYear = new QComboBox(widget);
        cboxYear->addItem(QString());
        cboxYear->addItem(QString());
        cboxYear->addItem(QString());
        cboxYear->setObjectName(QString::fromUtf8("cboxYear"));

        gridLayout->addWidget(cboxYear, 1, 1, 1, 1);

        labYears = new QLabel(widget);
        labYears->setObjectName(QString::fromUtf8("labYears"));

        gridLayout->addWidget(labYears, 1, 2, 1, 1);

        labType = new QLabel(widget);
        labType->setObjectName(QString::fromUtf8("labType"));

        gridLayout->addWidget(labType, 2, 0, 1, 1);

        rbtn2 = new QRadioButton(widget);
        rbtn2->setObjectName(QString::fromUtf8("rbtn2"));

        gridLayout->addWidget(rbtn2, 1, 5, 1, 1);

        txtValue2 = new QLineEdit(widget);
        txtValue2->setObjectName(QString::fromUtf8("txtValue2"));

        gridLayout->addWidget(txtValue2, 1, 6, 1, 1);

        txtRate = new QLineEdit(widget);
        txtRate->setObjectName(QString::fromUtf8("txtRate"));

        gridLayout->addWidget(txtRate, 0, 3, 1, 1);

        rbtn1 = new QRadioButton(widget);
        rbtn1->setObjectName(QString::fromUtf8("rbtn1"));
        rbtn1->setChecked(true);

        gridLayout->addWidget(rbtn1, 0, 5, 1, 1);

        labMoneyAll = new QLabel(widget);
        labMoneyAll->setObjectName(QString::fromUtf8("labMoneyAll"));

        gridLayout->addWidget(labMoneyAll, 2, 2, 1, 1);

        labValue = new QLabel(widget);
        labValue->setObjectName(QString::fromUtf8("labValue"));
        labValue->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(labValue, 2, 5, 1, 1);

        txtYears = new QLineEdit(widget);
        txtYears->setObjectName(QString::fromUtf8("txtYears"));

        gridLayout->addWidget(txtYears, 1, 3, 1, 1);


        gridLayout_2->addWidget(widget, 0, 0, 1, 1);


        gridLayout_3->addWidget(groupBox, 0, 0, 1, 1);

        horizontalSpacer = new QSpacerItem(19, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_3->addItem(horizontalSpacer, 0, 1, 1, 1);

        groupBox_2 = new QGroupBox(Widget);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setMinimumSize(QSize(0, 200));
        gridLayout_4 = new QGridLayout(groupBox_2);
        gridLayout_4->setSpacing(6);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        labRate2 = new QLabel(groupBox_2);
        labRate2->setObjectName(QString::fromUtf8("labRate2"));

        gridLayout_4->addWidget(labRate2, 1, 2, 1, 1);

        labMoney2 = new QLabel(groupBox_2);
        labMoney2->setObjectName(QString::fromUtf8("labMoney2"));

        gridLayout_4->addWidget(labMoney2, 0, 2, 1, 1);

        btnCalc2 = new QPushButton(groupBox_2);
        btnCalc2->setObjectName(QString::fromUtf8("btnCalc2"));
        sizePolicy.setHeightForWidth(btnCalc2->sizePolicy().hasHeightForWidth());
        btnCalc2->setSizePolicy(sizePolicy);

        gridLayout_4->addWidget(btnCalc2, 0, 6, 2, 1);

        txtRate3 = new QLineEdit(groupBox_2);
        txtRate3->setObjectName(QString::fromUtf8("txtRate3"));

        gridLayout_4->addWidget(txtRate3, 0, 5, 1, 1);

        labEnd = new QLabel(groupBox_2);
        labEnd->setObjectName(QString::fromUtf8("labEnd"));

        gridLayout_4->addWidget(labEnd, 1, 0, 1, 1);

        labRate3 = new QLabel(groupBox_2);
        labRate3->setObjectName(QString::fromUtf8("labRate3"));

        gridLayout_4->addWidget(labRate3, 0, 4, 1, 1);

        txtRate4 = new QLineEdit(groupBox_2);
        txtRate4->setObjectName(QString::fromUtf8("txtRate4"));

        gridLayout_4->addWidget(txtRate4, 1, 5, 1, 1);

        dateStart = new QDateEdit(groupBox_2);
        dateStart->setObjectName(QString::fromUtf8("dateStart"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(dateStart->sizePolicy().hasHeightForWidth());
        dateStart->setSizePolicy(sizePolicy1);
        dateStart->setCalendarPopup(true);

        gridLayout_4->addWidget(dateStart, 0, 1, 1, 1);

        dateEnd = new QDateEdit(groupBox_2);
        dateEnd->setObjectName(QString::fromUtf8("dateEnd"));
        dateEnd->setCalendarPopup(true);

        gridLayout_4->addWidget(dateEnd, 1, 1, 1, 1);

        txtMoney2 = new QLineEdit(groupBox_2);
        txtMoney2->setObjectName(QString::fromUtf8("txtMoney2"));

        gridLayout_4->addWidget(txtMoney2, 0, 3, 1, 1);

        txtRate2 = new QLineEdit(groupBox_2);
        txtRate2->setObjectName(QString::fromUtf8("txtRate2"));

        gridLayout_4->addWidget(txtRate2, 1, 3, 1, 1);

        labStart = new QLabel(groupBox_2);
        labStart->setObjectName(QString::fromUtf8("labStart"));

        gridLayout_4->addWidget(labStart, 0, 0, 1, 1);

        labRate4 = new QLabel(groupBox_2);
        labRate4->setObjectName(QString::fromUtf8("labRate4"));

        gridLayout_4->addWidget(labRate4, 1, 4, 1, 1);

        labValue2 = new QLabel(groupBox_2);
        labValue2->setObjectName(QString::fromUtf8("labValue2"));

        gridLayout_4->addWidget(labValue2, 2, 0, 1, 1);

        txtResult2 = new QLineEdit(groupBox_2);
        txtResult2->setObjectName(QString::fromUtf8("txtResult2"));

        gridLayout_4->addWidget(txtResult2, 2, 1, 1, 1);


        gridLayout_3->addWidget(groupBox_2, 1, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 489, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout_3->addItem(verticalSpacer, 2, 0, 1, 1);

        QWidget::setTabOrder(txtMoneyCurrent, txtRate);
        QWidget::setTabOrder(txtRate, cboxYear);
        QWidget::setTabOrder(cboxYear, txtYears);
        QWidget::setTabOrder(txtYears, cboxType);
        QWidget::setTabOrder(cboxType, txtMoneyAll);
        QWidget::setTabOrder(txtMoneyAll, btnCalc);
        QWidget::setTabOrder(btnCalc, rbtn1);
        QWidget::setTabOrder(rbtn1, txtValue1);
        QWidget::setTabOrder(txtValue1, rbtn2);
        QWidget::setTabOrder(rbtn2, txtValue2);
        QWidget::setTabOrder(txtValue2, txtValue);

        retranslateUi(Widget);

        cboxType->setCurrentIndex(1);
        cboxYear->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QApplication::translate("Widget", "\345\255\230\346\254\276\350\256\241\347\256\227\345\231\250", nullptr));
        groupBox->setTitle(QApplication::translate("Widget", "\345\255\230\346\254\276\350\256\241\347\256\227", nullptr));
        labYear->setText(QApplication::translate("Widget", "\346\234\237\351\231\220", nullptr));
        labRate->setText(QApplication::translate("Widget", "\345\210\251\347\216\207", nullptr));
        cboxType->setItemText(0, QApplication::translate("Widget", "\345\215\225\345\210\251", nullptr));
        cboxType->setItemText(1, QApplication::translate("Widget", "\345\244\215\345\210\251", nullptr));

        txtMoneyCurrent->setText(QApplication::translate("Widget", "1000000", nullptr));
        btnCalc->setText(QApplication::translate("Widget", "\350\256\241\347\256\227", nullptr));
        labMoneyCurrent->setText(QApplication::translate("Widget", "\346\234\254\351\207\221", nullptr));
        cboxYear->setItemText(0, QApplication::translate("Widget", "1\345\271\264", nullptr));
        cboxYear->setItemText(1, QApplication::translate("Widget", "3\345\271\264", nullptr));
        cboxYear->setItemText(2, QApplication::translate("Widget", "5\345\271\264", nullptr));

        labYears->setText(QApplication::translate("Widget", "\345\271\264\351\231\220", nullptr));
        labType->setText(QApplication::translate("Widget", "\346\226\271\345\274\217", nullptr));
        rbtn2->setText(QApplication::translate("Widget", "\346\200\273\350\256\2412", nullptr));
        txtRate->setText(QApplication::translate("Widget", "0.04125", nullptr));
        rbtn1->setText(QApplication::translate("Widget", "\346\200\273\350\256\2411", nullptr));
        labMoneyAll->setText(QApplication::translate("Widget", "\346\200\273\350\256\241", nullptr));
        labValue->setText(QApplication::translate("Widget", "\346\200\273\350\256\241\345\267\256\351\242\235", nullptr));
        txtYears->setText(QApplication::translate("Widget", "30", nullptr));
        groupBox_2->setTitle(QApplication::translate("Widget", "\350\264\267\346\254\276\350\256\241\347\256\227", nullptr));
        labRate2->setText(QApplication::translate("Widget", "\350\264\267\346\254\276\345\210\251\347\216\207", nullptr));
        labMoney2->setText(QApplication::translate("Widget", "\350\264\267\346\254\276\351\207\221\351\242\235", nullptr));
        btnCalc2->setText(QApplication::translate("Widget", "\350\256\241\347\256\227", nullptr));
        txtRate3->setText(QApplication::translate("Widget", "0.0003", nullptr));
        labEnd->setText(QApplication::translate("Widget", "\345\210\260\346\234\237\346\227\245\346\234\237", nullptr));
        labRate3->setText(QApplication::translate("Widget", "\351\200\276\346\234\237\345\210\251\347\216\207", nullptr));
        txtRate4->setText(QApplication::translate("Widget", "0.0003", nullptr));
        dateStart->setDisplayFormat(QApplication::translate("Widget", "yyyy-MM-dd", nullptr));
        dateEnd->setDisplayFormat(QApplication::translate("Widget", "yyyy-MM-dd", nullptr));
        txtMoney2->setText(QApplication::translate("Widget", "100000", nullptr));
        txtRate2->setText(QApplication::translate("Widget", "0.0003", nullptr));
        labStart->setText(QApplication::translate("Widget", "\350\264\267\346\254\276\346\227\245\346\234\237", nullptr));
        labRate4->setText(QApplication::translate("Widget", "\345\244\215\345\210\251\345\210\251\347\216\207", nullptr));
        labValue2->setText(QApplication::translate("Widget", "\350\264\267\346\254\276\345\210\251\346\201\257", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
