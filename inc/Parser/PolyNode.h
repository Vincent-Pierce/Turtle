#pragma once
#include "Node.h"

class PolyNode : public Node {
    public:
        PolyNode() : Node() {}
        PolyNode(std::unique_ptr<ICommand> cmd, std::unique_ptr<Node> next = nullptr)
            : Node(std::move(cmd), std::move(next)) {}
};
