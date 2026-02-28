#include "../../html_parser.hpp"
#include <functional>
#include <cctype>

namespace htmlparser {

Document::Document() {}

void Document::setDocumentElement(std::unique_ptr<Element> elem) {
    documentElement_ = elem.get();
    children_.push_back(std::move(elem));
    buildIndex();
}

std::string Document::extractRawContent() const {
    const Node* contentRoot = documentElement_;
    
    if (!contentRoot) {
        return "";
    }
    
    const Element* elem = dynamic_cast<const Element*>(contentRoot);
    if (elem && (elem->tagName() == "html" || elem->tagName() == "HTML")) {
        for (const auto& child : elem->children()) {
            if (child) {
                const Element* childElem = dynamic_cast<const Element*>(child.get());
                if (childElem && (childElem->tagName() == "body" || childElem->tagName() == "BODY" ||
                                  childElem->tagName() == "main" || childElem->tagName() == "MAIN")) {
                    contentRoot = childElem;
                    break;
                }
            }
        }
    }
    
    std::string result = extractRawContentFromNode(contentRoot);
    
    std::string normalized;
    bool lastWasSpace = false;
    for (char c : result) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            if (!lastWasSpace && !normalized.empty()) {
                normalized += ' ';
                lastWasSpace = true;
            }
        } else {
            normalized += c;
            lastWasSpace = false;
        }
    }
    
    size_t start = 0;
    while (start < normalized.size() && std::isspace(static_cast<unsigned char>(normalized[start]))) {
        start++;
    }
    size_t end = normalized.size();
    while (end > start && std::isspace(static_cast<unsigned char>(normalized[end - 1]))) {
        end--;
    }
    
    return normalized.substr(start, end - start);
}

std::string Document::extractRawContentFromNode(const Node* node) const {
    if (!node) return "";
    
    std::string result;
    
    if (const Element* elem = dynamic_cast<const Element*>(node)) {
        std::string tag = elem->tagName();
        if (tag == "script" || tag == "SCRIPT" || tag == "style" || tag == "STYLE" ||
            tag == "noscript" || tag == "NOSCRIPT" || tag == "iframe" || tag == "IFRAME") {
            return "";
        }
        
        bool first = true;
        for (const auto& child : elem->children()) {
            if (child) {
                std::string childText = extractRawContentFromNode(child.get());
                if (!childText.empty()) {
                    if (!first && !result.empty() && result.back() != ' ' && result.back() != '\n') {
                        result += " ";
                    }
                    result += childText;
                    first = false;
                }
            }
        }
    } else if (const TextNode* text = dynamic_cast<const TextNode*>(node)) {
        std::string data = text->data();
        size_t start = 0;
        while (start < data.size() && std::isspace(static_cast<unsigned char>(data[start]))) {
            start++;
        }
        size_t end = data.size();
        while (end > start && std::isspace(static_cast<unsigned char>(data[end - 1]))) {
            end--;
        }
        if (start < end) {
            result = data.substr(start, end - start);
        }
    }
    
    return result;
}

void Document::buildIndex() {
    idIndex_.clear();
    
    if (documentElement_) {
        std::function<void(Node*)> indexNode = [&](Node* node) {
            if (!node) return;
            
            if (auto* elem = dynamic_cast<Element*>(node)) {
                auto id = elem->id();
                if (!id.empty()) {
                    idIndex_[id] = elem;
                }
            }
            
            for (auto& child : node->children_) {
                if (child) {
                    indexNode(child.get());
                }
            }
        };
        
        indexNode(documentElement_);
    }
}

Element* Document::getElementById(std::string_view id) {
    buildIndex();
    auto it = idIndex_.find(std::string(id));
    if (it != idIndex_.end()) {
        return it->second;
    }
    return nullptr;
}

const Element* Document::getElementById(std::string_view id) const {
    const_cast<Document*>(this)->buildIndex();
    auto it = idIndex_.find(std::string(id));
    if (it != idIndex_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<Element*> Document::getElementsByTagName(std::string_view tagName) {
    std::vector<Element*> result;
    for (auto& child : children()) {
        if (child) {
            collectElementsByTag(child.get(), std::string(tagName), result);
        }
    }
    return result;
}

void Document::collectElementsByTag(Node* node, const std::string& tagName, std::vector<Element*>& result) {
    if (!node) return;
    
    if (auto* elem = dynamic_cast<Element*>(node)) {
        if (elem->tagName() == tagName || tagName == "*") {
            result.push_back(elem);
        }
    }
    
    for (const auto& child : node->children()) {
        if (child) {
            collectElementsByTag(child.get(), tagName, result);
        }
    }
}

std::vector<Element*> Document::getElementsByClassName(std::string_view className) {
    std::vector<Element*> result;
    for (auto& child : children()) {
        if (child) {
            collectElementsByClass(child.get(), std::string(className), result);
        }
    }
    return result;
}

void Document::collectElementsByClass(Node* node, const std::string& className, std::vector<Element*>& result) {
    if (!node) return;
    
    if (auto* elem = dynamic_cast<Element*>(node)) {
        auto classes = elem->className();
        if (!classes.empty()) {
            size_t start = 0;
            size_t pos = classes.find(' ');
            while (pos != std::string::npos) {
                if (classes.substr(start, pos - start) == className) {
                    result.push_back(elem);
                    return;
                }
                start = pos + 1;
                pos = classes.find(' ', start);
            }
            if (classes.substr(start) == className) {
                result.push_back(elem);
            }
        }
    }
    
    for (const auto& child : node->children()) {
        if (child) {
            collectElementsByClass(child.get(), className, result);
        }
    }
}

}
