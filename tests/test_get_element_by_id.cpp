#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    
    auto doc = parser->parse(std::string_view("<div id='test'>Content</div>"));
    auto elem = doc->getElementById("test");
    if (!elem) {
        std::cerr << "FAIL: Element with id 'test' should be found" << std::endl;
        return 1;
    }
    if (elem->tagName() != "div") {
        std::cerr << "FAIL: Tag name should be 'div'" << std::endl;
        return 1;
    }
    
    auto nonexistent = doc->getElementById("nonexistent");
    if (nonexistent != nullptr) {
        std::cerr << "FAIL: Should return null for nonexistent id" << std::endl;
        return 1;
    }
    
    auto doc2 = parser->parse(std::string_view("<div id='test'>Content</div>"));
    auto nonexistent2 = doc2->getElementById("nonexistent");
    if (nonexistent2 != nullptr) {
        std::cerr << "FAIL: Should return null for nonexistent id" << std::endl;
        return 1;
    }
    
    return 0;
}
