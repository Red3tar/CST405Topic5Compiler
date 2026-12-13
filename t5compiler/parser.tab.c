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
#line 24 "parser.y"

/* PHASE 2 — SYNTAX ANALYSIS
 *
 * The parser answers one question: do these tokens form a legal program?
 * Bison builds an LALR(1) bottom-up parser from the grammar below.  It reads
 * tokens left to right, shifts them onto a stack, and REDUCES whenever the
 * top of the stack matches the right-hand side of a rule.
 *
 * Answering "yes" is not enough, though — the rest of the compiler needs the
 * program's STRUCTURE.  So each rule carries a semantic action in { } that
 * builds one node of the abstract syntax tree.  $1, $2, ... are the values of
 * the symbols on the right-hand side; $$ is the value this rule hands back.
 *
 *      expr '+' expr   { $$ = createBinOp('+', $1, $3); }
 *       │        │                              │   └── right operand
 *       │        └── $3                         └────── left operand
 *       └── $1
 *
 * By the time yyparse() returns, the tree has been built bottom-up beneath us
 * and `root` points at the whole program.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

/* External declarations for lexer interface */
extern int yylex();
extern int yyparse();
extern FILE* yyin;
extern int yylineno;  /* Line number from scanner */

void yyerror(const char* s);
ASTNode* root = NULL;

