#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    
    auto doc = parser->parse(std::string_view("<div><p>1</p><p>2</p><p>3</p></div>"));
    auto paragraphs = doc->getElementsByTagName("p");
    if (paragraphs.size() != 3) {
        std::cerr << "FAIL: Should find 3 paragraphs, got " << paragraphs.size() << std::endl;
        return 1;
    }
    
    auto doc2 = parser->parse(std::string_view("<div><span>1</span><p>2</p></div>"));
    auto all = doc2->getElementsByTagName("*");
    if (all.size() != 3) {
        std::cerr << "FAIL: Should find all 3 elements (div + span + p), got " << all.size() << std::endl;
        return 1;
    }
    
    auto doc3 = parser->parse(std::string_view("<div><span class='item'>1</span><p class='item'>2</p></div>"));
    auto items = doc3->getElementsByClassName("item");
    if (items.size() != 2) {
        std::cerr << "FAIL: Should find 2 elements with class 'item', got " << items.size() << std::endl;
        return 1;
    }
    
    return 0;
}
