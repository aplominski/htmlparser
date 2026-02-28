#ifndef HTML_PARSER_HPP
#define HTML_PARSER_HPP

#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <unordered_map>

namespace htmlparser {

class HtmlParser;

class Node {
public:
    virtual ~Node() = default;
    virtual std::string nodeName() const { return "#node"; }
    virtual std::string textContent() const { return textContentImpl(); }
    virtual std::string htmlContent() const { return htmlContentImpl(); }
    
    const Node* parent() const { return parent_; }
    Node* parent() { return parent_; }
    const std::vector<std::unique_ptr<Node>>& children() const { return children_; }
    std::vector<std::unique_ptr<Node>>& children() { return children_; }
    
    void appendChild(std::unique_ptr<Node> child);
    
    Node* parent_ = nullptr;
    std::vector<std::unique_ptr<Node>> children_;
    
protected:
    virtual std::string nodeNameImpl() const { return "#node"; }
    virtual std::string textContentImpl() const;
    virtual std::string htmlContentImpl() const;
};

class Element : public Node {
public:
    explicit Element(std::string_view tagName);
    
    std::string nodeName() const override { return tagName_; }
    std::string tagName() const { return tagName_; }
    
    bool hasAttribute(std::string_view name) const;
    std::optional<std::string> getAttribute(std::string_view name) const;
    std::vector<std::string> attributeNames() const;
    std::string id() const;
    std::string className() const;
    void setAttribute(std::string_view name, std::string_view value);
    
protected:
    std::string nodeNameImpl() const override { return tagName_; }
    std::string textContentImpl() const override;
    std::string htmlContentImpl() const override;
    
private:
    std::string tagName_;
    std::unordered_map<std::string, std::string> attributes_;
};

class TextNode : public Node {
public:
    explicit TextNode(std::string_view data);
    std::string nodeName() const override { return "#text"; }
    std::string data() const { return data_; }
    
protected:
    std::string nodeNameImpl() const override { return "#text"; }
    std::string textContentImpl() const override { return data_; }
    std::string htmlContentImpl() const override { return data_; }
    
private:
    std::string data_;
};

class Document : public Node {
public:
    Document();
    std::string nodeName() const override { return "#document"; }
    
    Element* documentElement() { return documentElement_; }
    const Element* documentElement() const { return documentElement_; }
    
    Element* getElementById(std::string_view id);
    const Element* getElementById(std::string_view id) const;
    
    std::vector<Element*> getElementsByTagName(std::string_view tagName);
    std::vector<Element*> getElementsByClassName(std::string_view className);
    
    void setDocumentElement(std::unique_ptr<Element> elem);
    
    std::string extractRawContent() const;
    
private:
    void buildIndex();
    void collectElementsByTag(Node* node, const std::string& tagName, std::vector<Element*>& result);
    void collectElementsByClass(Node* node, const std::string& className, std::vector<Element*>& result);
    std::string extractRawContentFromNode(const Node* node) const;
    
    Element* documentElement_ = nullptr;
    std::unordered_map<std::string, Element*> idIndex_;
};

class HtmlParser {
public:
    std::unique_ptr<Document> parse(const std::string& html);
    std::unique_ptr<Document> parse(std::string_view html);
    std::unique_ptr<Document> parseFile(const std::string& path);
};

std::unique_ptr<HtmlParser> createParser();

}

#endif
