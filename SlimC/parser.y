%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int yylex(void);
void yyerror(const char *mensaje);
extern FILE *yyin;

/* ---------- Tabla de simbolos ---------- */

/* Clase de cada simbolo. */
enum { C_VAR, C_PARAM, C_FUNC, C_CONST, C_MACRO };

/* ambito = -1: global; otro valor: indice de la funcion propietaria.
   Una firma conserva los tipos en orden: "ii" significa (int, int). */
static struct {
    char nombre[64], firma[33];
    int ambito, tipo, funcion, clase;
} tabla[256];

static int n;                      /* simbolos registrados            */
static int actual = -1;            /* funcion que se esta analizando  */
static int sintacticos, semanticos;
int lexicos;                       /* lo incrementa lexer.l           */
static const char *contexto;       /* "if" / "while" dentro de una condicion */

static void error_sem(int linea, const char *formato, ...);
static int  declarar(const char *nombre, int tipo, int clase, int linea);
static int  resolver(const char *nombre, int funcion, int linea);
static int  llamar(const char *nombre, const char *args, int linea);
static void asignar(const char *nombre, int tipo, int linea);
static void compatible(const char *nombre, int destino, int origen, int linea);
static void agregar(char *lista, int tipo);
static void retorno(int tipo, int linea);
static int  operar(int a, char op, int b, int linea);
static void imprimir_tabla(void);
%}

%locations
%define parse.error verbose
%union { char nombre[64]; char lista[33]; int tipo; }

%token CABECERA "#include"  DEFINE "#define"
%token CONST "const"  INT "int"  DOUBLE "double"
%token RETURN "return"  MAIN "main"  PRINTF "printf"
%token IF "if"  ELSE "else"  WHILE "while"
%token TEXTO "cadena"  ENTERO "entero"  DECIMAL "decimal"
%token IGUAL "=="  DIFERENTE "!="
%token MENOR "<"  MENOR_IGUAL "<="  MAYOR ">"  MAYOR_IGUAL ">="
%token AND "&&"  OR "||"  NOT "!"
%token <nombre> ID "identificador"

%type <tipo> tipo literal expresion variable
%type <lista> argumentos argumentos_opt

/* de menor a mayor precedencia */
%left OR
%left AND
%left IGUAL DIFERENTE
%left MENOR MENOR_IGUAL MAYOR MAYOR_IGUAL
%left '+' '-'
%left '*' '/' '%'
%right NOT UMINUS

%%

/* ============ Programa ============ */

programa:
      preambulo funciones inicio_main bloque
    ;

/* #include, #define y const se pueden combinar en cualquier orden */
preambulo:
      /* vacio */
    | preambulo CABECERA
    | preambulo definicion
    | preambulo constante
    | preambulo error ';'
        { yyerrok; }
    ;

definicion:
      DEFINE ID literal
        { declarar($2, $3, C_MACRO, @2.first_line); }
    ;

constante:
      CONST tipo ID '=' literal ';'
        {
            declarar($3, $2, C_CONST, @3.first_line);
            compatible($3, $2, $5, @3.first_line);
        }
    ;

/* ============ Funciones ============ */

inicio_main:
      INT MAIN '(' ')'
        { actual = declarar("main", INT, C_FUNC, @2.first_line); }
    ;

funciones:
      /* vacio */
    | funciones funcion
    ;

funcion:
      cabecera '(' parametros_opt ')' bloque
        { actual = -1; }
    | cabecera '(' error ')' bloque
        { yyerrok; actual = -1; }
    ;

cabecera:
      tipo ID
        { actual = declarar($2, $1, C_FUNC, @2.first_line); }
    ;

parametros_opt:
      /* vacio */
    | parametros
    ;

parametros:
      parametro
    | parametros ',' parametro
    ;

parametro:
      tipo ID
        {
            declarar($2, $1, C_PARAM, @2.first_line);
            agregar(tabla[actual].firma, $1);
        }
    ;

variable:
      tipo ID
        { $$ = declarar($2, $1, C_VAR, @2.first_line); }
    ;

