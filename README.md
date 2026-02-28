# HTML Parser

Lightweight C++ HTML parser library.

## Build

```bash
meson setup build
meson compile -C build
```

## Test

```bash
meson test -C build
```

## Usage

```cpp
#include "html_parser.hpp"

auto parser = htmlparser::createParser();
auto doc = parser->parse("<html><body><div id=\"main\">Hello</div></body></html>");

auto elem = doc->getElementById("main");
if (elem) {
    std::cout << elem->textContent() << std::endl;
}
```

## License
GPL3-Or-Later. See LICENSE file for more informations.
