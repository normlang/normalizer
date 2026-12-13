#pragma once
#include "core/Id.h"

struct Workspace {
    Id8 id;
    Id8 normspaceId;
    QString name;
};

using Workspaces = QList<Workspace>;
