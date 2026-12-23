#include "editdialog.h"
#include "validation.h"

#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QDateEdit>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDate>

EditDialog::EditDialog(const Item &item, QWidget *parent)
    : QDialog(parent)
    , originalItem(item)
{
    setObjectName("editDialog");
    setWindowTitle("Edit Item #" + QString::number(item.id));
    setMinimumWidth(480);

    QLabel *titleLabel = new QLabel("Edit Item #" + QString::number(item.id));
    titleLabel->setObjectName("dialogTitle");

    // ---------- Fields, filled with the current values ----------
    nameEdit = new QLineEdit(QString::fromStdString(item.name));
    nameEdit->setMaxLength(50);
    nameEdit->setMinimumHeight(42);

    categoryBox = new QComboBox;
    std::vector<std::string> categories = getCategories();
    for (size_t i = 0; i < categories.size(); i++)
        categoryBox->addItem(QString::fromStdString(categories[i]));

    // Select the current category (add it if it is not in our list)
    QString currentCategory = QString::fromStdString(item.category);
    int index = categoryBox->findText(currentCategory);
    if (index < 0)
    {
        categoryBox->addItem(currentCategory);
        index = categoryBox->count() - 1;
    }
    categoryBox->setCurrentIndex(index);
    categoryBox->setMinimumHeight(42);

    descriptionEdit = new QTextEdit;
    descriptionEdit->setPlainText(QString::fromStdString(item.description));
    descriptionEdit->setMinimumHeight(104);
    descriptionEdit->setMaximumHeight(140);

    locationEdit = new QLineEdit(QString::fromStdString(item.location));
    locationEdit->setMaxLength(60);
    locationEdit->setMinimumHeight(42);

    QDate savedDate = QDate::fromString(QString::fromStdString(item.date), "dd/MM/yyyy");
    if (!savedDate.isValid())
        savedDate = QDate::currentDate();
    dateEdit = new QDateEdit(savedDate);
    dateEdit->setCalendarPopup(true);
    dateEdit->setMaximumDate(QDate::currentDate());
    dateEdit->setDisplayFormat("dd/MM/yyyy");
    dateEdit->setMinimumHeight(42);

    contactEdit = new QLineEdit(QString::fromStdString(item.contact));
    contactEdit->setMaxLength(50);
    contactEdit->setMinimumHeight(42);

    errorLabel = new QLabel;
    errorLabel->setObjectName("errorLabel");
    errorLabel->setWordWrap(true);
    errorLabel->hide();

    saveButton = new QPushButton("Save Changes");
    saveButton->setObjectName("saveButton");
    saveButton->setDefault(true);
    saveButton->setCursor(Qt::PointingHandCursor);

    cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setCursor(Qt::PointingHandCursor);

    // ---------- Layout ----------
    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(14);
    formLayout->setHorizontalSpacing(18);
    formLayout->setRowWrapPolicy(QFormLayout::WrapLongRows);
    formLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    formLayout->addRow("Item Name *", nameEdit);
    formLayout->addRow("Category *", categoryBox);
    formLayout->addRow("Description *", descriptionEdit);
    formLayout->addRow("Location *", locationEdit);
    formLayout->addRow("Date *", dateEdit);
    formLayout->addRow("Contact *", contactEdit);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(saveButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(26, 24, 26, 24);
    mainLayout->setSpacing(17);
    mainLayout->addWidget(titleLabel);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(errorLabel);
    mainLayout->addLayout(buttonLayout);

    // ---------- Visual theme ----------
    setStyleSheet(R"(
        QDialog#editDialog {
            background-color: #F3F5F1;
            color: #203537;
        }
        QLabel {
            color: #36504D;
            font-size: 13px;
        }
        QLabel#dialogTitle {
            color: #1B3535;
            font-size: 21px;
            font-weight: 700;
        }
        QLabel#errorLabel {
            color: #98483F;
            background-color: #F9EAE6;
            border: 1px solid #F0D5CE;
            border-radius: 8px;
            padding: 10px 12px;
            font-size: 12px;
            font-weight: 500;
        }
        QLineEdit, QTextEdit, QComboBox, QDateEdit {
            background-color: #FFFFFF;
            color: #203B39;
            border: 1px solid #CAD8D1;
            border-radius: 8px;
            padding: 8px 10px;
            font-size: 13px;
            selection-background-color: #2B756C;
            selection-color: #FFFFFF;
        }
        QLineEdit:focus, QTextEdit:focus, QComboBox:focus, QDateEdit:focus {
            border: 2px solid #4B9184;
            padding: 7px 9px;
        }
        QComboBox QAbstractItemView, QCalendarWidget QAbstractItemView {
            background-color: #FFFFFF;
            color: #203B39;
            selection-background-color: #2B756C;
            selection-color: #FFFFFF;
            border: 1px solid #D6E1DB;
        }
        QPushButton#saveButton {
            background-color: #2B756C;
            color: #FFFFFF;
            border: none;
            border-radius: 8px;
            padding: 11px 21px;
            min-height: 22px;
            font-size: 13px;
            font-weight: 700;
        }
        QPushButton#saveButton:hover { background-color: #235F58; }
        QPushButton#saveButton:focus { border: 2px solid #A7D5C8; }
        QPushButton#cancelButton {
            background-color: #EAF1EC;
            color: #36534E;
            border: 1px solid #D8E4DC;
            border-radius: 8px;
            padding: 11px 21px;
            min-height: 22px;
            font-size: 13px;
            font-weight: 600;
        }
        QPushButton#cancelButton:hover {
            background-color: #DFEAE3;
            border-color: #C7D8CD;
        }
    )");

    connect(saveButton,   &QPushButton::clicked, this, &EditDialog::trySave);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void EditDialog::trySave()
{
    // Same rules as the report forms (the shared function is in validation.cpp)
    std::vector<std::string> problems = findItemProblems(
        cleanText(nameEdit->text().toStdString()),
        true,                                   // a category is always selected here
        cleanText(descriptionEdit->toPlainText().toStdString()),
        cleanText(locationEdit->text().toStdString()),
        cleanText(contactEdit->text().toStdString()));

    if (!problems.empty())
    {
        QString message = "Please fix the following:";
        for (size_t i = 0; i < problems.size(); i++)
            message += "\n- " + QString::fromStdString(problems[i]);
        errorLabel->setText(message);
        errorLabel->show();
        return;                                 // stay open
    }

    accept();                                   // closes the window with "Accepted"
}

Item EditDialog::updatedItem() const
{
    Item item;
    item.id          = originalItem.id;           // the ID never changes
    item.name        = cleanText(nameEdit->text().toStdString());
    item.category    = categoryBox->currentText().toStdString();
    item.description = cleanText(descriptionEdit->toPlainText().toStdString());
    item.location    = cleanText(locationEdit->text().toStdString());
    item.date        = dateEdit->date().toString("dd/MM/yyyy").toStdString();
    item.contact     = cleanText(contactEdit->text().toStdString());
    item.photoPath   = originalItem.photoPath;    // photo stays as it was
    return item;
}
