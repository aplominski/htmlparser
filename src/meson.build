htmlparser_sources = files(
    'impl/dom/node.cpp',
    'impl/dom/element.cpp',
    'impl/dom/text_node.cpp',
    'impl/dom/document.cpp',
    'impl/tokenizer.cpp',
    'html_parser_impl.cpp',
)

htmlparser_headers = files(
    'html_parser.hpp',
)

incdirs = include_directories('.')

static_lib = static_library('htmlparser_static', htmlparser_sources,
    install: true,
    include_directories: incdirs,
)

shared_lib = shared_library('htmlparser', htmlparser_sources,
    install: true,
    include_directories: incdirs,
    version: meson.project_version(),
    soversion: 0,
)

htmlparser_dep = declare_dependency(
    link_with: [static_lib, shared_lib],
    include_directories: incdirs,
)

install_headers(htmlparser_headers, subdir: 'htmlparser')
