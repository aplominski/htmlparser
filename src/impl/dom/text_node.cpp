#include "../../html_parser.hpp"

namespace htmlparser {

TextNode::TextNode(std::string_view data) : data_(data) {}

}
