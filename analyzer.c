#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexerf.h"
#include "parserf.h"

// Convert token type to string
const char* token_type_to_string(TokenType type) {
    switch(type) {
        case INT: return "INT";
        case KEYWORD: return "KEYWORD";
        case SEPARATOR: return "SEPARATOR";
        case OPERATOR: return "OPERATOR";
        case IDENTIFIER: return "IDENTIFIER";
        case STRING: return "STRING";
        case COMP: return "COMPARATOR";
        case END_OF_TOKENS: return "END_OF_TOKENS";
        case BEGINNING: return "BEGINNING";
        default: return "UNKNOWN";
    }
}

// Escape JSON string
void print_json_string(const char* str) {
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
        if(tokens[i].value != NULL) {
            print_json_string(tokens[i].value);
        } else {
            printf("\"\"");
        }
        printf(",\"line\":%zu", tokens[i].line_num);
        printf("}");
        i++;
    }
    printf("]}");
}

// Output AST as JSON
void output_ast_json(Node *node, int depth) {
    if(node == NULL) {
        printf("null");
        return;
    }
    
    printf("{");
    printf("\"value\":");
    if(node->value != NULL) {
        print_json_string(node->value);
    } else {
        printf("\"null\"");
    }
    printf(",\"type\":\"%s\"", token_type_to_string((TokenType)node->type));
    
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
        fprintf(stderr, "Usage: %s <filename.unn>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if(!file){
        fprintf(stderr, "ERROR: File not found\n");
        exit(1);
    }

    // Lexical Analysis
    Token *tokens = lexer(file);
    
    // Output tokens
    output_tokens_json(tokens);
    printf("\n");
    fflush(stdout);
    
    // Syntax Analysis (Parsing)
    Node *ast = parser(tokens);
    
    // Output AST separator and AST
    printf("---AST---\n");
    fflush(stdout);
    printf("{\"ast\":");
    output_ast_json(ast, 0);
    printf("}\n");
    fflush(stdout);
    
    return 0;
}
