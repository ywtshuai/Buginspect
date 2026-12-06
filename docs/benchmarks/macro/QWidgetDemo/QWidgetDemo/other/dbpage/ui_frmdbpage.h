/********************************************************************************
** Form generated from reading UI file 'frmdbpage.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMDBPAGE_H
#define UI_FRMDBPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmDbPage
{
public:
    QHBoxLayout *horizontalLayout;
    QSplitter *splitter;
    QTableView *tableMain;
    QFrame *frameBottom;
    QVBoxLayout *verticalLayout;
    QPushButton *btnSelect;
    QPushButton *btnPreVious;
    QPushButton *btnNext;
    QPushButton *btnFirst;
    QPushButton *btnLast;
    QLabel *labPageTotal;
    QLabel *labRecordsTotal;
    QLabel *labPageCurrent;
    QLabel *labRecordsPerpage;
    QLabel *labSelectTime;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *frmDbPage)
    {
        if (frmDbPage->objectName().isEmpty())
            frmDbPage->setObjectName(QString::fromUtf8("frmDbPage"));
        frmDbPage->resize(800, 600);
        horizontalLayout = new QHBoxLayout(frmDbPage);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(6, 6, 6, 6);
        splitter = new QSplitter(frmDbPage);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Vertical);
        splitter->setOpaqueResize(false);
        tableMain = new QTableView(splitter);
        tableMain->setObjectName(QString::fromUtf8("tableMain"));
        tableMain->setStyleSheet(QString::fromUtf8(""));
        splitter->addWidget(tableMain);

        horizontalLayout->addWidget(splitter);

        frameBottom = new QFrame(frmDbPage);
        frameBottom->setObjectName(QString::fromUtf8("frameBottom"));
        frameBottom->setMinimumSize(QSize(190, 0));
        frameBottom->setMaximumSize(QSize(190, 16777215));
        frameBottom->setFrameShape(QFrame::Box);
        frameBottom->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frameBottom);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(6, 6, 6, 6);
        btnSelect = new QPushButton(frameBottom);
        btnSelect->setObjectName(QString::fromUtf8("btnSelect"));
        btnSelect->setMinimumSize(QSize(80, 0));

        verticalLayout->addWidget(btnSelect);

        btnPreVious = new QPushButton(frameBottom);
        btnPreVious->setObjectName(QString::fromUtf8("btnPreVious"));
        btnPreVious->setMinimumSize(QSize(50, 0));
        btnPreVious->setIconSize(QSize(18, 18));

        verticalLayout->addWidget(btnPreVious);

        btnNext = new QPushButton(frameBottom);
        btnNext->setObjectName(QString::fromUtf8("btnNext"));
        btnNext->setMinimumSize(QSize(50, 0));
        btnNext->setIconSize(QSize(18, 18));

        verticalLayout->addWidget(btnNext);

        btnFirst = new QPushButton(frameBottom);
        btnFirst->setObjectName(QString::fromUtf8("btnFirst"));
        btnFirst->setMinimumSize(QSize(50, 0));
        btnFirst->setIconSize(QSize(18, 18));

        verticalLayout->addWidget(btnFirst);

        btnLast = new QPushButton(frameBottom);
        btnLast->setObjectName(QString::fromUtf8("btnLast"));
        btnLast->setMinimumSize(QSize(50, 0));
        btnLast->setIconSize(QSize(18, 18));

        verticalLayout->addWidget(btnLast);

        labPageTotal = new QLabel(frameBottom);
        labPageTotal->setObjectName(QString::fromUtf8("labPageTotal"));
        labPageTotal->setMinimumSize(QSize(0, 25));
        labPageTotal->setFrameShape(QFrame::Box);
        labPageTotal->setFrameShadow(QFrame::Sunken);
        labPageTotal->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labPageTotal);

        labRecordsTotal = new QLabel(frameBottom);
        labRecordsTotal->setObjectName(QString::fromUtf8("labRecordsTotal"));
        labRecordsTotal->setMinimumSize(QSize(0, 25));
        labRecordsTotal->setFrameShape(QFrame::Box);
        labRecordsTotal->setFrameShadow(QFrame::Sunken);
        labRecordsTotal->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labRecordsTotal);

        labPageCurrent = new QLabel(frameBottom);
        labPageCurrent->setObjectName(QString::fromUtf8("labPageCurrent"));
        labPageCurrent->setMinimumSize(QSize(0, 25));
        labPageCurrent->setFrameShape(QFrame::Box);
        labPageCurrent->setFrameShadow(QFrame::Sunken);
        labPageCurrent->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labPageCurrent);

        labRecordsPerpage = new QLabel(frameBottom);
        labRecordsPerpage->setObjectName(QString::fromUtf8("labRecordsPerpage"));
        labRecordsPerpage->setMinimumSize(QSize(0, 25));
        labRecordsPerpage->setFrameShape(QFrame::Box);
        labRecordsPerpage->setFrameShadow(QFrame::Sunken);
        labRecordsPerpage->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labRecordsPerpage);

        labSelectTime = new QLabel(frameBottom);
        labSelectTime->setObjectName(QString::fromUtf8("labSelectTime"));
        labSelectTime->setMinimumSize(QSize(0, 25));
        labSelectTime->setFrameShape(QFrame::Box);
        labSelectTime->setFrameShadow(QFrame::Sunken);
        labSelectTime->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labSelectTime);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(frameBottom);


        retranslateUi(frmDbPage);

        QMetaObject::connectSlotsByName(frmDbPage);
    } // setupUi

    void retranslateUi(QWidget *frmDbPage)
    {
        frmDbPage->setWindowTitle(QApplication::translate("frmDbPage", "Form", nullptr));
        btnSelect->setText(QApplication::translate("frmDbPage", "\346\237\245\350\257\242", nullptr));
        btnPreVious->setText(QApplication::translate("frmDbPage", "\344\270\212\344\270\200\351\241\265", nullptr));
        btnNext->setText(QApplication::translate("frmDbPage", "\344\270\213\344\270\200\351\241\265", nullptr));
        btnFirst->setText(QApplication::translate("frmDbPage", "\347\254\254\344\270\200\351\241\265", nullptr));
        btnLast->setText(QApplication::translate("frmDbPage", "\346\234\253\344\270\200\351\241\265", nullptr));
        labPageTotal->setText(QString());
        labRecordsTotal->setText(QString());
        labPageCurrent->setText(QString());
        labRecordsPerpage->setText(QString());
        labSelectTime->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class frmDbPage: public Ui_frmDbPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMDBPAGE_H
