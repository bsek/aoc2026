%option noyywrap
%option yylineno

%{
#include <stdlib.h>
#include "parser.tab.h"

static int line_has_content = 0;
%}

%%

[ \t\r]+       ; 

\n             {
                    line_has_content = 0;
                    return EOL;
                }

"acc"          {
                    line_has_content = 1;
                    return ACC;
                }

"if"           {
                    line_has_content = 1;
                    return IF;
                }

-?[0-9]+       {
                    line_has_content = 1;
                    yylval.number = strtol(yytext, NULL, 10);
                    return NUMBER;
                }

"="            { line_has_content = 1; return '='; }
"+"            { line_has_content = 1; return '+'; }
"-"            { line_has_content = 1; return '-'; }
"<"            { line_has_content = 1; return '<'; }
">"            { line_has_content = 1; return '>'; }

.              {
                    fprintf(stderr,
                            "Unexpected character '%s' on line %d\n",
                            yytext, yylineno);
                    exit(EXIT_FAILURE);
                }

<<EOF>>        {
                    if (line_has_content) {
                        line_has_content = 0;
                        return EOL;
                    }
                    return 0;
                }

%%
