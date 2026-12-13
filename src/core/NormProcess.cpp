#include "NormProcess.h"
#include <QtTaskTree/QtTaskTree>
#include <QDebug>

constexpr auto Norm = "norm";

using namespace QtTaskTree;

NormProcess::NormProcess(QObject* parent) : QObject(parent) {
    m_taskTree = new QTaskTree(this);
}

void NormProcess::addNormspace(const QString& name, const QString& directory) {
    const auto onSetup = [&] (QProcess& process) {
        process.setProgram(Norm);
        process.setWorkingDirectory(directory);
        process.setArguments({ "normspace", "add", name });
    };

    const Group recipe {
        QProcessTask(onSetup)
    };

    m_taskTree->setRecipe(recipe);
    m_taskTree->start();
}

void NormProcess::addWorkspace(const QString& name, Id8 normspaceId) {

}

void NormProcess::addProject(const QString& name, Id8 normspaceId, Id8 workspaceId) {

}

Normspaces NormProcess::normspaces() const {
    Normspaces result;
    return result;
}

Workspaces NormProcess::workspaces() const {
    Workspaces result;
    return result;
}
