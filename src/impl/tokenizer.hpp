#ifndef TOKENIZER_HPP
#define TOKENIZER_HPP

#include <string_view>
#include <string>
#include <vector>
#include <optional>
#include <cstddef>

namespace htmlparser {

enum class TokenType {
    Doctype,
    StartTag,
    EndTag,
    Comment,
    Text,
    EOFToken
};

struct Attribute {
    std::string name;
    std::string value;
};

struct Token {
    TokenType type = TokenType::Text;
    std::string tagName;
    std::string data;
    std::vector<Attribute> attributes;
    bool selfClosing = false;
    bool acknowledged = false;
};

class Tokenizer {
public:
    explicit Tokenizer(std::string_view input);
    
    Token nextToken();
    Token peekToken();
    
private:
    std::string_view input_;
    size_t pos_ = 0;
    size_t tokenStart_ = 0;
    
    void consumeCharacter();
    void reconsume();
    char currentCharacter() const;
    char nextCharacter() const;
    bool isWhitespace(char c) const;
    bool isAlpha(char c) const;
    
    std::string_view getTagName();
    std::string_view getAttributeName();
    std::string_view getAttributeValue();
};

}

#endif
