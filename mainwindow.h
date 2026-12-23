#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class BrowsePage;
class ItemForm;
class DashboardPage;
class QCloseEvent;
class QResizeEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    // Runs whenever the window is about to close (Exit button or the X button)
    void closeEvent(QCloseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    // One function for each sidebar button (except Exit)
    void showDashboardPage();
    void showReportLostPage();
    void showReportFoundPage();
    void showBrowsePage();

private:
    void applyStyles();   // colours and fonts of the window

    Ui::MainWindow *ui;
    BrowsePage *browseWidget;   // the real Browse Items page
    DashboardPage *dashboardWidget;   // the real Dashboard page
    ItemForm *lostForm;         // the Report Lost Item page
    ItemForm *foundForm;        // the Report Found Item page
};

#endif // MAINWINDOW_H
