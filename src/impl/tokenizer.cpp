#include "tokenizer.hpp"
#include <cctype>
#include <algorithm>

namespace htmlparser {

Tokenizer::Tokenizer(std::string_view input) : input_(input) {}

char Tokenizer::currentCharacter() const {
    return pos_ < input_.size() ? input_[pos_] : '\0';
}

char Tokenizer::nextCharacter() const {
    return (pos_ + 1) < input_.size() ? input_[pos_ + 1] : '\0';
}

bool Tokenizer::isWhitespace(char c) const {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

bool Tokenizer::isAlpha(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c == 'Z');
}

void Tokenizer::consumeCharacter() {
    if (pos_ < input_.size()) {
        ++pos_;
    }
}

void Tokenizer::reconsume() {
    if (pos_ > 0) {
        --pos_;
    }
}

std::string_view Tokenizer::getTagName() {
    size_t start = pos_;
    while (currentCharacter() != '\0' && !isWhitespace(currentCharacter()) && 
           currentCharacter() != '>' && currentCharacter() != '/') {
        consumeCharacter();
    }
    return std::string_view(input_.data() + start, pos_ - start);
}

std::string_view Tokenizer::getAttributeName() {
    size_t start = pos_;
    while (currentCharacter() != '\0' && currentCharacter() != '=' && 
           currentCharacter() != '>' && !isWhitespace(currentCharacter())) {
        consumeCharacter();
    }
    return std::string_view(input_.data() + start, pos_ - start);
}

std::string_view Tokenizer::getAttributeValue() {
    char quote = currentCharacter();
    bool quoted = (quote == '"' || quote == '\'');
    if (quoted) {
        consumeCharacter();
    }
    size_t start = pos_;
    while (currentCharacter() != '\0') {
        if (quoted) {
            if (currentCharacter() == quote) {
                consumeCharacter();
                break;
            }
        } else {
            if (isWhitespace(currentCharacter()) || currentCharacter() == '>') {
                break;
            }
        }
        consumeCharacter();
    }
    return std::string_view(input_.data() + start, pos_ - start - (quoted ? 1 : 0));
}

Token Tokenizer::nextToken() {
    while (pos_ < input_.size()) {
        char c = currentCharacter();
        
        if (c == '<') {
            if (nextCharacter() == '/') {
                pos_ += 2;
                Token token;
                token.type = TokenType::EndTag;
                token.tagName = std::string(getTagName());
                while (currentCharacter() != '>' && currentCharacter() != '\0') {
                    consumeCharacter();
                }
                if (currentCharacter() == '>') {
                    consumeCharacter();
                }
                return token;
            } else if (isAlpha(c = nextCharacter())) {
                pos_++;
                Token token;
                token.type = TokenType::StartTag;
                token.tagName = std::string(getTagName());
                
                while (currentCharacter() != '>' && currentCharacter() != '\0') {
                    if (isWhitespace(currentCharacter())) {
                        consumeCharacter();
                        continue;
                    }
                    if (currentCharacter() == '/') {
                        token.selfClosing = true;
                        consumeCharacter();
                        continue;
                    }
                    auto attrName = getAttributeName();
                    std::string attrValue;
                    if (currentCharacter() == '=') {
                        consumeCharacter();
                        attrValue = std::string(getAttributeValue());
                    }
                    if (!attrName.empty()) {
                        Attribute attr;
                        attr.name = std::string(attrName);
                        attr.value = std::string(attrValue);
                        token.attributes.push_back(attr);
                    }
                }
                if (currentCharacter() == '>') {
                    consumeCharacter();
                }
                return token;
            }
        }
        
        size_t textStart = pos_;
        while (pos_ < input_.size() && currentCharacter() != '<') {
            consumeCharacter();
        }
        
        if (textStart < pos_) {
            Token token;
            token.type = TokenType::Text;
            token.data = std::string_view(input_.data() + textStart, pos_ - textStart);
            return token;
        }
    }
    
    Token token;
    token.type = TokenType::EOFToken;
    return token;
}

}
