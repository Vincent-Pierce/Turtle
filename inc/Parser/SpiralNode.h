#pragma once
#include "Node.h"

class SpiralNode : public Node {
    public:
        SpiralNode() : Node() {}
        SpiralNode(std::unique_ptr<ICommand> cmd, std::unique_ptr<Node> next = nullptr)
            : Node(std::move(cmd), std::move(next)) {}
};
