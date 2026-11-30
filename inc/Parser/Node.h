#pragma once
#include <memory>
#include "ICommand.h"

class Node {
    public: 
        Node() : command(nullptr), next(nullptr) {}
        
        Node(std::unique_ptr<ICommand> cmd, std::unique_ptr<Node> nextNode = nullptr)
            : command(std::move(cmd)), next(std::move(nextNode)) {}
            
        virtual ~Node() = default;

        virtual void execute(Turtle& turtle) {
            if (command) {
                command->execute(turtle);
            }
            if (next) {
                next->execute(turtle);
            }
        }

        void setNext(std::unique_ptr<Node> nextNode) {
            next = std::move(nextNode);
        }

        Node* getNext() const {
            return next.get();
        }

    private:
        std::unique_ptr<ICommand> command;
        std::unique_ptr<Node> next;
};
