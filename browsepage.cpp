#include "browsepage.h"
#include "search.h"
#include "editdialog.h"

#include <QComboBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QBoxLayout>
#include <QScrollArea>
#include <QResizeEvent>

BrowsePage::BrowsePage(QWidget *parent)
    : QWidget(parent)
{
    // ---------- Heading ----------
    QLabel *titleLabel = new QLabel("Browse Items");
    titleLabel->setObjectName("pageTitle");

    QLabel *subtitleLabel = new QLabel("Choose Lost or Found, search by name or category, and select a row to see everything about it.");
    subtitleLabel->setObjectName("pageSubtitle");
    subtitleLabel->setWordWrap(true);

    // ---------- Top row: type drop-down + search box ----------
    typeBox = new QComboBox;
    typeBox->addItem("Lost Items");     // index 0
    typeBox->addItem("Found Items");    // index 1
    typeBox->setMinimumWidth(150);
    typeBox->setMinimumHeight(42);

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search by item name or category...");
    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMinimumHeight(42);

    topRow = new QHBoxLayout;
    topRow->addWidget(typeBox);
    topRow->addWidget(searchEdit, 1);

    // ---------- Table ----------
    table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels({ "ID", "Item Name", "Category", "Location", "Date" });
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);      // user cannot type in cells
    table->setSelectionBehavior(QAbstractItemView::SelectRows);     // click selects the whole row
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(40);               // row height
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    table->setMinimumHeight(220);
    table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);

    countLabel = new QLabel;
    countLabel->setObjectName("countLabel");

    editButton = new QPushButton("Edit Selected");
    editButton->setObjectName("editButton");
    editButton->setCursor(Qt::PointingHandCursor);
    editButton->setEnabled(false);          // only usable when a row is selected
    editButton->setMinimumHeight(42);

    QHBoxLayout *bottomRow = new QHBoxLayout;
    bottomRow->addWidget(countLabel, 1);
    bottomRow->addWidget(editButton);

    // ---------- Details panel ----------
    detailsTitle = new QLabel("No record selected");
    detailsTitle->setObjectName("detailsTitle");
    detailsTitle->setTextFormat(Qt::PlainText);

    detailsBody = new QLabel("Click a row in the table to see the full details here.");
    detailsBody->setObjectName("detailsBody");
    detailsBody->setTextFormat(Qt::PlainText);   // show text exactly as typed
    detailsBody->setWordWrap(true);
    detailsBody->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    QFrame *detailsCard = new QFrame;
    detailsCard->setObjectName("detailsCard");
    detailsCard->setMinimumHeight(150);
    QVBoxLayout *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(21, 18, 21, 18);
    detailsLayout->addWidget(detailsTitle);
    detailsLayout->addWidget(detailsBody, 1);

    // ---------- Whole page (scrolls vertically on compact windows) ----------
    QWidget *content = new QWidget;
    content->setObjectName("browseContent");
    QVBoxLayout *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(28, 26, 28, 28);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(2);
    mainLayout->addLayout(topRow);
    mainLayout->addWidget(table, 1);
    mainLayout->addLayout(bottomRow);
    mainLayout->addWidget(detailsCard);

    QScrollArea *scroll = new QScrollArea;
    scroll->setObjectName("browseScroll");
    scroll->viewport()->setObjectName("browseViewport");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(content);

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scroll);

    // ---------- Visual theme ----------
    setStyleSheet(R"(
        QScrollArea#browseScroll { background-color: #F3F5F1; border: none; }
        QWidget#browseViewport, QWidget#browseContent { background-color: #F3F5F1; }

        QLabel#pageTitle {
            color: #1B3535;
            font-size: 28px;
            font-weight: 700;
        }
        QLabel#pageSubtitle {
            color: #657777;
            font-size: 14px;
        }
        QLabel#countLabel {
            color: #657777;
            font-size: 12px;
            font-weight: 600;
        }

        QLineEdit, QComboBox {
            background-color: #FFFFFF;
            color: #203B39;
            border: 1px solid #CAD8D1;
            border-radius: 8px;
            padding: 9px 11px;
            font-size: 13px;
            selection-background-color: #2B756C;
            selection-color: #FFFFFF;
        }
        QLineEdit:focus, QComboBox:focus {
            border: 2px solid #4B9184;
            padding: 8px 10px;
        }
        QLineEdit::placeholder { color: #91A19D; }
        QComboBox QAbstractItemView {
            background-color: #FFFFFF;
            color: #203B39;
            selection-background-color: #2B756C;
            selection-color: #FFFFFF;
            border: 1px solid #D6E1DB;
        }

        QTableWidget {
            background-color: #FFFFFF;
            alternate-background-color: #F5F8F5;
            color: #294342;
            border: 1px solid #DFE8E1;
            border-radius: 10px;
            font-size: 13px;
            selection-background-color: #DCEDE7;
            selection-color: #1D4E48;
        }
        QTableWidget::item { padding: 6px 7px; }
        QTableWidget::item:selected {
            background-color: #DCEDE7;
            color: #1D4E48;
        }
        QHeaderView::section {
            background-color: #EAF1EC;
            color: #526966;
            padding: 10px 9px;
            border: none;
            font-size: 12px;
            font-weight: 700;
        }

        QPushButton#editButton {
            background-color: #2B756C;
            color: #FFFFFF;
            border: none;
            border-radius: 8px;
            padding: 10px 20px;
            font-size: 13px;
            font-weight: 700;
        }
        QPushButton#editButton:hover { background-color: #235F58; }
        QPushButton#editButton:pressed { background-color: #1B514C; }
        QPushButton#editButton:disabled {
            background-color: #DCE6E0;
            color: #91A19D;
        }
        QPushButton#editButton:focus { border: 2px solid #A7D5C8; }

        QFrame#detailsCard {
            background-color: #FFFFFF;
            border: 1px solid #DFE8E1;
            border-radius: 15px;
        }
        QLabel#detailsTitle {
            color: #274342;
            font-size: 16px;
            font-weight: 700;
        }
        QLabel#detailsBody {
            color: #526966;
            font-size: 13px;
        }
    )");

    // ---------- Connections ----------
    // Switching Lost/Found reloads from the other file
    connect(typeBox, &QComboBox::currentIndexChanged, this, &BrowsePage::refresh);
    // Typing in the search box filters the table immediately
    connect(searchEdit, &QLineEdit::textChanged, this, &BrowsePage::applyFilter);
    // Selecting a row shows its details
    connect(table, &QTableWidget::itemSelectionChanged, this, &BrowsePage::showSelectedDetails);
    // Edit button, or double-clicking a row, opens the Edit window
    connect(editButton, &QPushButton::clicked, this, &BrowsePage::editSelected);
    connect(table, &QTableWidget::cellDoubleClicked, this, &BrowsePage::editSelected);

    refresh();
}

