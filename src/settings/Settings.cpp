#include "Settings.h"

namespace MainWindow {
    constexpr auto Geometry = "MainWindow/geometry";
}

namespace Environment {
    constexpr auto NormHome = "Environment/normHome";
}

void Settings::setMainWindowGeometry(const QByteArray& geometry) {
    setValue(MainWindow::Geometry, geometry);
}

QByteArray Settings::mainWindowGeometry() const {
    return value(MainWindow::Geometry).toByteArray();
}

void Settings::setEnvironmentNormHome(const QString& normHome) {
    setValue(Environment::NormHome, normHome);
}

QString Settings::environmentNormHome() const {
    return value(Environment::NormHome, defaultEnvironmentNormHome()).toString();
}

QString Settings::defaultEnvironmentNormHome() const {
    return qEnvironmentVariable("NORM_HOME");
}

bool Settings::containsEnvironmentNormHome() const {
    return contains(Environment::NormHome);
}

void Settings::removeEnvironmentNormHome() {
    remove(Environment::NormHome);
}
