/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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

#line 111 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_CABECERA = 3,                   /* "#include"  */
  YYSYMBOL_DEFINE = 4,                     /* "#define"  */
  YYSYMBOL_CONST = 5,                      /* "const"  */
  YYSYMBOL_INT = 6,                        /* "int"  */
  YYSYMBOL_DOUBLE = 7,                     /* "double"  */
  YYSYMBOL_RETURN = 8,                     /* "return"  */
  YYSYMBOL_MAIN = 9,                       /* "main"  */
  YYSYMBOL_PRINTF = 10,                    /* "printf"  */
  YYSYMBOL_IF = 11,                        /* "if"  */
  YYSYMBOL_ELSE = 12,                      /* "else"  */
  YYSYMBOL_WHILE = 13,                     /* "while"  */
  YYSYMBOL_TEXTO = 14,                     /* "cadena"  */
  YYSYMBOL_ENTERO = 15,                    /* "entero"  */
  YYSYMBOL_DECIMAL = 16,                   /* "decimal"  */
  YYSYMBOL_IGUAL = 17,                     /* "=="  */
  YYSYMBOL_DIFERENTE = 18,                 /* "!="  */
  YYSYMBOL_MENOR = 19,                     /* "<"  */
  YYSYMBOL_MENOR_IGUAL = 20,               /* "<="  */
  YYSYMBOL_MAYOR = 21,                     /* ">"  */
  YYSYMBOL_MAYOR_IGUAL = 22,               /* ">="  */
  YYSYMBOL_AND = 23,                       /* "&&"  */
  YYSYMBOL_OR = 24,                        /* "||"  */
  YYSYMBOL_NOT = 25,                       /* "!"  */
  YYSYMBOL_ID = 26,                        /* "identificador"  */
  YYSYMBOL_27_ = 27,                       /* '+'  */
  YYSYMBOL_28_ = 28,                       /* '-'  */
  YYSYMBOL_29_ = 29,                       /* '*'  */
  YYSYMBOL_30_ = 30,                       /* '/'  */
  YYSYMBOL_31_ = 31,                       /* '%'  */
  YYSYMBOL_UMINUS = 32,                    /* UMINUS  */
  YYSYMBOL_33_ = 33,                       /* ';'  */
  YYSYMBOL_34_ = 34,                       /* '='  */
  YYSYMBOL_35_ = 35,                       /* '('  */
  YYSYMBOL_36_ = 36,                       /* ')'  */
  YYSYMBOL_37_ = 37,                       /* ','  */
  YYSYMBOL_38_ = 38,                       /* '{'  */
  YYSYMBOL_39_ = 39,                       /* '}'  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_programa = 41,                  /* programa  */
  YYSYMBOL_preambulo = 42,                 /* preambulo  */
  YYSYMBOL_definicion = 43,                /* definicion  */
  YYSYMBOL_constante = 44,                 /* constante  */
  YYSYMBOL_inicio_main = 45,               /* inicio_main  */
  YYSYMBOL_funciones = 46,                 /* funciones  */
  YYSYMBOL_funcion = 47,                   /* funcion  */
  YYSYMBOL_cabecera = 48,                  /* cabecera  */
  YYSYMBOL_parametros_opt = 49,            /* parametros_opt  */
  YYSYMBOL_parametros = 50,                /* parametros  */
  YYSYMBOL_parametro = 51,                 /* parametro  */
  YYSYMBOL_variable = 52,                  /* variable  */
  YYSYMBOL_tipo = 53,                      /* tipo  */
  YYSYMBOL_bloque = 54,                    /* bloque  */
  YYSYMBOL_sentencias = 55,                /* sentencias  */
  YYSYMBOL_sentencia = 56,                 /* sentencia  */
  YYSYMBOL_sentencia_if = 57,              /* sentencia_if  */
  YYSYMBOL_cond_if = 58,                   /* cond_if  */
  YYSYMBOL_59_1 = 59,                      /* $@1  */
  YYSYMBOL_60_2 = 60,                      /* $@2  */
  YYSYMBOL_cond_while = 61,                /* cond_while  */
  YYSYMBOL_62_3 = 62,                      /* $@3  */
  YYSYMBOL_63_4 = 63,                      /* $@4  */
  YYSYMBOL_argumentos_opt = 64,            /* argumentos_opt  */
  YYSYMBOL_argumentos = 65,                /* argumentos  */
  YYSYMBOL_mas_argumentos = 66,            /* mas_argumentos  */
  YYSYMBOL_literal = 67,                   /* literal  */
  YYSYMBOL_expresion = 68                  /* expresion  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   246

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  29
/* YYNRULES -- Number of rules.  */
#define YYNRULES  76
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  145

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   282


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,    31,     2,     2,
      35,    36,    29,    27,    37,    28,     2,    30,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    33,
       2,    34,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    38,     2,    39,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    32
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    72,    72,    76,    78,    79,    80,    81,    86,    91,
     101,   105,   107,   111,   113,   118,   122,   124,   128,   129,
     133,   141,   146,   148,   155,   156,   160,   162,   166,   167,
     169,   171,   173,   174,   176,   177,   178,   183,   184,   185,
     190,   190,   190,   191,   193,   198,   198,   198,   199,   201,
     207,   208,   213,   215,   219,   221,   227,   229,   236,   238,
     240,   242,   244,   246,   248,   250,   252,   254,   256,   258,
     260,   262,   264,   266,   268,   270,   272
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "\"#include\"",
  "\"#define\"", "\"const\"", "\"int\"", "\"double\"", "\"return\"",
  "\"main\"", "\"printf\"", "\"if\"", "\"else\"", "\"while\"",
  "\"cadena\"", "\"entero\"", "\"decimal\"", "\"==\"", "\"!=\"", "\"<\"",
  "\"<=\"", "\">\"", "\">=\"", "\"&&\"", "\"||\"", "\"!\"",
  "\"identificador\"", "'+'", "'-'", "'*'", "'/'", "'%'", "UMINUS", "';'",
  "'='", "'('", "')'", "','", "'{'", "'}'", "$accept", "programa",
  "preambulo", "definicion", "constante", "inicio_main", "funciones",
  "funcion", "cabecera", "parametros_opt", "parametros", "parametro",
  "variable", "tipo", "bloque", "sentencias", "sentencia", "sentencia_if",
  "cond_if", "$@1", "$@2", "cond_while", "$@3", "$@4", "argumentos_opt",
  "argumentos", "mas_argumentos", "literal", "expresion", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-51)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-46)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -51,     6,   239,   -51,   -11,   -51,    -1,     4,   -51,   -51,
      47,   -51,    45,   -51,   -51,     1,    28,    17,   -51,    23,
      13,   -51,   -51,   -51,    31,    33,   -51,   -51,     2,   -51,
      45,    52,    56,    58,    62,    46,   -51,    66,    69,   -51,
     -18,    -2,    70,    72,    73,    36,   -51,    40,    78,   -51,
     -51,    17,    17,     4,   -51,   -51,   -51,   -51,    -2,    74,
      -2,    -2,   -51,   114,   105,    71,    17,    75,    17,    -2,
      -2,   -51,    -2,   -51,   -51,   -51,   -51,   -51,    -2,   -51,
      94,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,
      -2,    -2,    -2,    -2,   -51,   -51,    84,    -2,   115,    90,
      -2,   -51,   131,    92,   102,   165,   148,    93,   -51,   208,
     208,    50,    50,    50,    50,   195,   180,     5,     5,   -51,
     -51,   -51,    48,   -51,   165,    -6,   -51,   165,   -51,   107,
      -2,   -51,   -51,   113,    -2,   120,   -51,   -51,   121,   -51,
     165,   -51,   165,   -51,   -51
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,     0,     4,     0,     0,     5,     6,
       0,     7,     0,    22,    23,     0,    22,     0,    12,     0,
       0,    56,    57,     8,     0,     0,    26,     2,     0,    15,
       0,     0,     0,     0,     0,    17,    18,     0,     0,    10,
       0,     0,     0,     0,     0,     0,    24,     0,     0,    27,
      34,     0,     0,     0,    20,     9,    36,    25,     0,    59,
       0,     0,    58,     0,     0,     0,     0,     0,     0,     0,
      50,    28,     0,    21,    14,    13,    19,    76,    50,    62,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    54,    44,     0,    37,    49,
       0,    35,     0,     0,    51,    52,     0,     0,    61,    68,
      69,    70,    71,    72,    73,    74,    75,    63,    64,    65,
      66,    67,     0,    43,    41,     0,    48,    46,    30,     0,
       0,    29,    60,     0,     0,     0,    38,    39,     0,    31,
      53,    32,    55,    42,    47
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -51,   -51,   -51,   -51,   -51,   -51,   -51,   -51,   -51,   -51,
     -51,   110,   -51,    -3,   -50,   -51,   -51,    49,   -51,   -51,
     -51,   -51,   -51,   -51,    95,   -51,   -51,     0,   -41
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     8,     9,    17,    10,    18,    19,    34,
      35,    36,    47,    37,    27,    32,    49,    50,    66,    97,
     135,    68,   100,   138,   103,   104,   122,    62,   105
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      63,    74,    75,    33,    15,    43,     3,    20,    13,    14,
      13,    14,    23,    21,    22,    56,    98,    77,   101,    79,
      80,    57,    11,    58,    59,    12,    60,    24,   102,    48,
      38,   106,    26,    61,    91,    92,    93,    25,   -16,    29,
     109,   110,   111,   112,   113,   114,   115,   116,   117,   118,
     119,   120,   121,    16,    14,    26,   124,    40,    28,   127,
      21,    22,    13,    14,    41,    30,    42,    43,    31,    44,
      69,    70,    96,    71,    72,   136,    99,    89,    90,    91,
      92,    93,    45,    53,   133,   134,   -40,   -40,    39,   140,
     -45,   -45,    54,   142,    51,    46,   -40,   -40,    52,   -40,
     -45,   -45,    55,   -45,    73,    64,   -40,    65,    67,    78,
     -45,    81,    82,    83,    84,    85,    86,    87,    88,    95,
     123,    89,    90,    91,    92,    93,   126,   125,   129,   132,
     108,    81,    82,    83,    84,    85,    86,    87,    88,   130,
     139,    89,    90,    91,    92,    93,   141,    94,    81,    82,
      83,    84,    85,    86,    87,    88,   143,   144,    89,    90,
      91,    92,    93,    76,   128,    81,    82,    83,    84,    85,
      86,    87,    88,   107,   137,    89,    90,    91,    92,    93,
       0,   131,    81,    82,    83,    84,    85,    86,    87,    88,
       0,     0,    89,    90,    91,    92,    93,    81,    82,    83,
      84,    85,    86,    87,     0,     0,     0,    89,    90,    91,
      92,    93,    81,    82,    83,    84,    85,    86,     0,     0,
       0,     0,    89,    90,    91,    92,    93,    83,    84,    85,
      86,     0,     0,     0,     0,    89,    90,    91,    92,    93,
       4,     0,     5,     6,     7,   -11,   -11
};

