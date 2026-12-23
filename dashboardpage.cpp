#include "dashboardpage.h"
#include "storage.h"

#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QBoxLayout>
#include <QResizeEvent>
#include <QSizePolicy>

// How many recent records are shown in each small table
static const int RECENT_COUNT = 5;

DashboardPage::DashboardPage(QWidget *parent)
    : QWidget(parent)
{
    // ---------- Heading ----------
    QLabel *titleLabel = new QLabel("Dashboard");
    titleLabel->setObjectName("pageTitle");

    QLabel *subtitleLabel = new QLabel("Welcome to the IST Lost and Found Management System. "
                                       "Here is a summary of the items reported so far.");
    subtitleLabel->setObjectName("pageSubtitle");
    subtitleLabel->setWordWrap(true);

    // ---------- Statistics cards ----------
    statsRow = new QHBoxLayout;
    statsRow->setSpacing(16);
    statsRow->addWidget(createStatCard("Lost items reported",  "statLost",  lostCountLabel));
    statsRow->addWidget(createStatCard("Found items reported", "statFound", foundCountLabel));
    statsRow->addWidget(createStatCard("Total records",        "statTotal", totalCountLabel));

    // ---------- Quick actions ----------
    QLabel *quickTitle = new QLabel("Quick Actions");
    quickTitle->setObjectName("sectionTitle");

    QPushButton *lostButton  = new QPushButton("Report Lost Item");
    QPushButton *foundButton = new QPushButton("Report Found Item");
    QPushButton *browseButton = new QPushButton("Browse Items");
    QPushButton *buttons[3] = { lostButton, foundButton, browseButton };
    for (int i = 0; i < 3; i++)
    {
        buttons[i]->setCursor(Qt::PointingHandCursor);
        buttons[i]->setMinimumHeight(44);
        buttons[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    lostButton->setObjectName("quickLostButton");
    foundButton->setObjectName("quickFoundButton");
    browseButton->setObjectName("quickBrowseButton");

    quickRow = new QHBoxLayout;
    quickRow->setSpacing(12);
    quickRow->addWidget(lostButton);
    quickRow->addWidget(foundButton);
    quickRow->addWidget(browseButton);
    quickRow->addStretch();

    // ---------- Recent records ----------
    QLabel *recentTitle = new QLabel("Recent Items");
    recentTitle->setObjectName("sectionTitle");

    recentRow = new QHBoxLayout;
    recentRow->setSpacing(16);
    recentRow->addWidget(createRecentCard("Recent Lost Items",  recentLostTable,  recentLostEmpty));
    recentRow->addWidget(createRecentCard("Recent Found Items", recentFoundTable, recentFoundEmpty));

    // ---------- Whole page (inside a scroll area, for small screens) ----------
    QWidget *content = new QWidget;
    content->setObjectName("dashContent");
    QVBoxLayout *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(28, 26, 28, 28);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(8);
    mainLayout->addLayout(statsRow);
    mainLayout->addSpacing(12);
    mainLayout->addWidget(quickTitle);
    mainLayout->addLayout(quickRow);
    mainLayout->addSpacing(12);
    mainLayout->addWidget(recentTitle);
    mainLayout->addLayout(recentRow);
    mainLayout->addStretch();

    QScrollArea *scroll = new QScrollArea;
    scroll->setObjectName("dashScroll");
    scroll->viewport()->setObjectName("dashViewport");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(content);

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scroll);

    // ---------- Visual theme ----------
    setStyleSheet(R"(
        QScrollArea#dashScroll { background-color: #F3F5F1; border: none; }
        QWidget#dashViewport, QWidget#dashContent { background-color: #F3F5F1; }

        QLabel#pageTitle {
            color: #1B3535;
            font-size: 28px;
            font-weight: 700;
        }
        QLabel#pageSubtitle {
            color: #657777;
            font-size: 14px;
        }
        QLabel#sectionTitle {
            color: #274342;
            font-size: 17px;
            font-weight: 700;
        }

        QFrame#statCard, QFrame#recentCard {
            background-color: #FFFFFF;
            border: 1px solid #DFE8E1;
            border-radius: 15px;
        }
        QLabel#statCaption {
            color: #657777;
            font-size: 13px;
            font-weight: 600;
        }
        QLabel#statLost {
            color: #B86649;
            font-size: 36px;
            font-weight: 700;
        }
        QLabel#statFound {
            color: #3D8068;
            font-size: 36px;
            font-weight: 700;
        }
        QLabel#statTotal {
            color: #2B756C;
            font-size: 36px;
            font-weight: 700;
        }

        QLabel#recentHeading {
            color: #274342;
            font-size: 15px;
            font-weight: 700;
        }
        QLabel#emptyLabel {
            color: #7A8B89;
            font-size: 13px;
        }

        QPushButton#quickLostButton, QPushButton#quickFoundButton,
        QPushButton#quickBrowseButton {
            color: #FFFFFF;
            border: none;
            border-radius: 8px;
            padding: 10px 18px;
            font-size: 13px;
            font-weight: 600;
        }
        QPushButton#quickLostButton { background-color: #A95F47; }
        QPushButton#quickLostButton:hover { background-color: #914D39; }
        QPushButton#quickFoundButton { background-color: #397B63; }
        QPushButton#quickFoundButton:hover { background-color: #2F6954; }
        QPushButton#quickBrowseButton { background-color: #2B756C; }
        QPushButton#quickBrowseButton:hover { background-color: #235F58; }
        QPushButton#quickLostButton:focus, QPushButton#quickFoundButton:focus,
        QPushButton#quickBrowseButton:focus { border: 2px solid #9CCBC0; }

        QTableWidget {
            background-color: #FFFFFF;
            alternate-background-color: #F5F8F5;
            color: #294342;
            border: none;
            gridline-color: transparent;
            font-size: 12px;
            selection-background-color: #DCEDE7;
            selection-color: #1D4E48;
        }
        QTableWidget::item { padding: 5px 4px; }
        QHeaderView::section {
            background-color: #EEF3EF;
            color: #526966;
            padding: 8px 7px;
            border: none;
            font-size: 11px;
            font-weight: 700;
        }
    )");

    // ---------- Quick-action buttons send our own signals ----------
    connect(lostButton,   &QPushButton::clicked, this, &DashboardPage::reportLostClicked);
    connect(foundButton,  &QPushButton::clicked, this, &DashboardPage::reportFoundClicked);
    connect(browseButton, &QPushButton::clicked, this, &DashboardPage::browseClicked);

    refresh();
}