#line 107 "parser.tab.c"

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
  YYSYMBOL_NUM = 3,                        /* NUM  */
  YYSYMBOL_ID = 4,                         /* ID  */
  YYSYMBOL_INT = 5,                        /* INT  */
  YYSYMBOL_PRINT = 6,                      /* PRINT  */
  YYSYMBOL_RETURN = 7,                     /* RETURN  */
  YYSYMBOL_WHILE = 8,                      /* WHILE  */
  YYSYMBOL_FOR = 9,                        /* FOR  */
  YYSYMBOL_BREAK = 10,                     /* BREAK  */
  YYSYMBOL_LE = 11,                        /* LE  */
  YYSYMBOL_GE = 12,                        /* GE  */
  YYSYMBOL_EQ = 13,                        /* EQ  */
  YYSYMBOL_NE = 14,                        /* NE  */
  YYSYMBOL_IF = 15,                        /* IF  */
  YYSYMBOL_ELSE = 16,                      /* ELSE  */
  YYSYMBOL_SWITCH = 17,                    /* SWITCH  */
  YYSYMBOL_CASE = 18,                      /* CASE  */
  YYSYMBOL_DEFAULT = 19,                   /* DEFAULT  */
  YYSYMBOL_AND = 20,                       /* AND  */
  YYSYMBOL_OR = 21,                        /* OR  */
  YYSYMBOL_LOWER_THAN_ELSE = 22,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_23_ = 23,                       /* '<'  */
  YYSYMBOL_24_ = 24,                       /* '>'  */
  YYSYMBOL_25_ = 25,                       /* '+'  */
  YYSYMBOL_26_ = 26,                       /* '-'  */
  YYSYMBOL_27_ = 27,                       /* '*'  */
  YYSYMBOL_28_ = 28,                       /* '/'  */
  YYSYMBOL_UMINUS = 29,                    /* UMINUS  */
  YYSYMBOL_NOT = 30,                       /* NOT  */
  YYSYMBOL_31_ = 31,                       /* '('  */
  YYSYMBOL_32_ = 32,                       /* ')'  */
  YYSYMBOL_33_ = 33,                       /* ','  */
  YYSYMBOL_34_ = 34,                       /* '['  */
  YYSYMBOL_35_ = 35,                       /* ']'  */
  YYSYMBOL_36_ = 36,                       /* '{'  */
  YYSYMBOL_37_ = 37,                       /* '}'  */
  YYSYMBOL_38_ = 38,                       /* ';'  */
  YYSYMBOL_39_ = 39,                       /* ':'  */
  YYSYMBOL_40_ = 40,                       /* '='  */
  YYSYMBOL_41_ = 41,                       /* '!'  */
  YYSYMBOL_YYACCEPT = 42,                  /* $accept  */
  YYSYMBOL_program = 43,                   /* program  */
  YYSYMBOL_decl_or_func_list = 44,         /* decl_or_func_list  */
  YYSYMBOL_decl_or_func = 45,              /* decl_or_func  */
  YYSYMBOL_func_def = 46,                  /* func_def  */
  YYSYMBOL_params = 47,                    /* params  */
  YYSYMBOL_param_list = 48,                /* param_list  */
  YYSYMBOL_param = 49,                     /* param  */
  YYSYMBOL_block = 50,                     /* block  */
  YYSYMBOL_stmt_list = 51,                 /* stmt_list  */
  YYSYMBOL_stmt = 52,                      /* stmt  */
  YYSYMBOL_switch_stmt = 53,               /* switch_stmt  */
  YYSYMBOL_case_list = 54,                 /* case_list  */
  YYSYMBOL_case_clause = 55,               /* case_clause  */
  YYSYMBOL_opt_stmt_list = 56,             /* opt_stmt_list  */
  YYSYMBOL_break_stmt = 57,                /* break_stmt  */
  YYSYMBOL_decl = 58,                      /* decl  */
  YYSYMBOL_assign = 59,                    /* assign  */
  YYSYMBOL_return_stmt = 60,               /* return_stmt  */
  YYSYMBOL_if_stmt = 61,                   /* if_stmt  */
  YYSYMBOL_while_stmt = 62,                /* while_stmt  */
  YYSYMBOL_for_stmt = 63,                  /* for_stmt  */
  YYSYMBOL_for_init = 64,                  /* for_init  */
  YYSYMBOL_for_cond = 65,                  /* for_cond  */
  YYSYMBOL_for_update = 66,                /* for_update  */
  YYSYMBOL_expr = 67,                      /* expr  */
  YYSYMBOL_func_call = 68,                 /* func_call  */
  YYSYMBOL_args = 69,                      /* args  */
  YYSYMBOL_arg_list = 70,                  /* arg_list  */
  YYSYMBOL_print_stmt = 71                 /* print_stmt  */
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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  8
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   469

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  42
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  79
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  169

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   279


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
       2,     2,     2,    41,     2,     2,     2,     2,     2,     2,
      31,    32,    27,    25,    33,    26,     2,    28,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    39,    38,
      23,    40,    24,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    34,     2,    35,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    36,     2,    37,     2,     2,     2,     2,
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
      15,    16,    17,    18,    19,    20,    21,    22,    29,    30
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   122,   122,   129,   132,   139,   140,   146,   150,   158,
     162,   165,   171,   175,   183,   186,   194,   197,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   223,
     229,   232,   245,   248,   254,   257,   264,   271,   275,   283,
     287,   297,   300,   309,   312,   319,   329,   336,   339,   344,
     355,   358,   366,   369,   374,   386,   389,   393,   397,   400,
     403,   406,   409,   412,   415,   418,   421,   424,   427,   430,
     433,   436,   439,   442,   449,   453,   461,   465,   468,   476
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "NUM", "ID", "INT",
  "PRINT", "RETURN", "WHILE", "FOR", "BREAK", "LE", "GE", "EQ", "NE", "IF",
  "ELSE", "SWITCH", "CASE", "DEFAULT", "AND", "OR", "LOWER_THAN_ELSE",
  "'<'", "'>'", "'+'", "'-'", "'*'", "'/'", "UMINUS", "NOT", "'('", "')'",
  "','", "'['", "']'", "'{'", "'}'", "';'", "':'", "'='", "'!'", "$accept",
  "program", "decl_or_func_list", "decl_or_func", "func_def", "params",
  "param_list", "param", "block", "stmt_list", "stmt", "switch_stmt",
  "case_list", "case_clause", "opt_stmt_list", "break_stmt", "decl",
  "assign", "return_stmt", "if_stmt", "while_stmt", "for_stmt", "for_init",
  "for_cond", "for_update", "expr", "func_call", "args", "arg_list",
  "print_stmt", YY_NULLPTR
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

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      -4,     4,    34,    -4,   -51,   -51,   -51,    -8,   -51,   -51,
       1,    50,   -51,    59,    36,    38,    44,   -51,    43,    54,
     140,   -51,    36,    79,    51,    57,   -22,    86,    62,    21,
      63,    69,    65,    70,    83,   -51,   -51,   154,   -51,   -51,
     -51,   -51,   -51,   -51,   -51,   -51,   -51,    77,   -51,   -51,
     -51,   -51,   -51,    24,    45,    45,    26,    45,   -51,    -2,
      45,    45,   -51,    45,   184,   -51,    45,   112,   -51,    45,
      45,   -51,   -51,   -51,   -51,   423,    88,    90,   241,   203,
     313,    45,   -51,   335,   -51,    45,    45,    45,    45,    45,
      45,    45,    45,    45,    45,    45,    45,   -51,   357,   -19,
      87,   379,   401,   -51,    45,    84,   -51,    89,   259,   -51,
      55,    55,   107,   107,    85,   441,    55,    55,    41,    41,
     -51,   -51,   177,    45,    45,    45,   177,    93,   423,    45,
     -51,   -51,   -51,   277,   423,    99,   423,   110,   -51,   222,
     100,   135,   177,    48,   -51,    45,    17,   109,   -51,   148,
     113,   -51,   -51,   423,    45,    45,   177,   114,   177,   295,
     423,   -51,   177,   177,   -51,   116,   -51,    45,   423
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     2,     3,     5,     6,     0,     1,     4,
       0,     0,    37,     0,     0,     0,     9,    10,     0,    12,
       0,     8,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    15,    27,     0,    16,    26,
      24,    18,    19,    21,    25,    22,    23,     0,    20,     7,
      11,    38,    13,     0,     0,     0,     0,     0,    55,    56,
       0,     0,    42,     0,     0,    58,     0,    47,    36,     0,
       0,    14,    17,    28,    75,    77,     0,    76,     0,     0,
       0,     0,    69,     0,    72,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    41,     0,     0,
       0,     0,     0,    74,     0,     0,    39,     0,     0,    73,
      65,    66,    67,    68,    70,    71,    63,    64,    59,    60,
      61,    62,     0,     0,     0,    50,     0,     0,    78,     0,
      79,    57,    45,     0,    48,     0,    51,    43,    30,     0,
       0,    52,     0,     0,    40,     0,     0,     0,    44,     0,
       0,    29,    31,    49,     0,     0,     0,     0,    34,     0,
      53,    46,    34,    35,    33,     0,    32,     0,    54
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -51,   -51,   -51,   151,   -51,   -51,   -51,   142,     0,   146,
     -35,   -51,   -51,   -51,     5,   -51,    58,   -51,   -51,   -51,
     -51,   -51,   -51,   -51,   -51,   -50,   -20,   -51,   -51,   -51
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     3,     4,     5,    15,    16,    17,    36,   163,
      38,    39,   143,   152,   164,    40,    41,    42,    43,    44,
      45,    46,   100,   135,   147,    64,    65,    76,    77,    48
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      47,     1,    72,    75,    78,    79,    13,    80,     7,    53,
      82,    83,    54,    84,    21,   123,    98,    47,    55,   101,
     102,   124,    49,    10,    58,    59,    11,    58,    59,    53,
      12,   108,    81,    14,     8,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,    60,    58,    59,
      60,   154,    61,    18,   128,    61,    74,   155,     6,    62,
      11,     6,    63,    19,    12,    63,   149,   150,    95,    96,
      22,    60,    20,   133,   134,   136,    61,    23,    24,   139,
      93,    94,    95,    96,    13,   151,    63,   132,    25,    51,
      56,   137,    52,    57,    66,   153,    85,    86,    87,    88,
      67,    69,    47,    68,   159,   160,    47,   148,    91,    92,
      93,    94,    95,    96,    70,    73,    99,   168,    85,    86,
     103,   161,    47,   104,   129,   125,   142,   130,    72,   138,
      91,    92,    93,    94,    95,    96,    47,   141,    47,   146,
     145,   156,    47,    47,    26,    27,    28,    29,    30,    31,
      32,   157,   158,   162,     9,    33,   167,    34,    26,    27,
      28,    29,    30,    31,    32,    50,    37,   166,     0,    33,
       0,    34,     0,     0,     0,     0,    20,    35,     0,     0,
       0,    26,    27,    28,    29,    30,    31,    32,     0,     0,
      20,    71,    33,     0,    34,    85,    86,    87,    88,     0,
       0,     0,     0,     0,    89,    90,     0,    91,    92,    93,
      94,    95,    96,    20,    85,    86,    87,    88,     0,     0,
       0,     0,    97,    89,    90,     0,    91,    92,    93,    94,
      95,    96,     0,    85,    86,    87,    88,     0,     0,     0,
       0,   106,    89,    90,     0,    91,    92,    93,    94,    95,
      96,     0,    85,    86,    87,    88,     0,     0,     0,     0,
     144,    89,    90,     0,    91,    92,    93,    94,    95,    96,
      85,    86,    87,    88,     0,     0,   105,     0,     0,    89,
      90,     0,    91,    92,    93,    94,    95,    96,    85,    86,
      87,    88,     0,     0,   131,     0,     0,    89,    90,     0,
      91,    92,    93,    94,    95,    96,    85,    86,    87,    88,
       0,     0,   140,     0,     0,    89,    90,     0,    91,    92,
      93,    94,    95,    96,    85,    86,    87,    88,     0,     0,
     165,     0,     0,    89,    90,     0,    91,    92,    93,    94,
      95,    96,     0,     0,     0,   107,    85,    86,    87,    88,
       0,     0,     0,     0,     0,    89,    90,     0,    91,    92,
      93,    94,    95,    96,     0,     0,     0,   109,    85,    86,
      87,    88,     0,     0,     0,     0,     0,    89,    90,     0,
      91,    92,    93,    94,    95,    96,     0,     0,     0,   122,
      85,    86,    87,    88,     0,     0,     0,     0,     0,    89,
      90,     0,    91,    92,    93,    94,    95,    96,     0,     0,
       0,   126,    85,    86,    87,    88,     0,     0,     0,     0,
       0,    89,    90,     0,    91,    92,    93,    94,    95,    96,
       0,     0,     0,   127,    85,    86,    87,    88,     0,     0,
       0,     0,     0,    89,    90,     0,    91,    92,    93,    94,
      95,    96,    85,    86,    87,    88,     0,     0,     0,     0,
       0,    89,     0,     0,    91,    92,    93,    94,    95,    96
};

