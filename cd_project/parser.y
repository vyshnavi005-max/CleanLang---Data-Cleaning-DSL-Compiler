// d:\cd_project\parser.y
/* parser.y: Parser for the CleanLang DSL */

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "codegen.h" // Declare code generation functions (DEFINED in compiler.c)

// External variables and functions from the lexer
extern int yylex();
extern int yylineno;
extern char* yytext;

void yyerror(const char *s);
%}

/* Define the types of values tokens can hold */
%union {
    char* sval; // For strings
    int ival;   // For numbers
    struct {
        char** list;
        int count;
    } str_list; // For list of strings (e.g., in SELECT)
}

/* Define tokens and their associated types */
%token <sval> T_STRING
%token <ival> T_NUMBER
%token T_LOAD T_FILLNA T_DROP T_SELECT T_REPLACE T_SHOW T_SUMMARY T_PRINT T_HEAD T_SAVE T_RENAME T_TRIM T_TO_LOWERCASE T_TO_UPPERCASE T_FILTER T_SORT T_BY T_ASC T_DESC
%token T_WITH T_MEAN T_IN 
%token T_EQ T_NEQ T_GT T_LT T_GTE T_LTE
%token T_DROPNA T_DEDUPLICATE T_ON T_CHANGE_TYPE T_TO
%token T_SEMICOLON T_COMMA

/* Define the type for non-terminals that will hold values */
%type <str_list> column_list

%%


/* Grammar Rules */

program:
    statements
    ;

statements:
    /* can be empty */
    | statements statement
    ;

statement:
    load_stmt
    | fillna_stmt
    | drop_stmt
    | select_stmt
    | trim_stmt
    | case_stmt
    | filter_stmt
    | sort_stmt
    | save_stmt
    | rename_stmt
    | dropna_stmt
    | deduplicate_stmt
    | change_type_stmt
    | replace_stmt
    | show_stmt
    | print_stmt
    ;

load_stmt:
    T_LOAD T_STRING T_SEMICOLON { generate_load($2); free($2); }
    ;

fillna_stmt:
    T_FILLNA T_STRING T_WITH T_MEAN T_SEMICOLON { generate_fillna_mean($2); free($2); }
    | T_FILLNA T_STRING T_WITH T_STRING T_SEMICOLON { generate_fillna_string($2, $4); free($2); free($4); }
    ;

drop_stmt:
    T_DROP T_STRING T_SEMICOLON { generate_drop($2); free($2); }
    ;

save_stmt:
    T_SAVE T_STRING T_SEMICOLON { generate_save($2); free($2); }
    ;

rename_stmt:
    T_RENAME T_STRING T_TO T_STRING T_SEMICOLON { generate_rename($2, $4); free($2); free($4); }
    ;

trim_stmt:
    T_TRIM T_STRING T_SEMICOLON { generate_trim($2); free($2); }
    ;

case_stmt:
    T_TO_LOWERCASE T_STRING T_SEMICOLON { generate_case_change($2, 0); free($2); }
    | T_TO_UPPERCASE T_STRING T_SEMICOLON { generate_case_change($2, 1); free($2); }
    ;

filter_stmt:
    T_FILTER T_STRING T_EQ T_STRING T_SEMICOLON { generate_filter_string($2, "==", $4); free($2); free($4); }
    | T_FILTER T_STRING T_NEQ T_STRING T_SEMICOLON { generate_filter_string($2, "!=", $4); free($2); free($4); }
    | T_FILTER T_STRING T_GT T_NUMBER T_SEMICOLON { generate_filter_numeric($2, ">", $4); free($2); }
    | T_FILTER T_STRING T_LT T_NUMBER T_SEMICOLON { generate_filter_numeric($2, "<", $4); free($2); }
    | T_FILTER T_STRING T_GTE T_NUMBER T_SEMICOLON { generate_filter_numeric($2, ">=", $4); free($2); }
    | T_FILTER T_STRING T_LTE T_NUMBER T_SEMICOLON { generate_filter_numeric($2, "<=", $4); free($2); }
    ;

sort_stmt:
    T_SORT T_BY T_STRING T_ASC T_SEMICOLON { generate_sort($3, 1); free($3); }
    | T_SORT T_BY T_STRING T_DESC T_SEMICOLON { generate_sort($3, 0); free($3); }
    ;

dropna_stmt:
    T_DROPNA T_SEMICOLON { generate_dropna(NULL); }
    | T_DROPNA T_IN T_STRING T_SEMICOLON { generate_dropna($3); free($3); }
    ;

deduplicate_stmt:
    T_DEDUPLICATE T_SEMICOLON { generate_deduplicate(NULL, 0); }
    | T_DEDUPLICATE T_ON column_list T_SEMICOLON { generate_deduplicate($3.list, $3.count); }
    ;

change_type_stmt:
    T_CHANGE_TYPE T_STRING T_TO T_STRING T_SEMICOLON { generate_change_type($2, $4); free($2); free($4); }
    ;

select_stmt:
    T_SELECT column_list T_SEMICOLON { generate_select($2.list, $2.count); }
    ;

column_list:
      T_STRING                                                  {
                                                                    $$.list = malloc(sizeof(char*));
                                                                    $$.list[0] = $1;
                                                                    $$.count = 1;
                                                                }
    | column_list T_COMMA T_STRING                              {
                                                                    $1.count++;
                                                                    $1.list = realloc($1.list, sizeof(char*) * $1.count);
                                                                    $1.list[$1.count - 1] = $3;
                                                                    $$ = $1; // Pass the updated struct up
                                                                }
    ;

replace_stmt:
    T_REPLACE T_STRING T_WITH T_STRING T_IN T_STRING T_SEMICOLON { generate_replace($2, $4, $6); free($2); free($4); free($6); }
    ;

show_stmt:
    T_SHOW T_SUMMARY T_SEMICOLON { generate_show_summary(); }
    ;

print_stmt:
    T_PRINT T_HEAD T_NUMBER T_SEMICOLON { generate_print_head($3); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error on line %d near '%s': %s\n", yylineno, yytext, s);
}
