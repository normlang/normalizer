#pragma once
#include "StandardDialog.h"
#include "project/Normspace.h"

class QLineEdit;
class QComboBox;

class NewWorkspace : public StandardDialog {
    Q_OBJECT
public:
    NewWorkspace(const Normspaces& normspaces);

    QString name() const;
    Id8 normspaceId() const;

private slots:
    void setOkButtonState();

private:
    QLineEdit* m_nameLineEdit = nullptr;
    QComboBox* m_normspaceComboBox = nullptr;
};
