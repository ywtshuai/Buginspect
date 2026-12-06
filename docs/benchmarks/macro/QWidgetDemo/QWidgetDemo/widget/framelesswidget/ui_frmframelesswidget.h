/********************************************************************************
** Form generated from reading UI file 'frmframelesswidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMFRAMELESSWIDGET_H
#define UI_FRMFRAMELESSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmFramelessWidget
{
public:
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *btnDialog;
    QPushButton *btnWidget;
    QPushButton *btnMainWindow;

    void setupUi(QWidget *frmFramelessWidget)
    {
        if (frmFramelessWidget->objectName().isEmpty())
            frmFramelessWidget->setObjectName(QString::fromUtf8("frmFramelessWidget"));
        frmFramelessWidget->resize(800, 600);
        widget = new QWidget(frmFramelessWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(10, 10, 491, 30));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pushButton = new QPushButton(widget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout->addWidget(pushButton);

        btnDialog = new QPushButton(widget);
        btnDialog->setObjectName(QString::fromUtf8("btnDialog"));

        horizontalLayout->addWidget(btnDialog);

        btnWidget = new QPushButton(widget);
        btnWidget->setObjectName(QString::fromUtf8("btnWidget"));

        horizontalLayout->addWidget(btnWidget);

        btnMainWindow = new QPushButton(widget);
        btnMainWindow->setObjectName(QString::fromUtf8("btnMainWindow"));

        horizontalLayout->addWidget(btnMainWindow);


        retranslateUi(frmFramelessWidget);

        QMetaObject::connectSlotsByName(frmFramelessWidget);
    } // setupUi

    void retranslateUi(QWidget *frmFramelessWidget)
    {
        frmFramelessWidget->setWindowTitle(QApplication::translate("frmFramelessWidget", "Form", nullptr));
        pushButton->setText(QApplication::translate("frmFramelessWidget", "\345\274\271\345\207\272", nullptr));
        btnDialog->setText(QApplication::translate("frmFramelessWidget", "Dialog", nullptr));
        btnWidget->setText(QApplication::translate("frmFramelessWidget", "Widget", nullptr));
        btnMainWindow->setText(QApplication::translate("frmFramelessWidget", "MainWindow", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmFramelessWidget: public Ui_frmFramelessWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMFRAMELESSWIDGET_H
