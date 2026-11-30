#pragma once
#include "Node.h"

class StarNode : public Node {
    public:
        StarNode() : Node() {}
        StarNode(std::unique_ptr<ICommand> cmd, std::unique_ptr<Node> next = nullptr)
            : Node(std::move(cmd), std::move(next)) {}
};