static const yytype_int16 yycheck[] =
{
      41,    51,    52,     1,     7,    11,     0,    10,     6,     7,
       6,     7,    12,    15,    16,    33,    66,    58,    68,    60,
      61,    39,    33,    25,    26,    26,    28,    26,    69,    32,
      30,    72,    38,    35,    29,    30,    31,     9,    36,    26,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,     6,     7,    38,    97,     1,    35,   100,
      15,    16,     6,     7,     8,    34,    10,    11,    35,    13,
      34,    35,     1,    33,    34,   125,     1,    27,    28,    29,
      30,    31,    26,    37,    36,    37,    15,    16,    36,   130,
      15,    16,    26,   134,    36,    39,    25,    26,    36,    28,
      25,    26,    33,    28,    26,    35,    35,    35,    35,    35,
      35,    17,    18,    19,    20,    21,    22,    23,    24,    14,
      36,    27,    28,    29,    30,    31,    36,    12,    36,    36,
      36,    17,    18,    19,    20,    21,    22,    23,    24,    37,
      33,    27,    28,    29,    30,    31,    33,    33,    17,    18,
      19,    20,    21,    22,    23,    24,    36,    36,    27,    28,
      29,    30,    31,    53,    33,    17,    18,    19,    20,    21,
      22,    23,    24,    78,   125,    27,    28,    29,    30,    31,
      -1,    33,    17,    18,    19,    20,    21,    22,    23,    24,
      -1,    -1,    27,    28,    29,    30,    31,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      30,    31,    17,    18,    19,    20,    21,    22,    -1,    -1,
      -1,    -1,    27,    28,    29,    30,    31,    19,    20,    21,
      22,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
       1,    -1,     3,     4,     5,     6,     7
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    41,    42,     0,     1,     3,     4,     5,    43,    44,
      46,    33,    26,     6,     7,    53,     6,    45,    47,    48,
      53,    15,    16,    67,    26,     9,    38,    54,    35,    26,
      34,    35,    55,     1,    49,    50,    51,    53,    67,    36,
       1,     8,    10,    11,    13,    26,    39,    52,    53,    56,
      57,    36,    36,    37,    26,    33,    33,    39,    25,    26,
      28,    35,    67,    68,    35,    35,    58,    35,    61,    34,
      35,    33,    34,    26,    54,    54,    51,    68,    35,    68,
      68,    17,    18,    19,    20,    21,    22,    23,    24,    27,
      28,    29,    30,    31,    33,    14,     1,    59,    54,     1,
      62,    54,    68,    64,    65,    68,    68,    64,    36,    68,
      68,    68,    68,    68,    68,    68,    68,    68,    68,    68,
      68,    68,    66,    36,    68,    12,    36,    68,    33,    36,
      37,    33,    36,    36,    37,    60,    54,    57,    63,    33,
      68,    33,    68,    36,    36
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    41,    42,    42,    42,    42,    42,    43,    44,
      45,    46,    46,    47,    47,    48,    49,    49,    50,    50,
      51,    52,    53,    53,    54,    54,    55,    55,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    57,    57,    57,
      59,    60,    58,    58,    58,    62,    63,    61,    61,    61,
      64,    64,    65,    65,    66,    66,    67,    67,    68,    68,
      68,    68,    68,    68,    68,    68,    68,    68,    68,    68,
      68,    68,    68,    68,    68,    68,    68
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     2,     2,     2,     3,     3,     6,
       4,     0,     2,     5,     5,     2,     0,     1,     1,     3,
       2,     2,     1,     1,     3,     4,     0,     2,     2,     4,
       4,     5,     6,     3,     1,     3,     2,     3,     5,     5,
       0,     0,     5,     3,     2,     0,     0,     5,     3,     2,
       0,     1,     1,     3,     0,     3,     1,     1,     1,     1,
       4,     3,     2,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 7: /* preambulo: preambulo error ';'  */
#line 82 "parser.y"
        { yyerrok; }
#line 1667 "parser.tab.c"
    break;

  case 8: /* definicion: "#define" "identificador" literal  */
#line 87 "parser.y"
        { declarar((yyvsp[-1].nombre), (yyvsp[0].tipo), C_MACRO, (yylsp[-1]).first_line); }
#line 1673 "parser.tab.c"
    break;

  case 9: /* constante: "const" tipo "identificador" '=' literal ';'  */
#line 92 "parser.y"
        {
            declarar((yyvsp[-3].nombre), (yyvsp[-4].tipo), C_CONST, (yylsp[-3]).first_line);
            compatible((yyvsp[-3].nombre), (yyvsp[-4].tipo), (yyvsp[-1].tipo), (yylsp[-3]).first_line);
        }
#line 1682 "parser.tab.c"
    break;

  case 10: /* inicio_main: "int" "main" '(' ')'  */
#line 102 "parser.y"
        { actual = declarar("main", INT, C_FUNC, (yylsp[-2]).first_line); }
#line 1688 "parser.tab.c"
    break;

  case 13: /* funcion: cabecera '(' parametros_opt ')' bloque  */
#line 112 "parser.y"
        { actual = -1; }
#line 1694 "parser.tab.c"
    break;

  case 14: /* funcion: cabecera '(' error ')' bloque  */
#line 114 "parser.y"
        { yyerrok; actual = -1; }
#line 1700 "parser.tab.c"
    break;

  case 15: /* cabecera: tipo "identificador"  */
#line 119 "parser.y"
        { actual = declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), C_FUNC, (yylsp[0]).first_line); }