// Builds one white card with a big number and a caption under it
QFrame *DashboardPage::createStatCard(const QString &caption, const QString &numberStyleName, QLabel *&numberLabel)
{
    QFrame *card = new QFrame;
    card->setObjectName("statCard");

    numberLabel = new QLabel("0");
    numberLabel->setObjectName(numberStyleName);

    QLabel *captionLabel = new QLabel(caption);
    captionLabel->setObjectName("statCaption");

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(4);
    layout->addWidget(numberLabel);
    layout->addWidget(captionLabel);
    return card;
}

// Builds one white card holding a heading and a small table of recent records
QFrame *DashboardPage::createRecentCard(const QString &heading, QTableWidget *&table, QLabel *&emptyLabel)
{
    QFrame *card = new QFrame;
    card->setObjectName("recentCard");

    QLabel *headingLabel = new QLabel(heading);
    headingLabel->setObjectName("recentHeading");

    table = new QTableWidget(0, 3);
    table->setHorizontalHeaderLabels({ "Item", "Category", "Date" });
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(36);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->setWordWrap(false);                         // long names are cut with "..." instead of wrapping
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);            // Item: takes the free space
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);   // Category
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);   // Date
    table->setMinimumHeight(5 * 36 + 36);              // room for 5 rows and the header

    emptyLabel = new QLabel("No records yet.");
    emptyLabel->setObjectName("emptyLabel");

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 17, 18, 17);
    layout->setSpacing(10);
    layout->addWidget(headingLabel);
    layout->addWidget(emptyLabel);
    layout->addWidget(table);
    return card;
}

// Shows the newest records (highest IDs are at the end of the list)
void DashboardPage::fillRecentTable(QTableWidget *table, QLabel *emptyLabel, const std::vector<Item> &items)
{
    int total = (int)items.size();
    int count = (total < RECENT_COUNT) ? total : RECENT_COUNT;

    table->setRowCount(0);
    table->setRowCount(count);
    for (int row = 0; row < count; row++)
    {
        const Item &item = items[total - 1 - row];       // newest first
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(item.name)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(item.category)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(item.date)));
    }

    emptyLabel->setVisible(count == 0);
}

void DashboardPage::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // Stack dense sections on narrower windows instead of squeezing their contents.
    const bool compact = event->size().width() < 760;
    const QBoxLayout::Direction direction = compact
        ? QBoxLayout::TopToBottom
        : QBoxLayout::LeftToRight;

    statsRow->setDirection(direction);
    quickRow->setDirection(direction);
    recentRow->setDirection(direction);
}

void DashboardPage::refresh()
{
    std::vector<Item> lost  = loadItems(LostItems);
    std::vector<Item> found = loadItems(FoundItems);

    lostCountLabel->setText(QString::number(lost.size()));
    foundCountLabel->setText(QString::number(found.size()));
    totalCountLabel->setText(QString::number(lost.size() + found.size()));

    fillRecentTable(recentLostTable,  recentLostEmpty,  lost);
    fillRecentTable(recentFoundTable, recentFoundEmpty, found);
}
