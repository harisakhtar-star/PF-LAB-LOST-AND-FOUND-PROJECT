#ifndef ITEMFORM_H
#define ITEMFORM_H

#include <QWidget>
#include <QStringList>
#include "item.h"

class QLineEdit;
class QComboBox;
class QTextEdit;
class QDateEdit;
class QLabel;
class QPushButton;

// One form class used for BOTH pages:
//   ItemForm(ItemForm::LostForm)  -> "Report Lost Item"
//   ItemForm(ItemForm::FoundForm) -> "Report Found Item"
class ItemForm : public QWidget
{
    Q_OBJECT

public:
    enum FormType { LostForm, FoundForm };

    explicit ItemForm(FormType type, QWidget *parent = nullptr);

    // True if the user has typed or chosen something that was not submitted yet
    bool hasUnsavedData() const;

private slots:
    void submitForm();   // runs when "Submit" is clicked
    void clearForm();    // runs when "Clear" is clicked

private:
    QStringList findProblems() const;   // checks every field, returns a list of mistakes
    Item buildItem() const;             // copies the form values into an Item

    FormType formType;

    QLineEdit   *nameEdit;
    QComboBox   *categoryBox;
    QTextEdit   *descriptionEdit;
    QLineEdit   *locationEdit;
    QDateEdit   *dateEdit;
    QLineEdit   *contactEdit;
    QLabel      *errorLabel;
    QPushButton *submitButton;
    QPushButton *clearButton;
};

#endif // ITEMFORM_H