void BrowsePage::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (topRow) {
        topRow->setDirection(event->size().width() < 560
                             ? QBoxLayout::TopToBottom
                             : QBoxLayout::LeftToRight);
    }
}

ItemType BrowsePage::currentType() const
{
    if (typeBox->currentIndex() == 0)
        return LostItems;
    else
        return FoundItems;
}

void BrowsePage::refresh()
{
    allItems = loadItems(currentType());   // read the file again
    applyFilter();
}

void BrowsePage::applyFilter()
{
    std::vector<Item> matches = searchItems(allItems, searchEdit->text().toStdString());

    // Newest records first: walk through the matches from the end to the start
    shownItems.clear();
    for (int i = (int)matches.size() - 1; i >= 0; i--)
        shownItems.push_back(matches[i]);

    // Fill the table
    table->setRowCount(0);                          // remove old rows
    table->setRowCount((int)shownItems.size());
    for (int row = 0; row < (int)shownItems.size(); row++)
    {
        const Item &item = shownItems[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(item.id)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(item.name)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(item.category)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(item.location)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(item.date)));
    }

    // Message under the table
    QString kind = QString::fromStdString(getTypeName(currentType()));
    if (allItems.empty())
        countLabel->setText("No " + kind + " items have been reported yet.");
    else if (shownItems.empty())
        countLabel->setText("No records match your search.");
    else
        countLabel->setText("Showing " + QString::number(shownItems.size()) + " of "
                            + QString::number(allItems.size()) + " " + kind + " records");

    showSelectedDetails();      // clears the details panel if nothing is selected
}

void BrowsePage::showSelectedDetails()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
    {
        detailsTitle->setText("No record selected");
        detailsBody->setText("Click a row in the table to see the full details here.");
        editButton->setEnabled(false);
        return;
    }

    int row = selected.first()->row();
    if (row < 0 || row >= (int)shownItems.size())
    {
        editButton->setEnabled(false);
        return;
    }
    editButton->setEnabled(true);

    const Item &item = shownItems[row];
    detailsTitle->setText("Item #" + QString::number(item.id) + " - "
                          + QString::fromStdString(item.name));
    detailsBody->setText(
        "Category: "    + QString::fromStdString(item.category)    + "\n"
        "Description: " + QString::fromStdString(item.description) + "\n"
        "Location: "    + QString::fromStdString(item.location)    + "\n"
        "Date: "        + QString::fromStdString(item.date)        + "\n"
        "Contact: "     + QString::fromStdString(item.contact));
}

void BrowsePage::editSelected()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
        return;

    int row = selected.first()->row();
    if (row < 0 || row >= (int)shownItems.size())
        return;

    // Open the Edit window with the current values filled in
    EditDialog dialog(shownItems[row], this);
    if (dialog.exec() != QDialog::Accepted)
        return;                                 // user pressed Cancel

    Item updated = dialog.updatedItem();
    if (!updateItem(currentType(), updated))
    {
        QMessageBox::critical(this, "Could not update",
            "The record could not be updated. It may have been removed, "
            "or the file could not be written.");
        refresh();
        return;
    }

    refresh();                                  // reload the table from the file

    // Select the edited record again (if it still matches the search)
    for (int i = 0; i < (int)shownItems.size(); i++)
    {
        if (shownItems[i].id == updated.id)
        {
            table->selectRow(i);
            break;
        }
    }

    QMessageBox::information(this, "Record updated",
        "Item #" + QString::number(updated.id) + " was updated and saved.");
}
