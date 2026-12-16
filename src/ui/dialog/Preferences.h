#pragma once
#include "StandardDialog.h"

class Preferences : public StandardDialog {
    Q_OBJECT
public:
    Preferences(QWidget* parent = nullptr);
};
