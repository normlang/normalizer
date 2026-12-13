#pragma once
#include "StandardDialog.h"
#include "project/Project.h"
#include "project/Normspace.h"
#include "project/Workspace.h"
#include <QComboBox>

class QLineEdit;

class NewProject : public StandardDialog {
    Q_OBJECT
public:
    NewProject(const Normspaces& normspaces, const Workspaces& workspaces);

    QString name() const;
    Id8 normspaceId() const;
    Id8 workspaceId() const;
    Project::Target target() const;

private slots:
    void setOkButtonState();

private:
    QLineEdit* m_nameLineEdit = nullptr;
    QComboBox* m_normspaceComboBox = nullptr;
    QComboBox* m_workspaceComboBox = nullptr;
    QComboBox* m_targetComboBox = nullptr;
};