tipo:
      INT
        { $$ = INT; }
    | DOUBLE
        { $$ = DOUBLE; }
    ;

/* ============ Sentencias ============ */

bloque:
      '{' sentencias '}'
    | '{' sentencias error '}'
        { contexto = NULL; yyerrok; }
    ;

sentencias:
      /* vacio */
    | sentencias sentencia
    ;

sentencia:
      variable ';'
    | variable '=' expresion ';'
        { compatible(tabla[$1].nombre, tabla[$1].tipo, $3, @1.first_line); }
    | ID '=' expresion ';'
        { asignar($1, $3, @1.first_line); }
    | ID '(' argumentos_opt ')' ';'
        { llamar($1, $3, @1.first_line); }
    | PRINTF '(' TEXTO mas_argumentos ')' ';'
    | RETURN expresion ';'
        { retorno($2, @1.first_line); }
    | sentencia_if
    | WHILE cond_while bloque
    | error ';'
        { contexto = NULL; yyerrok; }
    ;

sentencia_if:
      IF cond_if bloque
    | IF cond_if bloque ELSE bloque
    | IF cond_if bloque ELSE sentencia_if
    ;

/* "contexto" le dice a resolver() que variable esta en una condicion */
cond_if:
      '(' { contexto = "if"; } expresion { contexto = NULL; } ')'
    | '(' error ')'
        { contexto = NULL; yyerrok; }
    | '(' error                  /* falta el ')': se sigue con el bloque */
        { contexto = NULL; yyerrok; }
    ;

cond_while:
      '(' { contexto = "while"; } expresion { contexto = NULL; } ')'
    | '(' error ')'
        { contexto = NULL; yyerrok; }
    | '(' error
        { contexto = NULL; yyerrok; }
    ;

argumentos_opt:
      /* vacio */
        { $$[0] = 0; }
    | argumentos
        { strcpy($$, $1); }
    ;

argumentos:
      expresion
        { $$[0] = 0; agregar($$, $1); }
    | argumentos ',' expresion
        { strcpy($$, $1); agregar($$, $3); }
    ;

mas_argumentos:
      /* vacio */
    | mas_argumentos ',' expresion
    ;

/* ============ Expresiones ============ */

literal:
      ENTERO
        { $$ = INT; }
    | DECIMAL
        { $$ = DOUBLE; }
    ;

/* El tipo 0 significa "invalido": evita repetir un error ya reportado.
   Relacionales y logicos dan int (0 o 1). */
expresion:
      literal
        { $$ = $1; }
    | ID
        { int i = resolver($1, 0, @1.first_line); $$ = i < 0 ? 0 : tabla[i].tipo; }
    | ID '(' argumentos_opt ')'
        { $$ = llamar($1, $3, @1.first_line); }
    | '(' expresion ')'
        { $$ = $2; }
    | '-' expresion %prec UMINUS
        { $$ = $2; }
    | expresion '+' expresion
        { $$ = operar($1, '+', $3, @2.first_line); }
    | expresion '-' expresion
        { $$ = operar($1, '-', $3, @2.first_line); }
    | expresion '*' expresion
        { $$ = operar($1, '*', $3, @2.first_line); }
    | expresion '/' expresion
        { $$ = operar($1, '/', $3, @2.first_line); }
    | expresion '%' expresion
        { $$ = operar($1, '%', $3, @2.first_line); }
    | expresion IGUAL expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion DIFERENTE expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion MENOR expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion MENOR_IGUAL expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion MAYOR expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion MAYOR_IGUAL expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion AND expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | expresion OR expresion
        { $$ = ($1 && $3) ? INT : 0; }
    | NOT expresion
        { $$ = $2 ? INT : 0; }
    ;

%%

/* ====================================================================
   Errores
   ==================================================================== */

/* Error semantico con formato tipo printf: error_sem(linea, "texto %s", dato). */
static void error_sem(int linea, const char *formato, ...)
{
    va_list ap;
    fprintf(stderr, "Error semántico en línea %d: ", linea);
    va_start(ap, formato);
    vfprintf(stderr, formato, ap);
    va_end(ap);
    fputs(".\n", stderr);
    ++semanticos;
}

