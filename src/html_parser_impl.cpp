#include "html_parser.hpp"
#include "impl/tokenizer.hpp"
#include <sstream>
#include <fstream>
#include <stack>

namespace htmlparser {

std::unique_ptr<Document> HtmlParser::parse(std::string_view html) {
    auto doc = std::make_unique<Document>();
    Tokenizer tokenizer(html);
    std::stack<Element*> openTags;
    
    Token token;
    while ((token = tokenizer.nextToken()).type != TokenType::EOFToken) {
        switch (token.type) {
            case TokenType::StartTag: {
                auto elem = std::make_unique<Element>(token.tagName);
                
                for (auto& attr : token.attributes) {
                    elem->setAttribute(attr.name, attr.value);
                }
                
                if (openTags.empty()) {
                    if (!doc->documentElement()) {
                        Element* elemPtr = elem.get();
                        doc->setDocumentElement(std::move(elem));
                        if (!token.selfClosing && token.tagName != "br" && token.tagName != "img" && 
                            token.tagName != "input" && token.tagName != "meta" && token.tagName != "link") {
                            openTags.push(elemPtr);
                        }
                    } else {
                        Element* elemPtr = elem.get();
                        doc->children_.back()->children_.push_back(std::move(elem));
                        if (!token.selfClosing && token.tagName != "br" && token.tagName != "img" && 
                            token.tagName != "input" && token.tagName != "meta" && token.tagName != "link") {
                            openTags.push(elemPtr);
                        }
                    }
                } else {
                    Element* elemPtr = elem.get();
                    openTags.top()->children_.push_back(std::move(elem));
                    if (!token.selfClosing && token.tagName != "br" && token.tagName != "img" && 
                        token.tagName != "input" && token.tagName != "meta" && token.tagName != "link") {
                        openTags.push(elemPtr);
                    }
                }
                break;
            }
            case TokenType::EndTag: {
                if (!openTags.empty()) {
                    auto tagName = openTags.top()->tagName();
                    if (tagName == token.tagName) {
                        openTags.pop();
                    }
                }
                break;
            }
            case TokenType::Text: {
                if (!token.data.empty()) {
                    auto textNode = std::make_unique<TextNode>(token.data);
                    
                    if (openTags.empty()) {
                        if (doc->children_.empty()) {
                            doc->children_.push_back(std::move(textNode));
                        }
                    } else {
                        openTags.top()->children_.push_back(std::move(textNode));
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    
    return doc;
}

std::unique_ptr<Document> HtmlParser::parse(const std::string& html) {
    return parse(std::string_view(html));
}

std::unique_ptr<Document> HtmlParser::parseFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return nullptr;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parse(buffer.str());
}

std::unique_ptr<HtmlParser> createParser() {
    return std::make_unique<HtmlParser>();
}

}
