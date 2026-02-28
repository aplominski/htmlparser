#include <iostream>
#include "html_parser.hpp"

int main() {
    auto parser = htmlparser::createParser();
    
    std::string html = R"(
        <html>
        <head>
            <title>Content Extraction Demo</title>
            <script>var tracking = 'data';</script>
            <style>.hidden { display: none; }</style>
        </head>
        <body>
            <div id="main">
                <h1>Welcome</h1>
                <p class="intro">This is an introduction paragraph.</p>
                <p>Another paragraph with <strong>bold</strong> and <em>italic</em> text.</p>
                <ul>
                    <li>First item</li>
                    <li>Second item</li>
                </ul>
                <script>console.log('inline script');</script>
                <div class="footer">Footer text</div>
            </div>
        </body>
        </html>
    )";
    
    auto doc = parser->parse(html);
    
    auto mainDiv = doc->getElementById("main");
    if (!mainDiv) {
        std::cerr << "Could not find main div" << std::endl;
        return 1;
    }
    
    std::cout << "=== textContent() ===" << std::endl;
    std::cout << mainDiv->textContent() << std::endl;
    
    std::cout << "\n=== htmlContent() ===" << std::endl;
    std::cout << mainDiv->htmlContent() << std::endl;
    
    std::cout << "\n=== extractRawContent() (Document) ===" << std::endl;
    std::cout << doc->extractRawContent() << std::endl;
    
    std::cout << "\n=== extractRawContent() (Element) ===" << std::endl;
    std::cout << "From main div: " << mainDiv->textContent() << std::endl;
    
    return 0;
}