/* Bison llama a yyerror en cada error sintactico. Su mensaje viene en ingles,
   asi que se traducen las frases fijas antes de mostrarlo. */
void yyerror(const char *mensaje)
{
    static const char *const pares[][2] = {
        { "syntax error, unexpected ", "token inesperado " },
        { "syntax error",              "error de sintaxis" },
        { ", expecting ",              ", se esperaba "    },
        { " or ",                      " o "               },
        { "end of file",               "fin de archivo"    },
    };
    const size_t np = sizeof pares / sizeof *pares;
    char salida[512];
    size_t k = 0;

    for (const char *p = mensaje; *p && k < sizeof salida - 40; ) {
        size_t i;
        for (i = 0; i < np; ++i) {
            size_t len = strlen(pares[i][0]);
            if (!strncmp(p, pares[i][0], len)) {
                size_t m = strlen(pares[i][1]);
                memcpy(salida + k, pares[i][1], m);
                k += m;
                p += len;
                break;
            }
        }
        if (i == np) salida[k++] = *p++;
    }
    salida[k] = 0;

    ++sintacticos;
    fprintf(stderr, "Error sintáctico en línea %d: %s.\n", yylloc.first_line, salida);
}

/* ====================================================================
   Tabla de simbolos y comprobaciones semanticas
   ==================================================================== */

static int declarar(const char *nombre, int tipo, int clase, int linea)
{
    int funcion = (clase == C_FUNC);
    for (int i = 0; i < n; ++i)
        if (tabla[i].ambito == actual && !strcmp(tabla[i].nombre, nombre)) {
            if (tabla[i].clase == C_MACRO)
                error_sem(linea, "macro '%s' ya definida", nombre);
            else
                error_sem(linea, "'%s' ya está declarado en este ámbito", nombre);
            if (!funcion) return i;
            /* Analizar el cuerpo duplicado sin alterar la primera firma. */
            nombre = "<funcion duplicada>";
            break;
        }
    if (n == 256) { fputs("Tabla de símbolos llena.\n", stderr); exit(2); }
    strcpy(tabla[n].nombre, nombre);
    tabla[n].tipo = tipo;
    tabla[n].funcion = funcion;
    tabla[n].clase = clase;
    tabla[n].ambito = actual;
    return n++;
}

static int resolver(const char *nombre, int funcion, int linea)
{
    for (int i = n - 1; i >= 0; --i)
        if ((tabla[i].ambito == actual || tabla[i].ambito == -1)
            && !strcmp(tabla[i].nombre, nombre)) {
            if (tabla[i].funcion == funcion) return i;
            error_sem(linea, "'%s' no se puede usar así (es dato o función, no ambos)", nombre);
            return -1;
        }
    const char *que = funcion ? "función" : "variable";
    if (contexto)
        error_sem(linea, "%s '%s' no declarada en condición '%s'", que, nombre, contexto);
    else
        error_sem(linea, "%s '%s' no declarada en el ámbito actual", que, nombre);
    return -1;
}

static void agregar(char *lista, int tipo)
{
    size_t pos = strlen(lista);
    if (pos == 32) { fputs("Máximo: 32 parámetros o argumentos.\n", stderr); exit(2); }
    lista[pos] = tipo == INT ? 'i' : tipo == DOUBLE ? 'd' : '?';
    lista[pos + 1] = 0;
}

/* Regla de aula: se admite int -> double, pero no double -> int implicito. */
static void compatible(const char *nombre, int destino, int origen, int linea)
{
    if (destino == INT && origen == DOUBLE)
        error_sem(linea, "tipo incompatible en la asignación a '%s' "
                         "(se esperaba 'int', se recibió 'double')", nombre);
}

