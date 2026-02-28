#include "../../html_parser.hpp"

namespace htmlparser {

Element::Element(std::string_view tagName) : tagName_(tagName) {
    while (!tagName_.empty() && tagName_[0] == '\0') {
        tagName_ = tagName_.substr(1);
    }
}

bool Element::hasAttribute(std::string_view name) const {
    return attributes_.find(std::string(name)) != attributes_.end();
}

std::optional<std::string> Element::getAttribute(std::string_view name) const {
    auto it = attributes_.find(std::string(name));
    if (it != attributes_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<std::string> Element::attributeNames() const {
    std::vector<std::string> names;
    names.reserve(attributes_.size());
    for (const auto& attr : attributes_) {
        names.push_back(attr.first);
    }
    return names;
}

std::string Element::id() const {
    auto it = attributes_.find("id");
    if (it != attributes_.end()) {
        return it->second;
    }
    return "";
}

std::string Element::className() const {
    auto it = attributes_.find("class");
    if (it != attributes_.end()) {
        return it->second;
    }
    return "";
}

void Element::setAttribute(std::string_view name, std::string_view value) {
    attributes_[std::string(name)] = std::string(value);
}

std::string Element::textContentImpl() const {
    std::string result;
    for (const auto& child : children_) {
        if (child) {
            result += child->textContent();
        }
    }
    return result;
}

std::string Element::htmlContentImpl() const {
    std::string result = "<" + tagName_;
    for (const auto& attr : attributes_) {
        result += " " + attr.first + "=\"" + attr.second + "\"";
    }
    result += ">";
    for (const auto& child : children_) {
        if (child) {
            result += child->htmlContent();
        }
    }
    result += "</" + tagName_ + ">";
    return result;
}

}
