#ifndef BROWSEPAGE_H
#define BROWSEPAGE_H

#include <QWidget>
#include <vector>
#include "item.h"
#include "storage.h"

class QComboBox;
class QLineEdit;
class QTableWidget;
class QLabel;
class QPushButton;
class QBoxLayout;
class QResizeEvent;

// The "Browse Items" page: a table of saved records, a search box,
// and a details panel for the selected record.
class BrowsePage : public QWidget
{
    Q_OBJECT

public:
    explicit BrowsePage(QWidget *parent = nullptr);

    // Reads the file again and refreshes the table.
    // MainWindow calls this every time the page is opened.
    void refresh();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void applyFilter();          // rebuilds the table using the search text
    void showSelectedDetails();  // fills the details panel for the selected row
    void editSelected();         // opens the Edit window for the selected row

private:
    ItemType currentType() const;   // Lost or Found, depending on the drop-down

    QComboBox    *typeBox;
    QLineEdit    *searchEdit;
    QTableWidget *table;
    QLabel       *countLabel;
    QPushButton  *editButton;
    QBoxLayout   *topRow = nullptr;
    QLabel       *detailsTitle;
    QLabel       *detailsBody;

    std::vector<Item> allItems;     // everything loaded from the current file
    std::vector<Item> shownItems;   // what the table shows (row number = position here)
};

#endif // BROWSEPAGE_H