/* Asignacion "nombre = ...": el destino debe existir y no ser constante ni macro. */
static void asignar(const char *nombre, int tipo, int linea)
{
    int i = resolver(nombre, 0, linea);
    if (i < 0) return;
    if (tabla[i].clase == C_CONST)
        error_sem(linea, "no se puede asignar un valor a la constante '%s'", nombre);
    else if (tabla[i].clase == C_MACRO)
        error_sem(linea, "no se puede asignar un valor a la macro '%s'", nombre);
    else
        compatible(nombre, tabla[i].tipo, tipo, linea);
}

static int llamar(const char *nombre, const char *args, int linea)
{
    int i = resolver(nombre, 1, linea);
    if (i < 0) return 0;
    const char *firma = tabla[i].firma;
    if (strlen(firma) != strlen(args)) {
        error_sem(linea, "la función '%s' espera %zu argumento(s), pero recibió %zu",
                  nombre, strlen(firma), strlen(args));
        return 0;
    }
    for (int k = 0; args[k]; ++k)
        if (args[k] == 'd' && firma[k] == 'i') {
            error_sem(linea, "tipo incompatible en argumento %d de '%s' "
                             "(se esperaba 'int', se recibió 'double')", k + 1, nombre);
            return 0;
        }
    return tabla[i].tipo;
}

static void retorno(int tipo, int linea)
{
    if (actual >= 0 && tabla[actual].tipo == INT && tipo == DOUBLE)
        error_sem(linea, "la función '%s' es de tipo int pero retorna un valor double",
                  tabla[actual].nombre);
}

static int operar(int a, char op, int b, int linea)
{
    int t = 0;
    if (a && b) {
        if (op == '%' && (a != INT || b != INT))
            error_sem(linea, "el operador '%%' requiere dos operandos enteros");
        else
            t = (a == DOUBLE || b == DOUBLE) ? DOUBLE : INT;
    }
    return t;
}

/* ====================================================================
   Salida final
   ==================================================================== */

/* Imprime s y lo rellena con espacios hasta "ancho" caracteres (cuenta UTF-8). */
static void columna(const char *s, int ancho)
{
    int largo = 0;
    for (const char *p = s; *p; ++p)
        if (((unsigned char)*p & 0xC0) != 0x80) ++largo;
    printf("%s%*s", s, ancho > largo ? ancho - largo : 0, "");
}

static void imprimir_tabla(void)
{
    static const char *const clases[] =
        { "variable", "parámetro", "función", "constante", "macro" };

    puts("\n=== TABLA DE SÍMBOLOS ===");
    columna("Nombre", 22);
    columna("Clase", 12);
    columna("Tipo", 8);
    columna("Ámbito", 16);
    puts("Aridad/Constante");
    for (int i = 0; i < 22 + 12 + 8 + 16 + 16; ++i) putchar('-');
    putchar('\n');

    for (int i = 0; i < n; ++i) {
        columna(tabla[i].nombre, 22);
        columna(clases[tabla[i].clase], 12);
        columna(tabla[i].tipo == DOUBLE ? "double" : "int", 8);
        columna(tabla[i].ambito < 0 ? "global" : tabla[tabla[i].ambito].nombre, 16);
        if (tabla[i].clase == C_FUNC)
            printf("aridad %zu\n", strlen(tabla[i].firma));
        else if (tabla[i].clase == C_CONST || tabla[i].clase == C_MACRO)
            puts("constante");
        else
            puts("-");
    }
}

int main(int argc, char **argv)
{
    if (argc != 2) { fprintf(stderr, "Uso: %s archivo.c\n", argv[0]); return 1; }
    yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 1; }

    int fallo = yyparse();
    fclose(yyin);

    int total = lexicos + sintacticos + semanticos;
    imprimir_tabla();
    puts("\n=== RESUMEN ===");
    printf("Errores léxicos:     %d\n", lexicos);
    printf("Errores sintácticos: %d\n", sintacticos);
    printf("Errores semánticos:  %d\n", semanticos);
    printf("Total de errores:    %d\n", total);
    puts(total || fallo ? "Resultado: REJECT" : "Resultado: ACCEPT");
    return total || fallo;
}
