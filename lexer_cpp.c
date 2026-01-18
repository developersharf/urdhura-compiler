#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

size_t line_number = 0;

// C/C++ keywords
const char* c_keywords[] = {
  "int", "char", "float", "double", "void",
  "if", "else", "while", "for", "do", "switch", "case", "break", "continue",
  "return", "include", "define", "main",
  "printf", "scanf", "malloc", "free",
  "struct", "typedef", "enum", "union",
  "const", "static", "extern", "volatile",
  "sizeof", "NULL"
};

int is_c_keyword(const char* word) {
  int num_keywords = sizeof(c_keywords) / sizeof(c_keywords[0]);
  for(int i = 0; i < num_keywords; i++) {
    if(strcmp(word, c_keywords[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

Token *generate_number(char *current, int *current_index) {
  Token *token = malloc(sizeof(Token));
  token->line_num = line_number;
  token->type = INT_LITERAL;
  char *value = malloc(sizeof(char) * 32);
  int value_index = 0;
  
  // Handle integers and floats
  while((isdigit(current[*current_index]) || current[*current_index] == '.') && 
        current[*current_index] != '\0') {
    value[value_index] = current[*current_index];
    value_index++;
    (*current_index)++;
  }
  value[value_index] = '\0';
  token->value = value;
  return token;
}

Token *generate_keyword_or_identifier(char *current, int *current_index) {
  Token *token = malloc(sizeof(Token));
  token->line_num = line_number;
  char *word = malloc(sizeof(char) * 64);
  int word_index = 0;
  
  while((isalnum(current[*current_index]) || current[*current_index] == '_') && 
        current[*current_index] != '\0') {
    word[word_index] = current[*current_index];
    word_index++;
    (*current_index)++;
  }
  word[word_index] = '\0';
  
  if(is_c_keyword(word)) {
    token->type = KEYWORD;
    // Convert to uppercase for consistency
    for(int i = 0; word[i]; i++) {
      word[i] = toupper(word[i]);
    }
    token->value = word;
  } else {
    token->type = IDENTIFIER;
    token->value = word;
  }
  return token;
}

Token *generate_string_token(char *current, int *current_index) {
  Token *token = malloc(sizeof(Token));
  token->line_num = line_number;
  token->type = STRING_LITERAL;
  char *value = malloc(sizeof(char) * 512);
  int value_index = 0;
  (*current_index)++; // Skip opening quote
  
  while(current[*current_index] != '\0' && current[*current_index] != '"') {
    if(current[*current_index] == '\\' && current[*current_index + 1] != '\0') {
      value[value_index] = current[*current_index];
      value_index++;
      (*current_index)++;
      value[value_index] = current[*current_index];
      value_index++;
      (*current_index)++;
    } else {
      value[value_index] = current[*current_index];
      value_index++;
      (*current_index)++;
    }
    if(value_index >= 510) break; // Prevent buffer overflow
  }
  value[value_index] = '\0';
  token->value = value;
  return token;
}

Token *generate_operator(char *current, int *current_index) {
  Token *token = malloc(sizeof(Token));
  token->line_num = line_number;
  token->type = OPERATOR;
  
  char op = current[*current_index];
  char next = current[*current_index + 1];
  
  // Handle multi-character operators
  if(op == '=' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "==");
    (*current_index) += 2;
  } else if(op == '!' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "!=");
    (*current_index) += 2;
  } else if(op == '<' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "<=");
    (*current_index) += 2;
  } else if(op == '>' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, ">=");
    (*current_index) += 2;
  } else if(op == '&' && next == '&') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "&&");
    (*current_index) += 2;
  } else if(op == '|' && next == '|') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "||");
    (*current_index) += 2;
  } else if(op == '+' && next == '+') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "++");
    (*current_index) += 2;
  } else if(op == '-' && next == '-') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "--");
    (*current_index) += 2;
  } else if(op == '+' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "+=");
    (*current_index) += 2;
  } else if(op == '-' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "-=");
    (*current_index) += 2;
  } else {
    token->value = malloc(sizeof(char) * 2);
    token->value[0] = op;
    token->value[1] = '\0';
    (*current_index)++;
  }
  
  return token;
}

