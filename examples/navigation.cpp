#include <iostream>
#include "html_parser.hpp"

void printNode(htmlparser::Node* node, int indent = 0) {
    std::string pad(indent * 2, ' ');
    
    std::cout << pad << "Node: " << node->nodeName();
    
    auto* elem = dynamic_cast<htmlparser::Element*>(node);
    if (elem) {
        std::cout << " (tag: " << elem->tagName() << ")";
    }
    std::cout << std::endl;
    
    for (const auto& child : node->children()) {
        if (child) {
            printNode(child.get(), indent + 1);
        }
    }
}

void traverseTree(htmlparser::Node* node, int depth = 0) {
    if (!node) return;
    
    std::string indent(depth * 2, ' ');
    
    if (auto* elem = dynamic_cast<htmlparser::Element*>(node)) {
        std::cout << indent << "[ELEMENT] " << elem->tagName();
        if (!elem->id().empty()) {
            std::cout << " #" << elem->id();
        }
        if (!elem->className().empty()) {
            std::cout << " ." << elem->className();
        }
        std::cout << std::endl;
        
        for (const auto& child : elem->children()) {
            traverseTree(child.get(), depth + 1);
        }
    } else if (auto* text = dynamic_cast<htmlparser::TextNode*>(node)) {
        std::string data = text->data();
        if (!data.empty()) {
            if (data.find_first_not_of(" \t\n\r") != std::string::npos) {
                std::cout << indent << "[TEXT] \"" << data << "\"" << std::endl;
            }
        }
    }
}

int main() {
    auto parser = htmlparser::createParser();
    
    std::string html = R"(
        <html>
        <head><title>Tree Demo</title></head>
        <body>
            <div id="container" class="wrapper">
                <header class="header">
                    <h1>Title</h1>
                </header>
                <main>
                    <article class="post">
                        <p>Paragraph 1</p>
                        <p>Paragraph 2</p>
                    </article>
                    <aside class="sidebar">
                        <ul>
                            <li>Item A</li>
                            <li>Item B</li>
                        </ul>
                    </aside>
                </main>
            </div>
        </body>
        </html>
    )";
    
    auto doc = parser->parse(html);
    
    std::cout << "=== Document Tree Structure ===" << std::endl;
    std::cout << "Root: " << doc->nodeName() << std::endl;
    std::cout << "Document element: " << doc->documentElement()->tagName() << std::endl;
    
    std::cout << "\n=== Full Tree Traversal ===" << std::endl;
    for (const auto& child : doc->children()) {
        traverseTree(child.get());
    }
    
    std::cout << "\n=== Navigate via Parent/Child ===" << std::endl;
    auto main = doc->getElementById("container");
    if (main) {
        std::cout << "Found: " << main->tagName() << std::endl;
        std::cout << "Children count: " << main->children().size() << std::endl;
        
        for (const auto& child : main->children()) {
            if (child) {
                auto* childElem = dynamic_cast<htmlparser::Element*>(child.get());
                if (childElem) {
                    std::cout << "  Child element: " << childElem->tagName() << std::endl;
                }
            }
        }
    }
    
    std::cout << "\n=== Using getElementsByTagName ===" << std::endl;
    auto allDivs = doc->getElementsByTagName("div");
    auto allPs = doc->getElementsByTagName("p");
    auto allLis = doc->getElementsByTagName("li");
    
    std::cout << "Divs: " << allDivs.size() << std::endl;
    std::cout << "Paragraphs: " << allPs.size() << std::endl;
    std::cout << "List items: " << allLis.size() << std::endl;
    
    std::cout << "\n=== Using getElementsByClassName ===" << std::endl;
    auto posts = doc->getElementsByClassName("post");
    auto sidebars = doc->getElementsByClassName("sidebar");
    
    std::cout << "Posts: " << posts.size() << std::endl;
    std::cout << "Sidebars: " << sidebars.size() << std::endl;
    
    return 0;
}
