#include "Preferences.h"
#include <QVBoxLayout>

Preferences::Preferences(QWidget* parent) : StandardDialog(parent) {
    setWindowTitle(tr("Preferences"));

    auto layout = new QVBoxLayout;
    layout->addStretch(1);

    setContentLayout(layout);
    resizeToWidth(600);
}