#line 1706 "parser.tab.c"
    break;

  case 20: /* parametro: tipo "identificador"  */
#line 134 "parser.y"
        {
            declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), C_PARAM, (yylsp[0]).first_line);
            agregar(tabla[actual].firma, (yyvsp[-1].tipo));
        }
#line 1715 "parser.tab.c"
    break;

  case 21: /* variable: tipo "identificador"  */
#line 142 "parser.y"
        { (yyval.tipo) = declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), C_VAR, (yylsp[0]).first_line); }
#line 1721 "parser.tab.c"
    break;

  case 22: /* tipo: "int"  */
#line 147 "parser.y"
        { (yyval.tipo) = INT; }
#line 1727 "parser.tab.c"
    break;

  case 23: /* tipo: "double"  */
#line 149 "parser.y"
        { (yyval.tipo) = DOUBLE; }
#line 1733 "parser.tab.c"
    break;

  case 25: /* bloque: '{' sentencias error '}'  */
#line 157 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1739 "parser.tab.c"
    break;

  case 29: /* sentencia: variable '=' expresion ';'  */
#line 168 "parser.y"
        { compatible(tabla[(yyvsp[-3].tipo)].nombre, tabla[(yyvsp[-3].tipo)].tipo, (yyvsp[-1].tipo), (yylsp[-3]).first_line); }
