#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

enum ret_val{
    RES_KEY,
    NON_RES_KEY,
    OPEN_BRACE,
    CLOSE_BRACE,
    OPERATOR,
    CONSTANT,
    IDENTIFIER
};

#define SUCCESS 0
#define FAILURE 1

int check_operators(char ch);
int check_cmd_type(char *input_str);
int check_constant_err(char *str);

#define RED       "\033[1;31m"
#define GREEN     "\033[32m"
#define YELLOW    "\033[33m"
#define BLUE      "\033[1;34m"
#define MAGENTA   "\033[35m"
#define CYAN      "\033[36m"
#define PURPLE    "\033[1;35m"
#define OK        "\033[1;32m"
#define RESET     "\033[0m"