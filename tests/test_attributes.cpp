#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    
    auto doc = parser->parse(std::string_view("<a href='https://example.com' title='Link'>Link</a>"));
    auto anchor = doc->getElementsByTagName("a")[0];
    
    auto href = anchor->getAttribute("href");
    if (!href.has_value()) {
        std::cerr << "FAIL: href attribute should exist" << std::endl;
        return 1;
    }
    if (*href != "https://example.com") {
        std::cerr << "FAIL: href value should be 'https://example.com', got '" << *href << "'" << std::endl;
        return 1;
    }
    
    auto missing = anchor->getAttribute("nonexistent");
    if (missing.has_value()) {
        std::cerr << "FAIL: Missing attribute should return nullopt" << std::endl;
        return 1;
    }
    
    auto doc2 = parser->parse(std::string_view("<div id='test' class='foo'>Content</div>"));
    auto elem = doc2->getElementById("test");
    if (!elem->hasAttribute("id")) {
        std::cerr << "FAIL: Should have 'id' attribute" << std::endl;
        return 1;
    }
    if (!elem->hasAttribute("class")) {
        std::cerr << "FAIL: Should have 'class' attribute" << std::endl;
        return 1;
    }
    if (elem->hasAttribute("style")) {
        std::cerr << "FAIL: Should not have 'style' attribute" << std::endl;
        return 1;
    }
    
    auto doc3 = parser->parse(std::string_view("<div id='main' class='container wrapper'>Content</div>"));
    auto elem3 = doc3->getElementById("main");
    if (elem3->id() != "main") {
        std::cerr << "FAIL: id() should return 'main'" << std::endl;
        return 1;
    }
    if (elem3->className() != "container wrapper") {
        std::cerr << "FAIL: className() should return 'container wrapper'" << std::endl;
        return 1;
    }
    
    auto doc4 = parser->parse(std::string_view("<div id='test' class='foo' data-x='1'>Content</div>"));
    auto elem4 = doc4->getElementById("test");
    auto names = elem4->attributeNames();
    if (names.size() != 3) {
        std::cerr << "FAIL: Should have 3 attributes, got " << names.size() << std::endl;
        return 1;
    }
    if (!elem4->hasAttribute("id")) {
        std::cerr << "FAIL: Should have id" << std::endl;
        return 1;
    }
    if (!elem4->hasAttribute("class")) {
        std::cerr << "FAIL: Should have class" << std::endl;
        return 1;
    }
    if (!elem4->hasAttribute("data-x")) {
        std::cerr << "FAIL: Should have data-x" << std::endl;
        return 1;
    }
    
    auto doc5 = parser->parse(std::string_view("<div>Content</div>"));
    auto elem5 = doc5->getElementsByTagName("div")[0];
    elem5->setAttribute("data-new", "value");
    auto attr = elem5->getAttribute("data-new");
    if (!attr.has_value()) {
        std::cerr << "FAIL: New attribute should exist" << std::endl;
        return 1;
    }
    if (*attr != "value") {
        std::cerr << "FAIL: Attribute value should be 'value'" << std::endl;
        return 1;
    }
    
    return 0;
}
