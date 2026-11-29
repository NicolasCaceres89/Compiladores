%option noyywrap noinput nounput yylineno
%{
#include <stdio.h>
#include <string.h>
#include "parser.tab.h"

extern int lexicos;              /* contador de errores lexicos (definido en parser.y) */
static int linea_comentario;     /* linea donde abrio el ultimo comentario multilinea */

#define YY_USER_ACTION yylloc.first_line = yylineno;

static void error_lexico(int linea, const char *formato, const char *dato)
{
    fprintf(stderr, "Error léxico en línea %d: ", linea);
    fprintf(stderr, formato, dato);
    fputs(".\n", stderr);
    ++lexicos;
}
%}

%x COMMENT

ID      [a-zA-Z_][a-zA-Z_0-9]*
LIB     [a-zA-Z_0-9/]+
D       [0-9]
EXP     [eE][+-]?{D}+
REAL    ({D}+"."{D}*|"."{D}+)({EXP})?|{D}+{EXP}

%%
"#include"[ \t]*"<"{LIB}".h>"   return CABECERA;
"#define"                       return DEFINE;
"int"                           return INT;
"double"                        return DOUBLE;
"const"                         return CONST;
"return"                        return RETURN;
"main"                          return MAIN;
"printf"                        return PRINTF;
"if"                            return IF;
"else"                          return ELSE;
"while"                         return WHILE;
{REAL}                          return DECIMAL;
{D}+                            return ENTERO;
{D}+{ID}                        {
                                    error_lexico(yylineno, "número mal formado '%s'", yytext);
                                    return ENTERO;
                                }
"=="                            return IGUAL;
"!="                            return DIFERENTE;
"<"                             return MENOR;
"<="                            return MENOR_IGUAL;
">"                             return MAYOR;
">="                            return MAYOR_IGUAL;
"&&"                            return AND;
"||"                            return OR;
"!"                             return NOT;

{ID}                            {
                                    if ((size_t)yyleng >= sizeof yylval.nombre) {
                                        error_lexico(yylineno,
                                            "identificador '%s' demasiado largo (máximo 63 caracteres)",
                                            yytext);
                                        strncpy(yylval.nombre, yytext, sizeof yylval.nombre - 1);
                                        yylval.nombre[sizeof yylval.nombre - 1] = 0;
                                    } else
                                        strcpy(yylval.nombre, yytext);
                                    return ID;
                                }

\"([^\"\\\n]|\\.)*\"            return TEXTO;
\"([^\"\\\n]|\\.)*              {
                                    error_lexico(yylineno, "cadena sin cerrar %s", yytext);
                                    return TEXTO;
                                }

[ \t\r\n]+                      ;

"/*"                            { linea_comentario = yylineno; BEGIN(COMMENT); }
<COMMENT>"*/"                   BEGIN(INITIAL);
<COMMENT>\n                     ;
<COMMENT>.                      ;
<COMMENT><<EOF>>                {
                                    error_lexico(linea_comentario, "comentario '/*' sin cerrar%s", "");
                                    BEGIN(INITIAL);
                                    yyterminate();
                                }

"//"[^\n]*                      ;

[-+*/%=(){};,]                  return (unsigned char)yytext[0];

[\x80-\xFF]+                    error_lexico(yylineno, "carácter no reconocido '%s'", yytext);
.                               error_lexico(yylineno, "carácter no reconocido '%s'", yytext);
%%
