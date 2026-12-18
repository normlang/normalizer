#include "MainWindow.h"
#include "core/Application.h"
#include "core/NormProcess.h"
#include "ui/dialog/NewNormspace.h"
#include "ui/dialog/NewWorkspace.h"
#include "ui/dialog/NewProject.h"
#include "ui/dialog/Preferences.h"
#include "settings/FileSettings.h"
#include <QMenuBar>
#include <QMessageBox>
#include <QStandardPaths>
#include <QCloseEvent>

MainWindow::MainWindow() {
    setWindowTitle(Application::Name);

    m_fileSettings = new FileSettings(this);
    m_normProcess = new NormProcess(this);

    createActions();
    readSettings();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    writeSettings();
    event->accept();
}

void MainWindow::openNewNormspace() {
    QString workDir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    NewNormspace newNormspace(workDir);
    if (newNormspace.exec() != QDialog::Accepted) return;

    m_normProcess->addNormspace(newNormspace.name(), newNormspace.directory());
}

void MainWindow::openNewWorkspace() {
    NewWorkspace newWorkspace(m_normProcess->normspaces());
    if (newWorkspace.exec() != QDialog::Accepted) return;

    m_normProcess->addWorkspace(newWorkspace.name(), newWorkspace.normspaceId());
}

void MainWindow::openNewProject() {
    NewProject newProject(m_normProcess->normspaces(), m_normProcess->workspaces());
    if (newProject.exec() != QDialog::Accepted) return;

    m_normProcess->addProject(newProject.name(), newProject.normspaceId(), newProject.workspaceId());
}

void MainWindow::openPreferences() {
    Preferences preferences(m_fileSettings, this);
    preferences.exec();
}

void MainWindow::openAbout() {
    QMessageBox::about(this, tr("About %1").arg(Application::Name),
tr(R"(<h3>%1 %2</h3>
IDE for Norm programming language<br><br>
Based on Qt %3<br>
Build on %4 %5<br><br>
<a href=%6>%6</a><br><br>
Copyright © %7, Vladimir Zarypov)")
        .arg(Application::Name, Application::Version, QT_VERSION_STR,
        Application::BuildDate, Application::BuildTime, Application::Url, Application::Years));
}

void MainWindow::readSettings() {
    if (!restoreGeometry(m_fileSettings->mainWindowGeometry())) {
        resize(screen()->size() * 0.75);
        move(screen()->availableGeometry().center() - rect().center());
    }
}

void MainWindow::writeSettings() {
    m_fileSettings->setMainWindowGeometry(saveGeometry());
}

void MainWindow::createActions() {
    auto fileMenu = menuBar()->addMenu(tr("File"));

    auto newMenu = fileMenu->addMenu(tr("New"));
    newMenu->addAction(tr("Normspace..."), this, &MainWindow::openNewNormspace);
    newMenu->addAction(tr("Workspace..."), this, &MainWindow::openNewWorkspace);
    newMenu->addAction(tr("Project..."), this, &MainWindow::openNewProject);

    fileMenu->addSeparator();
    fileMenu->addAction(tr("Exit"), Qt::CTRL | Qt::Key_Q, this, &QMainWindow::close);

    auto editMenu = menuBar()->addMenu(tr("Edit"));
    editMenu->addAction(tr("Preferences..."), this, &MainWindow::openPreferences);

    auto helpMenu = menuBar()->addMenu(tr("Help"));
    helpMenu->addAction(tr("About %1...").arg(Application::Name), this, &MainWindow::openAbout);
}
