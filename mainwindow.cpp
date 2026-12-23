#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "itemform.h"
#include "browsepage.h"
#include "dashboardpage.h"

#include <QCloseEvent>
#include <QMessageBox>
#include <QApplication>
#include <QFont>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Use a clean, readable system sans-serif font with sensible fallbacks.
    QFont interfaceFont("Segoe UI", 10);
    interfaceFont.setStyleHint(QFont::SansSerif);
    QApplication::setFont(interfaceFont);

    applyStyles();

    // Replace the two placeholder pages with the real forms.
    // After this, the page numbers are still: 0 Dashboard, 1 Lost, 2 Found, 3 Browse
    ui->stackedWidget->removeWidget(ui->reportLostPage);
    ui->stackedWidget->removeWidget(ui->reportFoundPage);
    delete ui->reportLostPage;
    delete ui->reportFoundPage;
    lostForm  = new ItemForm(ItemForm::LostForm);
    foundForm = new ItemForm(ItemForm::FoundForm);
    ui->stackedWidget->insertWidget(1, lostForm);
    ui->stackedWidget->insertWidget(2, foundForm);

    // Replace the Browse placeholder with the real Browse page (page number 3)
    ui->stackedWidget->removeWidget(ui->browsePage);
    delete ui->browsePage;
    browseWidget = new BrowsePage;
    ui->stackedWidget->insertWidget(3, browseWidget);

    // Replace the Dashboard placeholder with the real Dashboard page (page number 0)
    ui->stackedWidget->removeWidget(ui->dashboardPage);
    delete ui->dashboardPage;
    dashboardWidget = new DashboardPage;
    ui->stackedWidget->insertWidget(0, dashboardWidget);

    // The quick-action buttons on the Dashboard open the matching pages
    connect(dashboardWidget, &DashboardPage::reportLostClicked,  this, &MainWindow::showReportLostPage);
    connect(dashboardWidget, &DashboardPage::reportFoundClicked, this, &MainWindow::showReportFoundPage);
    connect(dashboardWidget, &DashboardPage::browseClicked,      this, &MainWindow::showBrowsePage);

    // Connect each sidebar button to the page it should open
    connect(ui->dashboardButton,   &QPushButton::clicked, this, &MainWindow::showDashboardPage);
    connect(ui->reportLostButton,  &QPushButton::clicked, this, &MainWindow::showReportLostPage);
    connect(ui->reportFoundButton, &QPushButton::clicked, this, &MainWindow::showReportFoundPage);
    connect(ui->browseButton,      &QPushButton::clicked, this, &MainWindow::showBrowsePage);

    // Exit button closes the window, which ends the program
    connect(ui->exitButton, &QPushButton::clicked, this, &QWidget::close);

    // Start on the Dashboard page
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Page numbers inside the stacked widget:
// 0 = Dashboard, 1 = Report Lost, 2 = Report Found, 3 = Browse
// Each function also highlights the matching sidebar button, so the highlight
// is correct even when the page was opened from a Dashboard button.
void MainWindow::showDashboardPage()
{
    dashboardWidget->refresh();              // update the numbers and recent items
    ui->dashboardButton->setChecked(true);
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::showReportLostPage()
{
    ui->reportLostButton->setChecked(true);
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::showReportFoundPage()
{
    ui->reportFoundButton->setChecked(true);
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::showBrowsePage()
{
    browseWidget->refresh();                 // load the newest records from the files
    ui->browseButton->setChecked(true);
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::applyStyles()
{
    // A restrained campus palette: forest teal, warm off-white, and soft sage.
    setStyleSheet(R"(
        QMainWindow, QWidget#centralwidget, QStackedWidget,
        QStackedWidget > QWidget {
            background-color: #F3F5F1;
            color: #203537;
            font-family: "Segoe UI", "Inter", sans-serif;
        }

        QFrame#sidebarFrame {
            background-color: #193B3A;
            border-right: 1px solid #294C49;
        }
        QLabel#brandLabel {
            color: #FFFFFF;
            font-size: 32px;
            font-weight: 700;
            letter-spacing: 2px;
        }
        QLabel#brandSubLabel {
            color: #B9D0C8;
            font-size: 12px;
            font-weight: 500;
        }

        QFrame#sidebarFrame QPushButton {
            color: #DCE8E2;
            background-color: transparent;
            border: none;
            border-left: 3px solid transparent;
            border-radius: 8px;
            text-align: left;
            padding: 0 13px;
            font-size: 13px;
            font-weight: 600;
        }
        QFrame#sidebarFrame QPushButton:hover {
            color: #FFFFFF;
            background-color: #244B48;
        }
        QFrame#sidebarFrame QPushButton:checked {
            color: #FFFFFF;
            background-color: #2B6D65;
            border-left: 3px solid #A9D7C7;
            font-weight: 700;
        }
        QFrame#sidebarFrame QPushButton:focus {
            border: 1px solid #A9D7C7;
        }
        QFrame#sidebarFrame QPushButton#exitButton {
            color: #FBECE8;
            background-color: #804B43;
            border: 1px solid #996057;
            border-radius: 8px;
            text-align: center;
            padding: 0 12px;
        }
        QFrame#sidebarFrame QPushButton#exitButton:hover {
            background-color: #99594F;
        }

        QLabel#dashboardTitle, QLabel#reportLostTitle,
        QLabel#reportFoundTitle, QLabel#browseTitle {
            color: #1B3535;
            font-size: 28px;
            font-weight: 700;
        }
        QLabel#dashboardInfo, QLabel#reportLostInfo,
        QLabel#reportFoundInfo, QLabel#browseInfo {
            color: #657777;
            font-size: 14px;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 10px;
            margin: 2px;
        }
        QScrollBar::handle:vertical {
            background: #C7D8CE;
            min-height: 28px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover { background: #AFC6B9; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }

        QToolTip {
            color: #F9FBF8;
            background-color: #193B3A;
            border: 1px solid #42635C;
            padding: 6px 8px;
        }
    )");
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    // Give the content area more room on compact desktop windows.
    const int sidebarWidth = (event->size().width() < 900) ? 184 : 210;
    if (ui && ui->sidebarFrame) {
        ui->sidebarFrame->setMinimumWidth(sidebarWidth);
        ui->sidebarFrame->setMaximumWidth(sidebarWidth);
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // If a report form has text that was never submitted, ask before closing
    if (lostForm->hasUnsavedData() || foundForm->hasUnsavedData())
    {
        QMessageBox::StandardButton answer = QMessageBox::question(this, "Exit",
            "A report form contains information that has not been submitted.\n\n"
            "Exit anyway and lose it?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

        if (answer != QMessageBox::Yes)
        {
            event->ignore();            // cancel the closing
            return;
        }
    }
    event->accept();                    // close the window
}
