# API Reference

## Creating a Parser

```cpp
#include "html_parser.hpp"

auto parser = htmlparser::createParser();
```

## Parsing HTML

```cpp
// Parse from string
auto doc = parser->parse("<html><body>...</body></html>");

// Parse from string_view
std::string_view html = "<div>Content</div>";
auto doc = parser->parse(html);

// Parse from file
auto doc = parser->parseFile("page.html");
```

## Document Class

### Query Methods

```cpp
// Get element by ID
Element* getElementById(std::string_view id);

// Get all elements by tag name
std::vector<Element*> getElementsByTagName(std::string_view tagName);

// Get all elements by class name
std::vector<Element*> getElementsByClassName(std::string_view className);
```

### Content Methods

```cpp
// Get raw HTML content (full document)
std::string extractRawContent() const;

// Get document element (root <html> element)
Element* documentElement();
```

### Navigation

```cpp
// Get children
const std::vector<std::unique_ptr<Node>>& children() const;

// Get parent
const Node* parent() const;
```

## Element Class

### Creation

Elements are created automatically during parsing. You access them through Document methods.

### Tag Name

``````cpp
// Get tag name
std::string tagName() const;

// Also available via nodeName()
std::string nodeName() const override;
```

### Attributes

```cpp
// Check if attribute exists
bool hasAttribute(std::string_view name) const;

// Get attribute value (returns optional)
std::optional<std::string> getAttribute(std::string_view name) const;

// Get all attribute names
std::vector<std::string> attributeNames() const;

// Set attribute
void setAttribute(std::string_view name, std::string_view value);
```

### Common Attributes

```cpp
// Get id attribute
std::string id() const;

// Get class attribute (returns space-separated list)
std::string className() const;
```

### Content

```cpp
// Get text content (recursive, all descendant text)
std::string textContent() const;

// Get HTML content (full markup with children)
std::string htmlContent() const;
```

### Navigation

```cpp
// Get children
const std::vector<std::unique_ptr<Node>>& children() const;

// Get parent
Node* parent();
const Node* parent() const;
```

## TextNode Class

Represents text content within the document.

```cpp
// Get the text data
std::string data() const;

// Get as text content (same as data for TextNode)
std::string textContent() const;
```

## Node Class

Base class for all document nodes.

```cpp
// Get node name (tag name for elements, #text for text nodes, #document for Document)
std::string nodeName() const;

// Get text content
std::string textContent() const;

// Get HTML content
std::string htmlContent() const;

// Navigation
Node* parent();
const Node* parent() const;
const std::vector<std::unique_ptr<Node>>& children() const;

// Add child
void appendChild(std::unique_ptr<Node> child);
```

## Complete Example

```cpp
#include <iostream>
#include "html_parser.hpp"

int main() {
    auto parser = htmlparser::createParser();
    
    std::string html = R"(
        <html>
        <head>
            <title>Test Page</title>
            <script>console.log('skip this');</script>
        </head>
        <body>
            <div id="main" class="container">
                <h1>Hello World</h1>
                <p class="intro">Welcome to my page</p>
                <ul>
                    <li>Item 1</li>
                    <li>Item 2</li>
                </ul>
            </div>
        </body>
        </html>
    )";
    
    auto doc = parser->parse(html);
    
    // Get element by ID
    auto mainDiv = doc->getElementById("main");
    if (mainDiv) {
        std::cout << "Tag: " << mainDiv->tagName() << std::endl;
        std::cout << "ID: " << mainDiv->id() << std::endl;
        std::cout << "Class: " << mainDiv->className() << std::endl;
        std::cout << "Text: " << mainDiv->textContent() << std::endl;
    }
    
    // Get elements by tag name
    auto divs = doc->getElementsByTagName("div");
    auto paragraphs = doc->getElementsByTagName("p");
    auto lis = doc->getElementsByTagName("li");
    
    std::cout << "Divs: " << divs.size() << std::endl;
    std::cout << "Paragraphs: " << paragraphs.size() << std::endl;
    std::cout << "List items: " << lis.size() << std::endl;
    
    // Get elements by class
    auto intros = doc->getElementsByClassName("intro");
    
    // Get attribute
    auto style = mainDiv->getAttribute("class");
    if (style) {
        std::cout << "Class attr: " << *style << std::endl;
    }
    
    // Extract readable text (skips script/style)
    std::cout << "Raw content: " << doc->extractRawContent() << std::endl;
    
    return 0;
}
```

## Return Values

- `getElementById()` returns `nullptr` if not found
- `getAttribute()` returns `std::nullopt` if attribute doesn't exist
- `id()` and `className()` return empty string if not set
- Query methods (`getElementsByTagName`, `getElementsByClassName`) return empty vector if no matches
