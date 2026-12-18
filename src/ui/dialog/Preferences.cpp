#include "Preferences.h"
#include "ui/widget/BrowseLayout.h"
#include "settings/Settings.h"
#include <QGroupBox>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>

Preferences::Preferences(Settings* settings, QWidget* parent) : StandardDialog(parent), m_settings(settings) {
    setWindowTitle(tr("Preferences"));

    auto layout = new QVBoxLayout;
    layout->addWidget(createEnvironmentGroupBox());
    layout->addStretch(1);

    setContentLayout(layout);
    resizeToWidth(800);
}

void Preferences::accept() {
    if (m_normHomeResetButton->isEnabled()) {
        m_settings->setEnvironmentNormHome(m_normHomeLineEdit->text());
    } else {
        m_settings->removeEnvironmentNormHome();
    }

    StandardDialog::accept();
}

void Preferences::resetNormHome() {
    m_normHomeLineEdit->setText(m_settings->defaultEnvironmentNormHome());
    m_normHomeResetButton->setEnabled(false);
}

QGroupBox* Preferences::createEnvironmentGroupBox() {
    auto browseLayout = new BrowseLayout;
    m_normHomeLineEdit = browseLayout->lineEdit();
    m_normHomeLineEdit->setText(m_settings->environmentNormHome());

    m_normHomeResetButton = new QPushButton(tr("Reset"));
    m_normHomeResetButton->setEnabled(m_settings->containsEnvironmentNormHome());
    connect(m_normHomeResetButton, &QPushButton::clicked, this, &Preferences::resetNormHome);
    connect(m_normHomeLineEdit, &QLineEdit::textChanged, this, [this] {
        m_normHomeResetButton->setEnabled(true);
    });

    auto normHomeLayout = new QHBoxLayout;
    normHomeLayout->addLayout(browseLayout);
    normHomeLayout->addWidget(m_normHomeResetButton);

    auto formLayout = new QFormLayout;
    formLayout->addRow("NORM_HOME:", normHomeLayout);

    auto groupBox = new QGroupBox(tr("Environment"));
    groupBox->setLayout(formLayout);

    return groupBox;
}