Token *generate_comparator(char *current, int *current_index) {
  Token *token = malloc(sizeof(Token));
  token->line_num = line_number;
  token->type = COMPARATOR;
  
  char op = current[*current_index];
  char next = current[*current_index + 1];
  
  if(op == '=' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "==");
    (*current_index) += 2;
  } else if(op == '!' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "!=");
    (*current_index) += 2;
  } else if(op == '<' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, "<=");
    (*current_index) += 2;
  } else if(op == '>' && next == '=') {
    token->value = malloc(sizeof(char) * 3);
    strcpy(token->value, ">=");
    (*current_index) += 2;
  } else if(op == '<') {
    token->value = malloc(sizeof(char) * 2);
    strcpy(token->value, "<");
    (*current_index)++;
  } else if(op == '>') {
    token->value = malloc(sizeof(char) * 2);
    strcpy(token->value, ">");
    (*current_index)++;
  }
  
  return token;
}

Token *lexer_cpp(FILE *file) {
  int length;
  char *current = 0;

  fseek(file, 0, SEEK_END);
  length = ftell(file);
  fseek(file, 0, SEEK_SET);

  current = malloc(sizeof(char) * (length + 1));
  fread(current, 1, length, file);
  fclose(file);

  current[length] = '\0';
  int current_index = 0;
  line_number = 1;

  Token *tokens = malloc(sizeof(Token) * 5000); // Increased size
  size_t tokens_index = 0;
  Token *token = NULL;

  while(current_index < length && current[current_index] != '\0') {
    // Skip whitespace
    if(isspace(current[current_index])) {
      if(current[current_index] == '\n') {
        line_number++;
      }
      current_index++;
      continue;
    }
    
    // Skip single-line comments
    if(current_index + 1 < length && current[current_index] == '/' && current[current_index + 1] == '/') {
      while(current_index < length && current[current_index] != '\n' && current[current_index] != '\0') {
        current_index++;
      }
      continue;
    }
    
    // Skip multi-line comments
    if(current_index + 1 < length && current[current_index] == '/' && current[current_index + 1] == '*') {
      current_index += 2;
      while(current_index < length && current[current_index] != '\0') {
        if(current_index + 1 < length && current[current_index] == '*' && current[current_index + 1] == '/') {
          current_index += 2;
          break;
        }
        if(current[current_index] == '\n') {
          line_number++;
        }
        current_index++;
      }
      continue;
    }
    
    // Handle strings
    if(current[current_index] == '"') {
      token = generate_string_token(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      if(current_index < length && current[current_index] == '"') {
        current_index++; // Skip closing quote
      }
      continue;
    }
    
    // Handle numbers
    if(isdigit(current[current_index])) {
      token = generate_number(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      continue;
    }
    
    // Handle identifiers and keywords
    if(isalpha(current[current_index]) || current[current_index] == '_') {
      token = generate_keyword_or_identifier(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      continue;
    }
    
    // Handle comparison operators (check before assignment operator)
    if(current_index + 1 < length && 
       ((current[current_index] == '=' && current[current_index + 1] == '=') ||
        (current[current_index] == '!' && current[current_index + 1] == '=') ||
        (current[current_index] == '<' && current[current_index + 1] == '=') ||
        (current[current_index] == '>' && current[current_index + 1] == '=') ||
        (current[current_index] == '<') ||
        (current[current_index] == '>'))) {
      token = generate_comparator(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      continue;
    }
    
    // Handle assignment operator (=)
    if(current[current_index] == '=') {
      token = generate_operator(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      continue;
    }
    
    // Handle other operators
    if(strchr("+-*/%&|^~", current[current_index])) {
      token = generate_operator(current, &current_index);
      if(token && tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      continue;
    }
    
    // Handle separators
    if(strchr("(){}[];,.", current[current_index])) {
      token = malloc(sizeof(Token));
      token->line_num = line_number;
      token->type = SEPARATOR;
      token->value = malloc(sizeof(char) * 2);
      token->value[0] = current[current_index];
      token->value[1] = '\0';
      if(tokens_index < 4999) {
        tokens[tokens_index++] = *token;
      }
      current_index++;
      continue;
    }
    
    // Unknown character - skip it
    current_index++;
  }
  
  // Add end marker
  tokens[tokens_index].type = END_OF_TOKENS;
  tokens[tokens_index].value = NULL;
  
  return tokens;
}