#line 1745 "parser.tab.c"
    break;

  case 30: /* sentencia: "identificador" '=' expresion ';'  */
#line 170 "parser.y"
        { asignar((yyvsp[-3].nombre), (yyvsp[-1].tipo), (yylsp[-3]).first_line); }
#line 1751 "parser.tab.c"
    break;

  case 31: /* sentencia: "identificador" '(' argumentos_opt ')' ';'  */
#line 172 "parser.y"
        { llamar((yyvsp[-4].nombre), (yyvsp[-2].lista), (yylsp[-4]).first_line); }
#line 1757 "parser.tab.c"
    break;

  case 33: /* sentencia: "return" expresion ';'  */
#line 175 "parser.y"
        { retorno((yyvsp[-1].tipo), (yylsp[-2]).first_line); }
#line 1763 "parser.tab.c"
    break;

  case 36: /* sentencia: error ';'  */
#line 179 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1769 "parser.tab.c"
    break;

  case 40: /* $@1: %empty  */
#line 190 "parser.y"
          { contexto = "if"; }
#line 1775 "parser.tab.c"
    break;

  case 41: /* $@2: %empty  */
#line 190 "parser.y"
                                         { contexto = NULL; }
#line 1781 "parser.tab.c"
    break;

  case 43: /* cond_if: '(' error ')'  */
