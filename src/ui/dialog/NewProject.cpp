#include "NewProject.h"
#include <QLineEdit>
#include <QComboBox>
#include <QFormLayout>

NewProject::NewProject(const Normspaces& normspaces, const Workspaces& workspaces) {
    setWindowTitle(tr("New Project"));

    m_nameLineEdit = new QLineEdit;
    connect(m_nameLineEdit, &QLineEdit::textChanged, this, &NewProject::setOkButtonState);

    m_normspaceComboBox = new QComboBox;

    for (const auto& normspace : normspaces) {
        m_normspaceComboBox->addItem(normspace.name, normspace.id.value());
    }

    m_workspaceComboBox = new QComboBox;

    for (const auto& workspace : workspaces) {
        m_workspaceComboBox->addItem(workspace.name, workspace.id.value());
    }

    m_targetComboBox = new QComboBox;
    m_targetComboBox->addItem(tr("Application"));
    m_targetComboBox->addItem(tr("Library"));

    auto formLayout = new QFormLayout;
    formLayout->addRow(tr("Name:"), m_nameLineEdit);
    formLayout->addRow(tr("Normspace:"), m_normspaceComboBox);
    formLayout->addRow(tr("Workspace:"), m_workspaceComboBox);
    formLayout->addRow(tr("Target:"), m_targetComboBox);

    formLayout->itemAt(formLayout->indexOf(m_normspaceComboBox))->setAlignment(Qt::AlignLeft);
    formLayout->itemAt(formLayout->indexOf(m_workspaceComboBox))->setAlignment(Qt::AlignLeft);
    formLayout->itemAt(formLayout->indexOf(m_targetComboBox))->setAlignment(Qt::AlignLeft);

    setContentLayout(formLayout);

    resizeToWidth(500);
    m_nameLineEdit->setFocus();
    setOkButtonState();
}

QString NewProject::name() const {
    return m_nameLineEdit->text();
}

Id8 NewProject::normspaceId() const {
    return Id8(m_normspaceComboBox->currentData().toInt());
}

Id8 NewProject::workspaceId() const {
    return Id8(m_workspaceComboBox->currentData().toInt());
}

Project::Target NewProject::target() const {
    return static_cast<Project::Target>(m_targetComboBox->currentIndex());
}

void NewProject::setOkButtonState() {
    setOkButtonEnabled(!m_nameLineEdit->text().isEmpty() && m_normspaceComboBox->count() > 0 && m_workspaceComboBox->count() > 0);
}
