#ifndef EDITDIALOG_H
#define EDITDIALOG_H

#include <QDialog>
#include "item.h"

class QLineEdit;
class QComboBox;
class QTextEdit;
class QDateEdit;
class QLabel;
class QPushButton;

// A pop-up window for editing one existing record.
// It does NOT save to the file itself. It only collects and checks the new values;
// the Browse page saves them (using updateItem from storage.h).
class EditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditDialog(const Item &item, QWidget *parent = nullptr);

    // The record with the new values. The ID and photo path stay the same.
    Item updatedItem() const;

private slots:
    void trySave();   // checks the fields; closes the window only if everything is valid

private:
    Item originalItem;

    QLineEdit   *nameEdit;
    QComboBox   *categoryBox;
    QTextEdit   *descriptionEdit;
    QLineEdit   *locationEdit;
    QDateEdit   *dateEdit;
    QLineEdit   *contactEdit;
    QLabel      *errorLabel;
    QPushButton *saveButton;
    QPushButton *cancelButton;
};

#endif // EDITDIALOG_H
