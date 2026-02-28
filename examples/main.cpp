#include <iostream>
#include "html_parser.hpp"

int main() {
    auto parser = htmlparser::createParser();
    
    std::string html = "<html><head><title>Test</title></head><body><div id=\"main\" class=\"container\"><p>Hello World</p><span id=\"color\" style=\"color:red;\">Red text</span></div></body></html>";
    
    auto doc = parser->parse(html);
    
    auto elem = doc->getElementById("main");
    std::cout << "Raw content: " << doc->extractRawContent() << std::endl;
    if (elem) {
        std::cout << "Found element by ID: " << elem->tagName() << std::endl;
        std::cout << "Text content: " << elem->textContent() << std::endl;
    }
    
    auto colorElem = doc->getElementById("color");
    if (colorElem) {
        auto style = colorElem->getAttribute("style");
        if (style) {
            std::cout << "Color style: " << *style << std::endl;
        }
    }
    
    auto divs = doc->getElementsByTagName("div");
    std::cout << "Found " << divs.size() << " divs" << std::endl;
    
    auto paragraphs = doc->getElementsByTagName("p");
    std::cout << "Found " << paragraphs.size() << " paragraphs" << std::endl;
    
    return 0;
}
