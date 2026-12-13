#pragma once
#include "core/Id.h"
#include "project/Normspace.h"
#include <QObject>

namespace QtTaskTree {
    class QTaskTree;
}

class NormProcess : public QObject {
public:
    NormProcess(QObject* parent);

    void addNormspace(const QString& name, const QString& directory);
    void addWorkspace(const QString& name, Id8 normspaceId);

    Normspaces normspaces() const;

private:
    QtTaskTree::QTaskTree* m_taskTree = nullptr;
};
