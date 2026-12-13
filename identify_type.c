#include "lexer.h"

char *res_key[] = {
    "const",
    "volatile",
    "extern",
    "auto",
    "register",
    "unsigned",
    "short",
    "long",
    "static",
    "signed",
    "double",
    "char",
    "int",
    "float",
    "struct",
    "union",
    "enum",
    "void",
    "typedef",
    NULL
};

char *non_key[] = {
    "goto",
    "return",
    "continue",
    "break",
    "while",
    "do",
    "if",
    "else",
    "for",
    "default",
    "sizeof",
    "switch",
    "case",
	NULL
};

char *open_braces[] = {"(", "{", "[", NULL};

char *close_braces[] = {")", "}", "]", NULL};

char *operators[] = {"/",".", "+", "*", "-", "%", "=", "<", ">", "~", "&", "|", "^", ",", NULL};

int check_cmd_type(char *input_str){
    int i=0;
    while(res_key[i]!=NULL){
        if(strcmp(res_key[i],input_str)==0)
            return RES_KEY;
        i++;
    }
    i=0;
    while(non_key[i]!=NULL){
        if(strcmp(non_key[i],input_str)==0)
            return NON_RES_KEY;
        i++;
    }
    i=0;
    while(input_str[i]!='\0'){
        if(i==0 && input_str[0]=='0' && input_str[1]=='b')
        {
            i=2;
            continue;
        }
        else if(i==0 && input_str[0]=='0' && (input_str[1]=='x' || input_str[1]=='X')){
            return CONSTANT;
            continue;
        }
        else if(isdigit(input_str[i])==0)
            return IDENTIFIER;
        i++;
    }
    return CONSTANT;
}

int check_operators(char ch){
    char str[2];
    str[0]=ch;
    str[1]='\0';

    int i=0;
    while(operators[i]!=NULL){
        if(strcmp(operators[i],str)==0)
            return OPERATOR;
        i++;
    }
    return IDENTIFIER;
}