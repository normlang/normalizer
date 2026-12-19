#include "NewWorkspace.h"
#include <QLineEdit>
#include <QComboBox>
#include <QFormLayout>

NewWorkspace::NewWorkspace(const Normspaces& normspaces) {
    setWindowTitle(tr("New Normspace"));

    m_nameLineEdit = new QLineEdit;
    connect(m_nameLineEdit, &QLineEdit::textChanged, this, &NewWorkspace::setOkButtonState);

    m_normspaceComboBox = new QComboBox;

    for (const auto& normspace : normspaces) {
        m_normspaceComboBox->addItem(normspace.name, normspace.id.value());
    }

    auto formLayout = new QFormLayout;
    formLayout->addRow(tr("Name:"), m_nameLineEdit);
    formLayout->addRow(tr("Normspace:"), m_normspaceComboBox);
    formLayout->itemAt(formLayout->indexOf(m_normspaceComboBox))->setAlignment(Qt::AlignLeft);

    setContentLayout(formLayout);

    resizeToWidth(500);
    m_nameLineEdit->setFocus();
    setOkButtonState();
}

QString NewWorkspace::name() const {
    return m_nameLineEdit->text();
}

Id8 NewWorkspace::normspaceId() const {
    return Id8(m_normspaceComboBox->currentData().toInt());
}

void NewWorkspace::setOkButtonState() {
    setOkButtonEnabled(!m_nameLineEdit->text().isEmpty() && m_normspaceComboBox->count() > 0);
}
