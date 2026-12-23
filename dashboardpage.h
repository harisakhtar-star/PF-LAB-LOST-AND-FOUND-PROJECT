#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <vector>
#include "item.h"

class QFrame;
class QLabel;
class QTableWidget;
class QBoxLayout;
class QResizeEvent;

// The home page: statistics cards, quick-action buttons and the most recent records.
class DashboardPage : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardPage(QWidget *parent = nullptr);

    // Reads the files again and updates every number and table.
    // MainWindow calls this every time the Dashboard is opened.
    void refresh();

protected:
    void resizeEvent(QResizeEvent *event) override;

signals:
    // Sent when a quick-action button is clicked. MainWindow opens the right page.
    void reportLostClicked();
    void reportFoundClicked();
    void browseClicked();

private:
    QFrame *createStatCard(const QString &caption, const QString &numberStyleName, QLabel *&numberLabel);
    QFrame *createRecentCard(const QString &heading, QTableWidget *&table, QLabel *&emptyLabel);
    void fillRecentTable(QTableWidget *table, QLabel *emptyLabel, const std::vector<Item> &items);

    QLabel *lostCountLabel;
    QLabel *foundCountLabel;
    QLabel *totalCountLabel;

    QBoxLayout *statsRow = nullptr;
    QBoxLayout *quickRow = nullptr;
    QBoxLayout *recentRow = nullptr;

    QTableWidget *recentLostTable;
    QTableWidget *recentFoundTable;
    QLabel *recentLostEmpty;
    QLabel *recentFoundEmpty;
};

#endif // DASHBOARDPAGE_H
