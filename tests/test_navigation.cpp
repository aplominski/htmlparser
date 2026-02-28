#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    
    auto doc = parser->parse(std::string_view("<div id='test'>First</div><span id='test'>Second</span>"));
    auto elem = doc->getElementById("test");
    if (!elem) {
        std::cerr << "FAIL: Should find at least one element with id" << std::endl;
        return 1;
    }
    
    auto doc2 = parser->parse(std::string_view(""));
    if (doc2->documentElement() != nullptr) {
        std::cerr << "FAIL: Empty document should have no document element" << std::endl;
        return 1;
    }
    
    auto doc3 = parser->parse(std::string_view("<img src='test.png'/><br/><hr/>"));
    auto imgs = doc3->getElementsByTagName("img");
    if (imgs.size() != 1) {
        std::cerr << "FAIL: Should find 1 img, got " << imgs.size() << std::endl;
        return 1;
    }
    auto brs = doc3->getElementsByTagName("br");
    if (brs.size() != 1) {
        std::cerr << "FAIL: Should find 1 br, got " << brs.size() << std::endl;
        return 1;
    }
    
    auto doc4 = parser->parse(std::string_view("<ul><li><a href='#'>Link</a></li></ul>"));
    auto li = doc4->getElementsByTagName("li")[0];
    if (li->children().size() != 1) {
        std::cerr << "FAIL: li should have 1 child, got " << li->children().size() << std::endl;
        return 1;
    }
    auto a = doc4->getElementsByTagName("a")[0];
    if (a->textContent() != "Link") {
        std::cerr << "FAIL: Nested link text should be 'Link'" << std::endl;
        return 1;
    }
    
    auto doc5 = parser->parse(std::string_view("<div><p>1</p><p>2</p></div>"));
    auto div = doc5->getElementsByTagName("div")[0];
    if (div->children().size() != 2) {
        std::cerr << "FAIL: div should have 2 children, got " << div->children().size() << std::endl;
        return 1;
    }
    
    return 0;
}
