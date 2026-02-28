#include "html_parser.hpp"
#include <iostream>

int main() {
    auto parser = htmlparser::createParser();
    
    auto doc = parser->parse(std::string_view("<div><p>Hello</p><p>World</p></div>"));
    auto divs = doc->getElementsByTagName("div");
    auto divElem = divs[0];
    auto text = divElem->textContent();
    if (text != "HelloWorld") {
        std::cerr << "FAIL: textContent should return 'HelloWorld', got '" << text << "'" << std::endl;
        return 1;
    }
    
    auto doc2 = parser->parse(std::string_view("<div><p>Hello <strong>World</strong>!</p></div>"));
    auto div2 = doc2->getElementsByTagName("div")[0];
    auto text2 = div2->textContent();
    if (text2 != "Hello World!") {
        std::cerr << "FAIL: textContent should include nested text, got '" << text2 << "'" << std::endl;
        return 1;
    }
    
    auto doc3 = parser->parse(std::string_view("<div id='test'><p>Content</p></div>"));
    auto elem = doc3->getElementById("test");
    auto html = elem->htmlContent();
    if (html.find("<div") == std::string::npos) {
        std::cerr << "FAIL: Should contain opening tag" << std::endl;
        return 1;
    }
    if (html.find("</div>") == std::string::npos) {
        std::cerr << "FAIL: Should contain closing tag" << std::endl;
        return 1;
    }
    if (html.find("<p>") == std::string::npos) {
        std::cerr << "FAIL: Should contain child" << std::endl;
        return 1;
    }
    
    auto doc4 = parser->parse(std::string_view(
        "<html>"
        "<head><script>var x = 1;</script></head>"
        "<body>"
        "<div>Hello World</div>"
        "</body>"
        "</html>"
    ));
    auto raw = doc4->extractRawContent();
    if (raw != "Hello World") {
        std::cerr << "FAIL: extractRawContent should return 'Hello World', got '" << raw << "'" << std::endl;
        return 1;
    }
    
    auto doc5 = parser->parse(std::string_view(
        "<html>"
        "<head><style>.foo {}</style></head>"
        "<body>"
        "<p>Text before</p>"
        "<style>body {}</style>"
        "<p>Text after</p>"
        "</body>"
        "</html>"
    ));
    auto raw5 = doc5->extractRawContent();
    if (raw5 != "Text before Text after") {
        std::cerr << "FAIL: extractRawContent should skip style tags, got '" << raw5 << "'" << std::endl;
        return 1;
    }
    
    auto doc6 = parser->parse(std::string_view("<div><p>Hello</p></div>"));
    auto raw6 = doc6->extractRawContent();
    if (raw6 != "Hello") {
        std::cerr << "FAIL: Should work without html/body wrapper, got '" << raw6 << "'" << std::endl;
        return 1;
    }
    
    return 0;
}