#line 192 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1787 "parser.tab.c"
    break;

  case 44: /* cond_if: '(' error  */
#line 194 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1793 "parser.tab.c"
    break;

  case 45: /* $@3: %empty  */
#line 198 "parser.y"
          { contexto = "while"; }
#line 1799 "parser.tab.c"
    break;

  case 46: /* $@4: %empty  */
#line 198 "parser.y"
                                            { contexto = NULL; }
#line 1805 "parser.tab.c"
    break;

  case 48: /* cond_while: '(' error ')'  */
#line 200 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1811 "parser.tab.c"
    break;

  case 49: /* cond_while: '(' error  */
#line 202 "parser.y"
        { contexto = NULL; yyerrok; }
#line 1817 "parser.tab.c"
    break;

  case 50: /* argumentos_opt: %empty  */
#line 207 "parser.y"
        { (yyval.lista)[0] = 0; }
#line 1823 "parser.tab.c"
    break;

  case 51: /* argumentos_opt: argumentos  */
#line 209 "parser.y"
        { strcpy((yyval.lista), (yyvsp[0].lista)); }
#line 1829 "parser.tab.c"
    break;

  case 52: /* argumentos: expresion  */
#line 214 "parser.y"
        { (yyval.lista)[0] = 0; agregar((yyval.lista), (yyvsp[0].tipo)); }
