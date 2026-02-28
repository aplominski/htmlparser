# HTML Parser Library

A modular, header-only capable C++ HTML parsing library with a DOM-like interface.

## Features

- **DOM Tree**: Full DOM representation with Node, Element, TextNode, and Document classes
- **Query Methods**: `getElementById()`, `getElementsByTagName()`, `getElementsByClassName()`
- **Attribute Access**: Get/set attributes, id, className
- **Content Extraction**: 
  - `textContent()` - get text content from elements
  - `htmlContent()` - get full HTML markup
  - `extractRawContent()` - extract readable text (skips script/style tags)
- **Polymorphic Interface**: Use through `IHtmlParser`, `IDocument`, `INode` interfaces
- **No External Dependencies**: Pure C++ implementation

## Quick Start

```cpp
#include "src/html_parser.hpp"

int main() {
    auto parser = htmlparser::createParser();
    auto doc = parser->parse("<html><body><div id='main'>Hello</div></body></html>");
    
    auto elem = doc->getElementById("main");
    if (elem) {
        std::cout << elem->textContent() << std::endl;  // "Hello"
    }
    
    return 0;
}
```

## Build

```bash
meson setup build
ninja -C build
```

See [Building](building.md) for detailed build instructions.

## Examples

See [Examples](examples.md) for more usage examples.

## API Reference

See [API Reference](api.md) for complete API documentation.
