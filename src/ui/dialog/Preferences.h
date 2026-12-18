#pragma once
#include "StandardDialog.h"

class Settings;

class QGroupBox;
class QLineEdit;
class QPushButton;

class Preferences : public StandardDialog {
    Q_OBJECT
public:
    Preferences(Settings* settings, QWidget* parent = nullptr);

public slots:
    void accept() override;

private slots:
    void resetNormHome();

private:
    QGroupBox* createEnvironmentGroupBox();

    Settings* m_settings = nullptr;
    QLineEdit* m_normHomeLineEdit = nullptr;
    QPushButton* m_normHomeResetButton = nullptr;
};
