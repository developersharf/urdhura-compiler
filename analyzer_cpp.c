#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer_cpp.h"

// Convert token type to string
const char* token_type_to_string(TokenType type) {
    switch(type) {
        case INT_LITERAL: return "INT_LITERAL";
        case KEYWORD: return "KEYWORD";
        case SEPARATOR: return "SEPARATOR";
        case OPERATOR: return "OPERATOR";
        case IDENTIFIER: return "IDENTIFIER";
        case STRING_LITERAL: return "STRING_LITERAL";
        case COMPARATOR: return "COMPARATOR";
        case END_OF_TOKENS: return "END_OF_TOKENS";
        case BEGINNING: return "BEGINNING";
        default: return "UNKNOWN";
    }
}

// Escape JSON string
void print_json_string(const char* str) {
    if(str == NULL) {
        printf("\"\"");
        return;
    }
    printf("\"");
    for(int i = 0; str[i] != '\0'; i++) {
        if(str[i] == '"') printf("\\\"");
        else if(str[i] == '\\') printf("\\\\");
        else if(str[i] == '\n') printf("\\n");
        else if(str[i] == '\t') printf("\\t");
        else printf("%c", str[i]);
    }
    printf("\"");
}

// Output tokens as JSON
void output_tokens_json(Token *tokens) {
    printf("{\"tokens\":[");
    int first = 1;
    int i = 0;
    while(tokens[i].type != END_OF_TOKENS) {
        if(!first) printf(",");
        first = 0;
        printf("{");
        printf("\"type\":\"%s\",", token_type_to_string(tokens[i].type));
        printf("\"value\":");
        print_json_string(tokens[i].value);
        printf(",\"line\":%zu", tokens[i].line_num);
        printf("}");
        i++;
    }
    printf("]}");
}

// Simple AST node structure for C/C++
typedef struct Node {
    char *value;
    TokenType type;
    struct Node *left;
    struct Node *right;
} Node;

Node *create_node(char *value, TokenType type) {
    Node *node = malloc(sizeof(Node));
    node->value = value ? strdup(value) : NULL;
    node->type = type;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Simple parser that creates a basic AST structure
Node *parse_cpp(Token *tokens) {
    Node *root = create_node("PROGRAM", BEGINNING);
    Node *current = root;
    int i = 0;
    
    while(tokens[i].type != END_OF_TOKENS) {
        // Create a simple linear structure for demonstration
        if(tokens[i].type == KEYWORD || tokens[i].type == IDENTIFIER) {
            Node *node = create_node(tokens[i].value, tokens[i].type);
            if(current->left == NULL) {
                current->left = node;
            } else {
                current->right = node;
            }
            current = node;
        } else if(tokens[i].type == SEPARATOR) {
            Node *node = create_node(tokens[i].value, tokens[i].type);
            if(current->left == NULL) {
                current->left = node;
            } else {
                current->right = node;
            }
        } else if(tokens[i].type == OPERATOR || tokens[i].type == COMPARATOR) {
            Node *node = create_node(tokens[i].value, tokens[i].type);
            if(current->left == NULL) {
                current->left = node;
            } else {
                current->right = node;
            }
        } else if(tokens[i].type == INT_LITERAL || tokens[i].type == STRING_LITERAL) {
            Node *node = create_node(tokens[i].value, tokens[i].type);
            if(current->left == NULL) {
                current->left = node;
            } else {
                current->right = node;
            }
        }
        i++;
    }
    
    return root;
}

// Output AST as JSON
void output_ast_json(Node *node, int depth) {
    if(node == NULL) {
        printf("null");
        return;
    }
    
    printf("{");
    printf("\"value\":");
    print_json_string(node->value);
    printf(",\"type\":\"%s\"", token_type_to_string(node->type));
    
    if(node->left != NULL || node->right != NULL) {
        printf(",\"children\":[");
        if(node->left != NULL) {
            output_ast_json(node->left, depth + 1);
        } else {
            printf("null");
        }
        printf(",");
        if(node->right != NULL) {
            output_ast_json(node->right, depth + 1);
        } else {
            printf("null");
        }
        printf("]");
    }
    printf("}");
}

int main(int argc, char *argv[]){
    if(argc != 2){
        fprintf(stderr, "Usage: %s <filename.c>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if(!file){
        fprintf(stderr, "ERROR: File not found\n");
        exit(1);
    }

    // Lexical Analysis
    Token *tokens = lexer_cpp(file);
    
    // Output tokens
    output_tokens_json(tokens);
    printf("\n");
    fflush(stdout);
    
    // Syntax Analysis (Parsing)
    Node *ast = parse_cpp(tokens);
    
    // Output AST separator and AST
    printf("---AST---\n");
    fflush(stdout);
    printf("{\"ast\":");
    output_ast_json(ast, 0);
    printf("}\n");
    fflush(stdout);
    
    return 0;
}
