#ifndef LEXER_CPP_H_
#define LEXER_CPP_H_

typedef enum {
  BEGINNING,
  INT_LITERAL,
  KEYWORD,
  SEPARATOR,
  OPERATOR,
  IDENTIFIER,
  STRING_LITERAL,
  COMPARATOR,
  END_OF_TOKENS,
} TokenType;

typedef struct {
  TokenType type;
  char *value;
  size_t line_num;
} Token;

Token *lexer_cpp(FILE *file);

#endif
