# Examples

This directory contains example programs demonstrating various features of the HTML Parser library.

## Running Examples

```bash
# Build all examples
meson setup build
ninja -C build

# Run a specific example
./build/examples/example_name
```

## Example Files

### 1. basic_usage (main.cpp)

Basic usage: parsing HTML, finding elements by ID and tag name, accessing attributes.

**Key features demonstrated:**
- Creating a parser
- Parsing HTML from string
- Using `getElementById()`
- Using `getElementsByTagName()`
- Accessing attributes with `getAttribute()`
- Getting `textContent()`

### 2. extract_content

Demonstrates content extraction methods.

**Key features demonstrated:**
- `textContent()` - get all text from element and descendants
- `htmlContent()` - get full HTML markup
- `extractRawContent()` - get readable text (skips script/style tags)

### 3. attributes

Shows attribute manipulation.

**Key features demonstrated:**
- `hasAttribute()` - check if attribute exists
- `getAttribute()` - get attribute value
- `setAttribute()` - set attribute value
- `id()` - get id attribute
- `className()` - get class attribute (space-separated)
- `attributeNames()` - get all attribute names

### 4. navigation

Demonstrates DOM tree navigation.

**Key features demonstrated:**
- Accessing children via `children()`
- Accessing parent via `parent()`
- Iterating over child nodes
- Using `nodeName()` to identify node types

### 5. query_elements

Shows different query methods.

**Key features demonstrated:**
- `getElementById()` - find by ID
- `getElementsByTagName()` - find by tag name
- `getElementsByClassName()` - find by class name
- Using `*` to get all elements of any tag

## Building Custom Examples

Compile manually:

```bash
c++ -std=c++20 your_example.cpp \
    -I/path/to/include \
    -L/path/to/build/src \
    -lhtmlparser \
    -o your_example
```

Or link statically:

```bash
c++ -std=c++20 your_example.cpp \
    /path/to/build/src/libhtmlparser_static.a \
    -o your_example
```