static const yytype_int16 yycheck[] =
{
      20,     5,    37,    53,    54,    55,     5,    57,     4,    31,
      60,    61,    34,    63,    14,    34,    66,    37,    40,    69,
      70,    40,    22,    31,     3,     4,    34,     3,     4,    31,
      38,    81,    34,    32,     0,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    94,    95,    96,    26,     3,     4,
      26,    34,    31,     3,   104,    31,    32,    40,     0,    38,
      34,     3,    41,     4,    38,    41,    18,    19,    27,    28,
      32,    26,    36,   123,   124,   125,    31,    33,    35,   129,
      25,    26,    27,    28,     5,    37,    41,   122,    34,    38,
       4,   126,    35,    31,    31,   145,    11,    12,    13,    14,
      31,    31,   122,    38,   154,   155,   126,   142,    23,    24,
      25,    26,    27,    28,    31,    38,     4,   167,    11,    12,
      32,   156,   142,    33,    40,    38,    16,    38,   163,    36,
      23,    24,    25,    26,    27,    28,   156,    38,   158,     4,
      40,    32,   162,   163,     4,     5,     6,     7,     8,     9,
      10,     3,    39,    39,     3,    15,    40,    17,     4,     5,
       6,     7,     8,     9,    10,    23,    20,   162,    -1,    15,
      -1,    17,    -1,    -1,    -1,    -1,    36,    37,    -1,    -1,
      -1,     4,     5,     6,     7,     8,     9,    10,    -1,    -1,
      36,    37,    15,    -1,    17,    11,    12,    13,    14,    -1,
      -1,    -1,    -1,    -1,    20,    21,    -1,    23,    24,    25,
      26,    27,    28,    36,    11,    12,    13,    14,    -1,    -1,
      -1,    -1,    38,    20,    21,    -1,    23,    24,    25,    26,
      27,    28,    -1,    11,    12,    13,    14,    -1,    -1,    -1,
      -1,    38,    20,    21,    -1,    23,    24,    25,    26,    27,
      28,    -1,    11,    12,    13,    14,    -1,    -1,    -1,    -1,
      38,    20,    21,    -1,    23,    24,    25,    26,    27,    28,
      11,    12,    13,    14,    -1,    -1,    35,    -1,    -1,    20,
      21,    -1,    23,    24,    25,    26,    27,    28,    11,    12,
      13,    14,    -1,    -1,    35,    -1,    -1,    20,    21,    -1,
      23,    24,    25,    26,    27,    28,    11,    12,    13,    14,
      -1,    -1,    35,    -1,    -1,    20,    21,    -1,    23,    24,
      25,    26,    27,    28,    11,    12,    13,    14,    -1,    -1,
      35,    -1,    -1,    20,    21,    -1,    23,    24,    25,    26,
      27,    28,    -1,    -1,    -1,    32,    11,    12,    13,    14,
      -1,    -1,    -1,    -1,    -1,    20,    21,    -1,    23,    24,
      25,    26,    27,    28,    -1,    -1,    -1,    32,    11,    12,
      13,    14,    -1,    -1,    -1,    -1,    -1,    20,    21,    -1,
      23,    24,    25,    26,    27,    28,    -1,    -1,    -1,    32,
      11,    12,    13,    14,    -1,    -1,    -1,    -1,    -1,    20,
      21,    -1,    23,    24,    25,    26,    27,    28,    -1,    -1,
      -1,    32,    11,    12,    13,    14,    -1,    -1,    -1,    -1,
      -1,    20,    21,    -1,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    11,    12,    13,    14,    -1,    -1,
      -1,    -1,    -1,    20,    21,    -1,    23,    24,    25,    26,
      27,    28,    11,    12,    13,    14,    -1,    -1,    -1,    -1,
      -1,    20,    -1,    -1,    23,    24,    25,    26,    27,    28
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     5,    43,    44,    45,    46,    58,     4,     0,    45,
      31,    34,    38,     5,    32,    47,    48,    49,     3,     4,
      36,    50,    32,    33,    35,    34,     4,     5,     6,     7,
       8,     9,    10,    15,    17,    37,    50,    51,    52,    53,
      57,    58,    59,    60,    61,    62,    63,    68,    71,    50,
      49,    38,    35,    31,    34,    40,     4,    31,     3,     4,
      26,    31,    38,    41,    67,    68,    31,    31,    38,    31,
      31,    37,    52,    38,    32,    67,    69,    70,    67,    67,
      67,    34,    67,    67,    67,    11,    12,    13,    14,    20,
      21,    23,    24,    25,    26,    27,    28,    38,    67,     4,
      64,    67,    67,    32,    33,    35,    38,    32,    67,    32,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    32,    34,    40,    38,    32,    32,    67,    40,
      38,    35,    52,    67,    67,    65,    67,    52,    36,    67,
      35,    38,    16,    54,    38,    40,     4,    66,    52,    18,
      19,    37,    55,    67,    34,    40,    32,     3,    39,    67,
      67,    52,    39,    51,    56,    35,    56,    40,    67
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    42,    43,    44,    44,    45,    45,    46,    46,    47,
      48,    48,    49,    49,    50,    50,    51,    51,    52,    52,
      52,    52,    52,    52,    52,    52,    52,    52,    52,    53,
      54,    54,    55,    55,    56,    56,    57,    58,    58,    59,
      59,    60,    60,    61,    61,    62,    63,    64,    64,    64,
      65,    65,    66,    66,    66,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    68,    68,    69,    70,    70,    71
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     6,     5,     1,
       1,     3,     2,     4,     3,     2,     1,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     7,
       0,     2,     4,     3,     0,     1,     2,     3,     6,     4,
       7,     3,     2,     5,     7,     5,     9,     0,     3,     6,
       0,     1,     0,     3,     6,     1,     1,     4,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       3,     3,     2,     3,     4,     3,     1,     1,     3,     5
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: decl_or_func_list  */
#line 122 "parser.y"
                      {
        root = (yyvsp[0].node);
    }
#line 1329 "parser.tab.c"
    break;

  case 3: /* decl_or_func_list: decl_or_func  */
#line 129 "parser.y"
                 {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1337 "parser.tab.c"
    break;

  case 4: /* decl_or_func_list: decl_or_func_list decl_or_func  */
#line 132 "parser.y"
                                     {
        (yyval.node) = createStmtList((yyvsp[-1].node), (yyvsp[0].node));
    }
#line 1345 "parser.tab.c"
    break;

  case 5: /* decl_or_func: func_def  */
#line 139 "parser.y"
             { (yyval.node) = (yyvsp[0].node); }
#line 1351 "parser.tab.c"
    break;

  case 6: /* decl_or_func: decl  */
#line 140 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1357 "parser.tab.c"
    break;

  case 7: /* func_def: INT ID '(' params ')' block  */
#line 146 "parser.y"
                                {
        (yyval.node) = createFuncDef((yyvsp[-4].str), (yyvsp[-2].node), (yyvsp[0].node));
        free((yyvsp[-4].str));
    }
#line 1366 "parser.tab.c"
    break;

  case 8: /* func_def: INT ID '(' ')' block  */
#line 150 "parser.y"
                           {
        (yyval.node) = createFuncDef((yyvsp[-3].str), NULL, (yyvsp[0].node));
        free((yyvsp[-3].str));
    }
#line 1375 "parser.tab.c"
    break;

  case 9: /* params: param_list  */
#line 158 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1381 "parser.tab.c"
    break;

  case 10: /* param_list: param  */
#line 162 "parser.y"
          {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1389 "parser.tab.c"
    break;

  case 11: /* param_list: param_list ',' param  */
#line 165 "parser.y"
                           {
        (yyval.node) = createParamList((yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1397 "parser.tab.c"
    break;

  case 12: /* param: INT ID  */
#line 171 "parser.y"
           {
        (yyval.node) = createParam((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 1406 "parser.tab.c"
    break;

  case 13: /* param: INT ID '[' ']'  */
#line 175 "parser.y"
                     {
        (yyval.node) = createArrayParam((yyvsp[-2].str));
        free((yyvsp[-2].str));
    }
#line 1415 "parser.tab.c"
    break;

  case 14: /* block: '{' stmt_list '}'  */
#line 183 "parser.y"
                      {
        (yyval.node) = createBlock((yyvsp[-1].node));
    }
#line 1423 "parser.tab.c"
    break;

  case 15: /* block: '{' '}'  */
#line 186 "parser.y"
              {
        (yyval.node) = createBlock(NULL);
    }
#line 1431 "parser.tab.c"
    break;

  case 16: /* stmt_list: stmt  */
#line 194 "parser.y"
         {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1439 "parser.tab.c"
    break;

  case 17: /* stmt_list: stmt_list stmt  */
#line 197 "parser.y"
                     {
        (yyval.node) = createStmtList((yyvsp[-1].node), (yyvsp[0].node));
    }
#line 1447 "parser.tab.c"
    break;

  case 28: /* stmt: func_call ';'  */
#line 214 "parser.y"
                    { (yyval.node) = (yyvsp[-1].node); }
#line 1453 "parser.tab.c"
    break;

  case 29: /* switch_stmt: SWITCH '(' expr ')' '{' case_list '}'  */
#line 223 "parser.y"
                                          {
        (yyval.node) = createSwitch((yyvsp[-4].node), (yyvsp[-1].node));
    }
#line 1461 "parser.tab.c"
    break;

  case 30: /* case_list: %empty  */
#line 229 "parser.y"
                {
        (yyval.node) = NULL;
    }
#line 1469 "parser.tab.c"
    break;

  case 31: /* case_list: case_list case_clause  */
#line 232 "parser.y"
                            {
        if ((yyvsp[-1].node) == NULL) {
            (yyval.node) = (yyvsp[0].node);
        } else {
            ASTNode* tail = (yyvsp[-1].node);
            while (tail->data.case_stmt.next) tail = tail->data.case_stmt.next;
            tail->data.case_stmt.next = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1484 "parser.tab.c"
    break;

  case 32: /* case_clause: CASE NUM ':' opt_stmt_list  */
#line 245 "parser.y"
                               {
        (yyval.node) = createCase((yyvsp[-2].num), 0, (yyvsp[0].node));
    }
#line 1492 "parser.tab.c"
    break;

  case 33: /* case_clause: DEFAULT ':' opt_stmt_list  */
#line 248 "parser.y"
                                {
        (yyval.node) = createCase(0, 1, (yyvsp[0].node));
    }
#line 1500 "parser.tab.c"
    break;

  case 34: /* opt_stmt_list: %empty  */
#line 254 "parser.y"
                {
        (yyval.node) = NULL;
    }
#line 1508 "parser.tab.c"
    break;

  case 35: /* opt_stmt_list: stmt_list  */
#line 257 "parser.y"
                {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1516 "parser.tab.c"
    break;

  case 36: /* break_stmt: BREAK ';'  */
#line 264 "parser.y"
              {
        (yyval.node) = createBreak();
    }
#line 1524 "parser.tab.c"
    break;

  case 37: /* decl: INT ID ';'  */
#line 271 "parser.y"
               {
        (yyval.node) = createDecl("int", (yyvsp[-1].str));
        free((yyvsp[-1].str));
    }
#line 1533 "parser.tab.c"
    break;

  case 38: /* decl: INT ID '[' NUM ']' ';'  */
#line 275 "parser.y"
                             {
        (yyval.node) = createArrayDecl((yyvsp[-4].str), (yyvsp[-2].num));
        free((yyvsp[-4].str));
    }
#line 1542 "parser.tab.c"
    break;

  case 39: /* assign: ID '=' expr ';'  */
#line 283 "parser.y"
                    {
        (yyval.node) = createAssign((yyvsp[-3].str), (yyvsp[-1].node));
        free((yyvsp[-3].str));
    }
#line 1551 "parser.tab.c"
    break;

  case 40: /* assign: ID '[' expr ']' '=' expr ';'  */
#line 287 "parser.y"
                                   {
        ASTNode* lhs = createArrayIndex((yyvsp[-6].str), (yyvsp[-4].node));
        (yyval.node) = createAssign(NULL, (yyvsp[-1].node));
        (yyval.node)->data.assign.arrayLHS = lhs;
        free((yyvsp[-6].str));
    }
#line 1562 "parser.tab.c"
    break;

  case 41: /* return_stmt: RETURN expr ';'  */
#line 297 "parser.y"
                    {
        (yyval.node) = createReturn((yyvsp[-1].node));
    }
#line 1570 "parser.tab.c"
    break;

  case 42: /* return_stmt: RETURN ';'  */
#line 300 "parser.y"
                 {
        (yyval.node) = createReturn(NULL);
    }
#line 1578 "parser.tab.c"
    break;

  case 43: /* if_stmt: IF '(' expr ')' stmt  */
#line 309 "parser.y"
                                               {
        (yyval.node) = createIf((yyvsp[-2].node), (yyvsp[0].node), NULL);
    }
#line 1586 "parser.tab.c"
    break;

  case 44: /* if_stmt: IF '(' expr ')' stmt ELSE stmt  */
#line 312 "parser.y"
                                     {
        (yyval.node) = createIf((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1594 "parser.tab.c"
    break;

  case 45: /* while_stmt: WHILE '(' expr ')' stmt  */
#line 319 "parser.y"
                            {
        (yyval.node) = createWhile((yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1602 "parser.tab.c"
    break;

  case 46: /* for_stmt: FOR '(' for_init ';' for_cond ';' for_update ')' stmt  */
#line 329 "parser.y"
                                                          {
        (yyval.node) = createFor((yyvsp[-6].node), (yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1610 "parser.tab.c"
    break;

  case 47: /* for_init: %empty  */
#line 336 "parser.y"
                                     {
        (yyval.node) = NULL;
    }
#line 1618 "parser.tab.c"
    break;

  case 48: /* for_init: ID '=' expr  */
#line 339 "parser.y"
                  {
        /* Simple scalar assignment: e.g., i = 0 */
        (yyval.node) = createAssign((yyvsp[-2].str), (yyvsp[0].node));
        free((yyvsp[-2].str));
    }
#line 1628 "parser.tab.c"
    break;

  case 49: /* for_init: ID '[' expr ']' '=' expr  */
#line 344 "parser.y"
                               {
        /* Array element assignment: e.g., arr[0] = 0 */
        ASTNode* lhs = createArrayIndex((yyvsp[-5].str), (yyvsp[-3].node));
        (yyval.node) = createAssign(NULL, (yyvsp[0].node));
        (yyval.node)->data.assign.arrayLHS = lhs;
        free((yyvsp[-5].str));
    }
#line 1640 "parser.tab.c"
    break;

  case 50: /* for_cond: %empty  */
#line 355 "parser.y"
                                                                {
        (yyval.node) = NULL;
    }
#line 1648 "parser.tab.c"
    break;

  case 51: /* for_cond: expr  */
#line 358 "parser.y"
           {
        /* Condition expression: e.g., i < 10 */
        (yyval.node) = (yyvsp[0].node);
    }
#line 1657 "parser.tab.c"
    break;

  case 52: /* for_update: %empty  */
#line 366 "parser.y"
                                 {
        (yyval.node) = NULL;
    }
#line 1665 "parser.tab.c"
    break;

  case 53: /* for_update: ID '=' expr  */
#line 369 "parser.y"
                  {
        /* Simple scalar update: e.g., i = i + 1 */
        (yyval.node) = createAssign((yyvsp[-2].str), (yyvsp[0].node));
        free((yyvsp[-2].str));
    }
#line 1675 "parser.tab.c"
    break;

  case 54: /* for_update: ID '[' expr ']' '=' expr  */
#line 374 "parser.y"
                               {
        /* Array element update: e.g., arr[i] = arr[i] + 1 */
        ASTNode* lhs = createArrayIndex((yyvsp[-5].str), (yyvsp[-3].node));
        (yyval.node) = createAssign(NULL, (yyvsp[0].node));
        (yyval.node)->data.assign.arrayLHS = lhs;
        free((yyvsp[-5].str));
    }
#line 1687 "parser.tab.c"
    break;

  case 55: /* expr: NUM  */
#line 386 "parser.y"
        {
        (yyval.node) = createNum((yyvsp[0].num));
    }
#line 1695 "parser.tab.c"
    break;

  case 56: /* expr: ID  */
#line 389 "parser.y"
         {
        (yyval.node) = createVar((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 1704 "parser.tab.c"
    break;

  case 57: /* expr: ID '[' expr ']'  */
#line 393 "parser.y"
                      {
        (yyval.node) = createArrayIndex((yyvsp[-3].str), (yyvsp[-1].node));
        free((yyvsp[-3].str));
    }
#line 1713 "parser.tab.c"
    break;

  case 58: /* expr: func_call  */
#line 397 "parser.y"
                {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1721 "parser.tab.c"
    break;

  case 59: /* expr: expr '+' expr  */
#line 400 "parser.y"
                    {
        (yyval.node) = createBinOp('+', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1729 "parser.tab.c"
    break;

  case 60: /* expr: expr '-' expr  */
#line 403 "parser.y"
                    {
        (yyval.node) = createBinOp('-', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1737 "parser.tab.c"
    break;

  case 61: /* expr: expr '*' expr  */
#line 406 "parser.y"
                    {
        (yyval.node) = createBinOp('*', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1745 "parser.tab.c"
    break;

  case 62: /* expr: expr '/' expr  */
#line 409 "parser.y"
                    {
        (yyval.node) = createBinOp('/', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1753 "parser.tab.c"
    break;

  case 63: /* expr: expr '<' expr  */
#line 412 "parser.y"
                    {
        (yyval.node) = createBinOp('<', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1761 "parser.tab.c"
    break;

  case 64: /* expr: expr '>' expr  */
#line 415 "parser.y"
                    {
        (yyval.node) = createBinOp('>', (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1769 "parser.tab.c"
    break;

  case 65: /* expr: expr LE expr  */
#line 418 "parser.y"
                   {
        (yyval.node) = createBinOp('l', (yyvsp[-2].node), (yyvsp[0].node));  /* 'l' for <= */
    }
#line 1777 "parser.tab.c"
    break;

  case 66: /* expr: expr GE expr  */
#line 421 "parser.y"
                   {
        (yyval.node) = createBinOp('g', (yyvsp[-2].node), (yyvsp[0].node));  /* 'g' for >= */
    }
#line 1785 "parser.tab.c"
    break;

  case 67: /* expr: expr EQ expr  */
#line 424 "parser.y"
                   {
        (yyval.node) = createBinOp('e', (yyvsp[-2].node), (yyvsp[0].node));  /* 'e' for == */
    }
#line 1793 "parser.tab.c"
    break;

  case 68: /* expr: expr NE expr  */
#line 427 "parser.y"
                   {
        (yyval.node) = createBinOp('n', (yyvsp[-2].node), (yyvsp[0].node));  /* 'n' for != */
    }
#line 1801 "parser.tab.c"
    break;

  case 69: /* expr: '-' expr  */
#line 430 "parser.y"
                            {
        (yyval.node) = createBinOp('u', (yyvsp[0].node), NULL);  /* 'u' for unary minus */
    }
#line 1809 "parser.tab.c"
    break;

  case 70: /* expr: expr AND expr  */
#line 433 "parser.y"
                    {
        (yyval.node) = createBinOp('&', (yyvsp[-2].node), (yyvsp[0].node));  /* '&' for && */
    }
#line 1817 "parser.tab.c"
    break;

  case 71: /* expr: expr OR expr  */
#line 436 "parser.y"
                   {
        (yyval.node) = createBinOp('|', (yyvsp[-2].node), (yyvsp[0].node));  /* '|' for || */
    }
#line 1825 "parser.tab.c"
    break;

  case 72: /* expr: '!' expr  */
#line 439 "parser.y"
                         {
        (yyval.node) = createBinOp('!', (yyvsp[0].node), NULL);  /* '!' for logical not (unary) */
    }
#line 1833 "parser.tab.c"
    break;

  case 73: /* expr: '(' expr ')'  */
#line 442 "parser.y"
                   {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1841 "parser.tab.c"
    break;

  case 74: /* func_call: ID '(' args ')'  */
#line 449 "parser.y"
                    {
        (yyval.node) = createFuncCall((yyvsp[-3].str), (yyvsp[-1].node));
        free((yyvsp[-3].str));
    }
#line 1850 "parser.tab.c"
    break;

  case 75: /* func_call: ID '(' ')'  */
#line 453 "parser.y"
                 {
        (yyval.node) = createFuncCall((yyvsp[-2].str), NULL);
        free((yyvsp[-2].str));
    }
#line 1859 "parser.tab.c"
    break;

  case 76: /* args: arg_list  */
#line 461 "parser.y"
             { (yyval.node) = (yyvsp[0].node); }
#line 1865 "parser.tab.c"
    break;

  case 77: /* arg_list: expr  */
#line 465 "parser.y"
         {
        (yyval.node) = (yyvsp[0].node);  /* Single argument becomes the arg node */
    }
#line 1873 "parser.tab.c"
    break;

  case 78: /* arg_list: arg_list ',' expr  */
#line 468 "parser.y"
                        {
        (yyval.node) = createArgList((yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1881 "parser.tab.c"
    break;

  case 79: /* print_stmt: PRINT '(' expr ')' ';'  */
#line 476 "parser.y"
                           {
        (yyval.node) = createPrint((yyvsp[-2].node));
    }
#line 1889 "parser.tab.c"
    break;


#line 1893 "parser.tab.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 481 "parser.y"


/* ERROR HANDLING */
void yyerror(const char* s) {
    fprintf(stderr, "Syntax Error at line %d: %s\n", yylineno, s);
}
