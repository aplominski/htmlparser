#include <iostream>
#include "html_parser.hpp"

int main() {
    auto parser = htmlparser::createParser();
    
    std::string html = R"(
        <div id="container" class="main-wrapper" data-value="123" style="margin: 10px;">
            <span id="item1" class="item active">First</span>
            <span id="item2" class="item">Second</span>
            <a href="https://example.com" target="_blank" rel="noopener">Link</a>
            <img src="image.png" alt="An image" width="100" height="200"/>
        </div>
    )";
    
    auto doc = parser->parse(html);
    auto container = doc->getElementById("container");
    
    if (!container) {
        std::cerr << "Container not found" << std::endl;
        return 1;
    }
    
    std::cout << "=== Attribute Access ===" << std::endl;
    
    std::cout << "ID: " << container->id() << std::endl;
    std::cout << "Class: " << container->className() << std::endl;
    
    auto style = container->getAttribute("style");
    if (style) {
        std::cout << "Style: " << *style << std::endl;
    }
    
    auto dataValue = container->getAttribute("data-value");
    if (dataValue) {
        std::cout << "Data-value: " << *dataValue << std::endl;
    }
    
    std::cout << "\n=== Check Attributes ===" << std::endl;
    std::cout << "Has 'id': " << (container->hasAttribute("id") ? "yes" : "no") << std::endl;
    std::cout << "Has 'data-foo': " << (container->hasAttribute("data-foo") ? "yes" : "no") << std::endl;
    
    std::cout << "\n=== All Attribute Names ===" << std::endl;
    for (const auto& name : container->attributeNames()) {
        std::cout << "- " << name << std::endl;
    }
    
    std::cout << "\n=== Setting Attributes ===" << std::endl;
    container->setAttribute("data-modified", "true");
    auto modified = container->getAttribute("data-modified");
    if (modified) {
        std::cout << "New attribute set: " << *modified << std::endl;
    }
    
    std::cout << "\n=== Child Element Attributes ===" << std::endl;
    auto link = doc->getElementById("item1");
    if (link) {
        std::cout << "Link href: " << *link->getAttribute("class") << std::endl;
    }
    
    auto allSpans = doc->getElementsByTagName("span");
    for (const auto& span : allSpans) {
        std::cout << "Span " << span->id() << " classes: " << span->className() << std::endl;
    }
    
    return 0;
}
