#include "../../html_parser.hpp"
#include <sstream>

namespace htmlparser {

void Node::appendChild(std::unique_ptr<Node> child) {
    child->parent_ = this;
    children_.push_back(std::move(child));
}

std::string Node::textContentImpl() const {
    std::ostringstream oss;
    for (const auto& child : children_) {
        if (child) {
            oss << child->textContent();
        }
    }
    return oss.str();
}

std::string Node::htmlContentImpl() const {
    std::ostringstream oss;
    for (const auto& child : children_) {
        if (child) {
            oss << child->htmlContent();
        }
    }
    return oss.str();
}

}