#line 1835 "parser.tab.c"
    break;

  case 53: /* argumentos: argumentos ',' expresion  */
#line 216 "parser.y"
        { strcpy((yyval.lista), (yyvsp[-2].lista)); agregar((yyval.lista), (yyvsp[0].tipo)); }
#line 1841 "parser.tab.c"
    break;

  case 56: /* literal: "entero"  */
#line 228 "parser.y"
        { (yyval.tipo) = INT; }
#line 1847 "parser.tab.c"
    break;

  case 57: /* literal: "decimal"  */
#line 230 "parser.y"
        { (yyval.tipo) = DOUBLE; }
#line 1853 "parser.tab.c"
    break;

  case 58: /* expresion: literal  */
#line 237 "parser.y"
        { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1859 "parser.tab.c"
    break;

  case 59: /* expresion: "identificador"  */
#line 239 "parser.y"
        { int i = resolver((yyvsp[0].nombre), 0, (yylsp[0]).first_line); (yyval.tipo) = i < 0 ? 0 : tabla[i].tipo; }
#line 1865 "parser.tab.c"
    break;

  case 60: /* expresion: "identificador" '(' argumentos_opt ')'  */
#line 241 "parser.y"
        { (yyval.tipo) = llamar((yyvsp[-3].nombre), (yyvsp[-1].lista), (yylsp[-3]).first_line); }
#line 1871 "parser.tab.c"
    break;

  case 61: /* expresion: '(' expresion ')'  */
#line 243 "parser.y"
        { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1877 "parser.tab.c"
    break;

  case 62: /* expresion: '-' expresion  */
#line 245 "parser.y"
        { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1883 "parser.tab.c"
    break;

  case 63: /* expresion: expresion '+' expresion  */
#line 247 "parser.y"
        { (yyval.tipo) = operar((yyvsp[-2].tipo), '+', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1889 "parser.tab.c"
    break;

  case 64: /* expresion: expresion '-' expresion  */
#line 249 "parser.y"
        { (yyval.tipo) = operar((yyvsp[-2].tipo), '-', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1895 "parser.tab.c"
    break;

  case 65: /* expresion: expresion '*' expresion  */
#line 251 "parser.y"
        { (yyval.tipo) = operar((yyvsp[-2].tipo), '*', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1901 "parser.tab.c"
    break;

  case 66: /* expresion: expresion '/' expresion  */
#line 253 "parser.y"
        { (yyval.tipo) = operar((yyvsp[-2].tipo), '/', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1907 "parser.tab.c"
    break;

  case 67: /* expresion: expresion '%' expresion  */
#line 255 "parser.y"
        { (yyval.tipo) = operar((yyvsp[-2].tipo), '%', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1913 "parser.tab.c"
    break;

  case 68: /* expresion: expresion "==" expresion  */
#line 257 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1919 "parser.tab.c"
    break;

  case 69: /* expresion: expresion "!=" expresion  */
#line 259 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1925 "parser.tab.c"
    break;

  case 70: /* expresion: expresion "<" expresion  */
#line 261 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1931 "parser.tab.c"
    break;

  case 71: /* expresion: expresion "<=" expresion  */
#line 263 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1937 "parser.tab.c"
    break;

  case 72: /* expresion: expresion ">" expresion  */
#line 265 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1943 "parser.tab.c"
    break;

  case 73: /* expresion: expresion ">=" expresion  */
#line 267 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1949 "parser.tab.c"
    break;

  case 74: /* expresion: expresion "&&" expresion  */
#line 269 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1955 "parser.tab.c"
    break;

  case 75: /* expresion: expresion "||" expresion  */
#line 271 "parser.y"
        { (yyval.tipo) = ((yyvsp[-2].tipo) && (yyvsp[0].tipo)) ? INT : 0; }
#line 1961 "parser.tab.c"
    break;

  case 76: /* expresion: "!" expresion  */
#line 273 "parser.y"
        { (yyval.tipo) = (yyvsp[0].tipo) ? INT : 0; }
#line 1967 "parser.tab.c"
    break;


#line 1971 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 276 "parser.y"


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
