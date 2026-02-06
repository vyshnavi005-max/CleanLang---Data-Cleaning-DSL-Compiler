/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    T_STRING = 258,                /* T_STRING  */
    T_NUMBER = 259,                /* T_NUMBER  */
    T_LOAD = 260,                  /* T_LOAD  */
    T_FILLNA = 261,                /* T_FILLNA  */
    T_DROP = 262,                  /* T_DROP  */
    T_SELECT = 263,                /* T_SELECT  */
    T_REPLACE = 264,               /* T_REPLACE  */
    T_SHOW = 265,                  /* T_SHOW  */
    T_SUMMARY = 266,               /* T_SUMMARY  */
    T_PRINT = 267,                 /* T_PRINT  */
    T_HEAD = 268,                  /* T_HEAD  */
    T_SAVE = 269,                  /* T_SAVE  */
    T_RENAME = 270,                /* T_RENAME  */
    T_TRIM = 271,                  /* T_TRIM  */
    T_TO_LOWERCASE = 272,          /* T_TO_LOWERCASE  */
    T_TO_UPPERCASE = 273,          /* T_TO_UPPERCASE  */
    T_FILTER = 274,                /* T_FILTER  */
    T_SORT = 275,                  /* T_SORT  */
    T_BY = 276,                    /* T_BY  */
    T_ASC = 277,                   /* T_ASC  */
    T_DESC = 278,                  /* T_DESC  */
    T_WITH = 279,                  /* T_WITH  */
    T_MEAN = 280,                  /* T_MEAN  */
    T_IN = 281,                    /* T_IN  */
    T_EQ = 282,                    /* T_EQ  */
    T_NEQ = 283,                   /* T_NEQ  */
    T_GT = 284,                    /* T_GT  */
    T_LT = 285,                    /* T_LT  */
    T_GTE = 286,                   /* T_GTE  */
    T_LTE = 287,                   /* T_LTE  */
    T_DROPNA = 288,                /* T_DROPNA  */
    T_DEDUPLICATE = 289,           /* T_DEDUPLICATE  */
    T_ON = 290,                    /* T_ON  */
    T_CHANGE_TYPE = 291,           /* T_CHANGE_TYPE  */
    T_TO = 292,                    /* T_TO  */
    T_SEMICOLON = 293,             /* T_SEMICOLON  */
    T_COMMA = 294                  /* T_COMMA  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 20 "parser.y"

    char* sval; // For strings
    int ival;   // For numbers
    struct {
        char** list;
        int count;
    } str_list; // For list of strings (e.g., in SELECT)

#line 112 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
