#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    if (!parser.get()) {
        std::cerr << "FAIL: Parser should be created" << std::endl;
        return 1;
    }
    
    auto doc = parser->parse(std::string_view("<html><body>Hello</body></html>"));
    if (!doc.get()) {
        std::cerr << "FAIL: Document should be created" << std::endl;
        return 1;
    }
    if (!doc->documentElement()) {
        std::cerr << "FAIL: Document element should exist" << std::endl;
        return 1;
    }
    
    return 0;
}
