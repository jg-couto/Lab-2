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
#line 17 "src/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int line_num;
extern int yylex(void);
extern FILE *yyin;

void yyerror(const char *msg);

#line 84 "build/parser.tab.c"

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
  YYSYMBOL_PROGRAM = 3,                    /* PROGRAM  */
  YYSYMBOL_VAR = 4,                        /* VAR  */
  YYSYMBOL_BEGIN_TOK = 5,                  /* BEGIN_TOK  */
  YYSYMBOL_END = 6,                        /* END  */
  YYSYMBOL_INTEGER_TYPE = 7,               /* INTEGER_TYPE  */
  YYSYMBOL_BOOLEAN_TYPE = 8,               /* BOOLEAN_TYPE  */
  YYSYMBOL_IF = 9,                         /* IF  */
  YYSYMBOL_THEN = 10,                      /* THEN  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_WHILE = 12,                     /* WHILE  */
  YYSYMBOL_DO = 13,                        /* DO  */
  YYSYMBOL_FOR = 14,                       /* FOR  */
  YYSYMBOL_TO = 15,                        /* TO  */
  YYSYMBOL_DOWNTO = 16,                    /* DOWNTO  */
  YYSYMBOL_FUNCTION = 17,                  /* FUNCTION  */
  YYSYMBOL_PROCEDURE = 18,                 /* PROCEDURE  */
  YYSYMBOL_WRITE = 19,                     /* WRITE  */
  YYSYMBOL_WRITELN = 20,                   /* WRITELN  */
  YYSYMBOL_AND = 21,                       /* AND  */
  YYSYMBOL_OR = 22,                        /* OR  */
  YYSYMBOL_NOT = 23,                       /* NOT  */
  YYSYMBOL_MOD = 24,                       /* MOD  */
  YYSYMBOL_DIV = 25,                       /* DIV  */
  YYSYMBOL_ARGC = 26,                      /* ARGC  */
  YYSYMBOL_ARGV = 27,                      /* ARGV  */
  YYSYMBOL_ASSIGN = 28,                    /* ASSIGN  */
  YYSYMBOL_LE = 29,                        /* LE  */
  YYSYMBOL_GE = 30,                        /* GE  */
  YYSYMBOL_NEQ = 31,                       /* NEQ  */
  YYSYMBOL_EQ = 32,                        /* EQ  */
  YYSYMBOL_LT = 33,                        /* LT  */
  YYSYMBOL_GT = 34,                        /* GT  */
  YYSYMBOL_PLUS = 35,                      /* PLUS  */
  YYSYMBOL_MINUS = 36,                     /* MINUS  */
  YYSYMBOL_TIMES = 37,                     /* TIMES  */
  YYSYMBOL_SLASH = 38,                     /* SLASH  */
  YYSYMBOL_LPAREN = 39,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 40,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 41,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 42,                  /* RBRACKET  */
  YYSYMBOL_SEMI = 43,                      /* SEMI  */
  YYSYMBOL_COMMA = 44,                     /* COMMA  */
  YYSYMBOL_COLON = 45,                     /* COLON  */
  YYSYMBOL_DOT = 46,                       /* DOT  */
  YYSYMBOL_INT_LIT = 47,                   /* INT_LIT  */
  YYSYMBOL_TRUE_LIT = 48,                  /* TRUE_LIT  */
  YYSYMBOL_FALSE_LIT = 49,                 /* FALSE_LIT  */
  YYSYMBOL_ID = 50,                        /* ID  */
  YYSYMBOL_STR_LIT = 51,                   /* STR_LIT  */
  YYSYMBOL_IFX = 52,                       /* IFX  */
  YYSYMBOL_UMINUS = 53,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 54,                  /* $accept  */
  YYSYMBOL_program = 55,                   /* program  */
  YYSYMBOL_decl_list_opt = 56,             /* decl_list_opt  */
  YYSYMBOL_decl_list = 57,                 /* decl_list  */
  YYSYMBOL_decl = 58,                      /* decl  */
  YYSYMBOL_var_decl_block = 59,            /* var_decl_block  */
  YYSYMBOL_var_decl_group_list = 60,       /* var_decl_group_list  */
  YYSYMBOL_var_decl_group = 61,            /* var_decl_group  */
  YYSYMBOL_id_list = 62,                   /* id_list  */
  YYSYMBOL_type = 63,                      /* type  */
  YYSYMBOL_func_decl = 64,                 /* func_decl  */
  YYSYMBOL_proc_decl = 65,                 /* proc_decl  */
  YYSYMBOL_param_list_opt = 66,            /* param_list_opt  */
  YYSYMBOL_param_list = 67,                /* param_list  */
  YYSYMBOL_param = 68,                     /* param  */
  YYSYMBOL_block = 69,                     /* block  */
  YYSYMBOL_stmt_list_block = 70,           /* stmt_list_block  */
  YYSYMBOL_stmt_list = 71,                 /* stmt_list  */
  YYSYMBOL_stmt = 72,                      /* stmt  */
  YYSYMBOL_arg_list_opt = 73,              /* arg_list_opt  */
  YYSYMBOL_arg_list = 74,                  /* arg_list  */
  YYSYMBOL_expr = 75,                      /* expr  */
  YYSYMBOL_simple_expr = 76,               /* simple_expr  */
  YYSYMBOL_term = 77,                      /* term  */
  YYSYMBOL_factor = 78                     /* factor  */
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
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   207

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  54
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  70
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  154

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    84,    84,    93,    94,    98,    99,   112,   113,   114,
     118,   123,   124,   128,   133,   134,   138,   139,   143,   149,
     155,   156,   160,   161,   165,   170,   174,   178,   179,   183,
     185,   187,   189,   191,   193,   195,   197,   199,   201,   206,
     207,   211,   212,   216,   217,   218,   219,   220,   221,   222,
     223,   224,   228,   229,   230,   234,   235,   236,   237,   238,
     242,   243,   244,   245,   246,   247,   248,   250,   252,   253,
     255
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
  "\"end of file\"", "error", "\"invalid token\"", "PROGRAM", "VAR",
  "BEGIN_TOK", "END", "INTEGER_TYPE", "BOOLEAN_TYPE", "IF", "THEN", "ELSE",
  "WHILE", "DO", "FOR", "TO", "DOWNTO", "FUNCTION", "PROCEDURE", "WRITE",
  "WRITELN", "AND", "OR", "NOT", "MOD", "DIV", "ARGC", "ARGV", "ASSIGN",
  "LE", "GE", "NEQ", "EQ", "LT", "GT", "PLUS", "MINUS", "TIMES", "SLASH",
  "LPAREN", "RPAREN", "LBRACKET", "RBRACKET", "SEMI", "COMMA", "COLON",
  "DOT", "INT_LIT", "TRUE_LIT", "FALSE_LIT", "ID", "STR_LIT", "IFX",
  "UMINUS", "$accept", "program", "decl_list_opt", "decl_list", "decl",
  "var_decl_block", "var_decl_group_list", "var_decl_group", "id_list",
  "type", "func_decl", "proc_decl", "param_list_opt", "param_list",
  "param", "block", "stmt_list_block", "stmt_list", "stmt", "arg_list_opt",
  "arg_list", "expr", "simple_expr", "term", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-104)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
       5,   -35,    12,   -26,  -104,    44,   -29,    -7,    13,    55,
      44,  -104,  -104,  -104,  -104,  -104,   -29,  -104,   -18,    28,
      32,     4,    22,  -104,  -104,    23,    29,    24,    24,     8,
       8,    27,    33,    39,   -17,  -104,  -104,    -2,  -104,  -104,
    -104,  -104,  -104,    36,    35,    49,    47,  -104,    51,     8,
    -104,    52,     8,     8,  -104,  -104,  -104,    53,  -104,    54,
      10,    -5,  -104,    83,    66,     8,     8,     8,     8,  -104,
       4,  -104,    29,    50,    24,    56,  -104,     8,  -104,   151,
       8,     4,     8,     8,     8,     8,     8,     8,     8,     8,
       8,     8,     8,     8,     8,     8,     4,     8,    57,    59,
     165,    58,   165,    60,  -104,  -104,    29,  -104,    44,    97,
    -104,    61,    95,    10,    10,    10,    10,    10,    10,    10,
      10,    -5,    -5,  -104,  -104,  -104,  -104,  -104,   145,  -104,
       8,  -104,  -104,    64,    55,  -104,  -104,     4,     8,     8,
     165,    44,    65,  -104,   111,   125,    55,  -104,     4,     4,
      77,  -104,  -104,  -104
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     3,     0,     0,     0,     0,
       4,     5,     7,     8,     9,    14,    10,    11,     0,     0,
       0,     0,     0,     6,    12,     0,     0,    20,    20,     0,
       0,     0,     0,     0,     0,    26,    38,     0,    27,     2,
      15,    16,    17,     0,     0,     0,    21,    22,     0,     0,
      65,     0,     0,     0,    60,    61,    62,    64,    63,     0,
      43,    52,    55,     0,     0,    39,    39,     0,    39,    25,
       0,    13,     0,     0,     0,     0,    70,     0,    69,     0,
      39,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    40,
      41,     0,    29,     0,    28,    24,     0,    23,     3,     0,
      68,     0,    30,    50,    51,    47,    49,    45,    44,    46,
      48,    53,    54,    59,    58,    56,    57,    32,     0,    35,
       0,    36,    37,     0,     0,    66,    67,     0,     0,     0,
      42,     3,     0,    31,     0,     0,     0,    19,     0,     0,
       0,    33,    34,    18
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -104,  -104,  -103,  -104,    99,  -104,  -104,   105,  -104,   -66,
    -104,  -104,    94,  -104,    62,    -9,  -104,  -104,   -67,   -38,
    -104,   -28,   118,   -25,   -42
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     9,    10,    11,    12,    16,    17,    18,    43,
      13,    14,    45,    46,    47,    35,    36,    37,    38,    98,
      99,   100,    60,    61,    62
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      22,    59,    63,   104,    69,   134,   105,    76,     1,    21,
      78,    67,     4,    29,   112,     3,    30,     5,    31,    92,
      93,    15,    68,    32,    33,    79,    25,    26,   101,   127,
     103,    49,    94,    95,    50,    51,    41,    42,   146,   102,
     133,    70,   111,    19,    52,    90,    91,    53,     6,   109,
     123,   124,   125,   126,    34,    54,    55,    56,    57,    58,
      21,     7,     8,    20,    81,   121,   122,    27,    39,   128,
     143,    28,    65,    40,    44,    82,    83,    64,    66,    71,
      72,   151,   152,    84,    85,    86,    87,    88,    89,    73,
      74,    75,    80,    77,    97,   106,    96,   129,   131,   108,
     132,   136,   140,   130,    82,    83,   137,   141,   147,    23,
     144,   145,    84,    85,    86,    87,    88,    89,    82,    83,
     153,    24,    48,     0,   148,   142,    84,    85,    86,    87,
      88,    89,    82,    83,     0,     0,   107,   150,   149,   135,
      84,    85,    86,    87,    88,    89,    82,    83,     0,     0,
       0,     0,     0,     0,    84,    85,    86,    87,    88,    89,
     138,   139,     0,     0,     0,     0,    82,    83,     0,     0,
       0,     0,    82,    83,    84,    85,    86,    87,    88,    89,
      84,    85,    86,    87,    88,    89,    82,    83,     0,     0,
       0,   110,     0,     0,    84,    85,    86,    87,    88,    89,
     113,   114,   115,   116,   117,   118,   119,   120
};

static const yytype_int16 yycheck[] =
{
       9,    29,    30,    70,     6,   108,    72,    49,     3,     5,
      52,    28,     0,     9,    81,    50,    12,    43,    14,    24,
      25,    50,    39,    19,    20,    53,    44,    45,    66,    96,
      68,    23,    37,    38,    26,    27,     7,     8,   141,    67,
     106,    43,    80,    50,    36,    35,    36,    39,     4,    77,
      92,    93,    94,    95,    50,    47,    48,    49,    50,    51,
       5,    17,    18,    50,    10,    90,    91,    39,    46,    97,
     137,    39,    39,    50,    50,    21,    22,    50,    39,    43,
      45,   148,   149,    29,    30,    31,    32,    33,    34,    40,
      43,    40,    39,    41,    28,    45,    13,    40,    40,    43,
      40,    40,   130,    44,    21,    22,    11,    43,    43,    10,
     138,   139,    29,    30,    31,    32,    33,    34,    21,    22,
      43,    16,    28,    -1,    13,   134,    29,    30,    31,    32,
      33,    34,    21,    22,    -1,    -1,    74,   146,    13,    42,
      29,    30,    31,    32,    33,    34,    21,    22,    -1,    -1,
      -1,    -1,    -1,    -1,    29,    30,    31,    32,    33,    34,
      15,    16,    -1,    -1,    -1,    -1,    21,    22,    -1,    -1,
      -1,    -1,    21,    22,    29,    30,    31,    32,    33,    34,
      29,    30,    31,    32,    33,    34,    21,    22,    -1,    -1,
      -1,    40,    -1,    -1,    29,    30,    31,    32,    33,    34,
      82,    83,    84,    85,    86,    87,    88,    89
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    55,    50,     0,    43,     4,    17,    18,    56,
      57,    58,    59,    64,    65,    50,    60,    61,    62,    50,
      50,     5,    69,    58,    61,    44,    45,    39,    39,     9,
      12,    14,    19,    20,    50,    69,    70,    71,    72,    46,
      50,     7,     8,    63,    50,    66,    67,    68,    66,    23,
      26,    27,    36,    39,    47,    48,    49,    50,    51,    75,
      76,    77,    78,    75,    50,    39,    39,    28,    39,     6,
      43,    43,    45,    40,    43,    40,    78,    41,    78,    75,
      39,    10,    21,    22,    29,    30,    31,    32,    33,    34,
      35,    36,    24,    25,    37,    38,    13,    28,    73,    74,
      75,    73,    75,    73,    72,    63,    45,    68,    43,    75,
      40,    73,    72,    76,    76,    76,    76,    76,    76,    76,
      76,    77,    77,    78,    78,    78,    78,    72,    75,    40,
      44,    40,    40,    63,    56,    42,    40,    11,    15,    16,
      75,    43,    69,    72,    75,    75,    56,    43,    13,    13,
      69,    72,    72,    43
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    54,    55,    56,    56,    57,    57,    58,    58,    58,
      59,    60,    60,    61,    62,    62,    63,    63,    64,    65,
      66,    66,    67,    67,    68,    69,    70,    71,    71,    72,
      72,    72,    72,    72,    72,    72,    72,    72,    72,    73,
      73,    74,    74,    75,    75,    75,    75,    75,    75,    75,
      75,    75,    76,    76,    76,    77,    77,    77,    77,    77,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     6,     0,     1,     1,     2,     1,     1,     1,
       2,     1,     2,     4,     1,     3,     1,     1,    11,     9,
       0,     1,     1,     3,     3,     3,     1,     1,     3,     3,
       4,     6,     4,     8,     8,     4,     4,     4,     1,     0,
       1,     1,     3,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     3,     3,     1,     3,     3,     3,     3,
       1,     1,     1,     1,     1,     1,     4,     4,     3,     2,
       2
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
  case 2: /* program: PROGRAM ID SEMI decl_list_opt block DOT  */
#line 85 "src/parser.y"
        {
            Node *prog = new_program((yyvsp[-4].sval), (yyvsp[-2].list), (yyvsp[-1].node), (yylsp[-5]).first_line);
            ast_root = prog;
            (yyval.node) = prog;
        }
#line 1380 "build/parser.tab.c"
    break;

  case 3: /* decl_list_opt: %empty  */
#line 93 "src/parser.y"
                             { (yyval.list) = NULL; }
#line 1386 "build/parser.tab.c"
    break;

  case 4: /* decl_list_opt: decl_list  */
#line 94 "src/parser.y"
                              { (yyval.list) = (yyvsp[0].list); }
#line 1392 "build/parser.tab.c"
    break;

  case 5: /* decl_list: decl  */
#line 98 "src/parser.y"
                              { (yyval.list) = (yyvsp[0].list); }
#line 1398 "build/parser.tab.c"
    break;

  case 6: /* decl_list: decl_list decl  */
#line 99 "src/parser.y"
                              { 
            NodeList *tail = (yyvsp[-1].list);
            if (!tail) { (yyval.list) = (yyvsp[0].list); }
            else {
                NodeList *cur = tail;
                while (cur->next) cur = cur->next;
                cur->next = (yyvsp[0].list);
                (yyval.list) = tail;
            }
        }
#line 1413 "build/parser.tab.c"
    break;

  case 7: /* decl: var_decl_block  */
#line 112 "src/parser.y"
                              { (yyval.list) = (yyvsp[0].list); }
#line 1419 "build/parser.tab.c"
    break;

  case 8: /* decl: func_decl  */
#line 113 "src/parser.y"
                               { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1425 "build/parser.tab.c"
    break;

  case 9: /* decl: proc_decl  */
#line 114 "src/parser.y"
                               { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1431 "build/parser.tab.c"
    break;

  case 10: /* var_decl_block: VAR var_decl_group_list  */
#line 119 "src/parser.y"
        { (yyval.list) = (yyvsp[0].list); }
#line 1437 "build/parser.tab.c"
    break;

  case 11: /* var_decl_group_list: var_decl_group  */
#line 123 "src/parser.y"
                                         { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1443 "build/parser.tab.c"
    break;

  case 12: /* var_decl_group_list: var_decl_group_list var_decl_group  */
#line 124 "src/parser.y"
                                         { (yyval.list) = list_append((yyvsp[-1].list), (yyvsp[0].node)); }
#line 1449 "build/parser.tab.c"
    break;

  case 13: /* var_decl_group: id_list COLON type SEMI  */
#line 129 "src/parser.y"
        { (yyval.node) = new_var_decl((yyvsp[-3].list), (yyvsp[-1].vtype), line_num); }
#line 1455 "build/parser.tab.c"
    break;

  case 14: /* id_list: ID  */
#line 133 "src/parser.y"
                              { (yyval.list) = list_append(NULL, new_var_ref((yyvsp[0].sval), line_num)); }
#line 1461 "build/parser.tab.c"
    break;

  case 15: /* id_list: id_list COMMA ID  */
#line 134 "src/parser.y"
                              { (yyval.list) = list_append((yyvsp[-2].list), new_var_ref((yyvsp[0].sval), line_num)); }
#line 1467 "build/parser.tab.c"
    break;

  case 16: /* type: INTEGER_TYPE  */
#line 138 "src/parser.y"
                              { (yyval.vtype) = TYPE_INTEGER; }
#line 1473 "build/parser.tab.c"
    break;

  case 17: /* type: BOOLEAN_TYPE  */
#line 139 "src/parser.y"
                              { (yyval.vtype) = TYPE_BOOLEAN; }
#line 1479 "build/parser.tab.c"
    break;

  case 18: /* func_decl: FUNCTION ID LPAREN param_list_opt RPAREN COLON type SEMI decl_list_opt block SEMI  */
#line 145 "src/parser.y"
        { (yyval.node) = new_func_decl((yyvsp[-9].sval), (yyvsp[-7].list), (yyvsp[-4].vtype), (yyvsp[-2].list), (yyvsp[-1].node), line_num); }
#line 1485 "build/parser.tab.c"
    break;

  case 19: /* proc_decl: PROCEDURE ID LPAREN param_list_opt RPAREN SEMI decl_list_opt block SEMI  */
#line 151 "src/parser.y"
        { (yyval.node) = new_proc_decl((yyvsp[-7].sval), (yyvsp[-5].list), (yyvsp[-2].list), (yyvsp[-1].node), line_num); }
#line 1491 "build/parser.tab.c"
    break;

  case 20: /* param_list_opt: %empty  */
#line 155 "src/parser.y"
                              { (yyval.list) = NULL; }
#line 1497 "build/parser.tab.c"
    break;

  case 21: /* param_list_opt: param_list  */
#line 156 "src/parser.y"
                               { (yyval.list) = (yyvsp[0].list); }
#line 1503 "build/parser.tab.c"
    break;

  case 22: /* param_list: param  */
#line 160 "src/parser.y"
                              { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1509 "build/parser.tab.c"
    break;

  case 23: /* param_list: param_list SEMI param  */
#line 161 "src/parser.y"
                              { (yyval.list) = list_append((yyvsp[-2].list), (yyvsp[0].node)); }
#line 1515 "build/parser.tab.c"
    break;

  case 24: /* param: ID COLON type  */
#line 166 "src/parser.y"
        { (yyval.node) = new_param((yyvsp[-2].sval), (yyvsp[0].vtype), line_num); }
#line 1521 "build/parser.tab.c"
    break;

  case 25: /* block: BEGIN_TOK stmt_list END  */
#line 171 "src/parser.y"
        { (yyval.node) = new_block((yyvsp[-1].list), line_num); }
#line 1527 "build/parser.tab.c"
    break;

  case 26: /* stmt_list_block: block  */
#line 174 "src/parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1533 "build/parser.tab.c"
    break;

  case 27: /* stmt_list: stmt  */
#line 178 "src/parser.y"
                              { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1539 "build/parser.tab.c"
    break;

  case 28: /* stmt_list: stmt_list SEMI stmt  */
#line 179 "src/parser.y"
                              { (yyval.list) = list_append((yyvsp[-2].list), (yyvsp[0].node)); }
#line 1545 "build/parser.tab.c"
    break;

  case 29: /* stmt: ID ASSIGN expr  */
#line 184 "src/parser.y"
        { (yyval.node) = new_assign((yyvsp[-2].sval), (yyvsp[0].node), line_num); }
#line 1551 "build/parser.tab.c"
    break;

  case 30: /* stmt: IF expr THEN stmt  */
#line 186 "src/parser.y"
        { (yyval.node) = new_if((yyvsp[-2].node), (yyvsp[0].node), NULL, line_num); }
#line 1557 "build/parser.tab.c"
    break;

  case 31: /* stmt: IF expr THEN stmt ELSE stmt  */
#line 188 "src/parser.y"
        { (yyval.node) = new_if((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1563 "build/parser.tab.c"
    break;

  case 32: /* stmt: WHILE expr DO stmt  */
#line 190 "src/parser.y"
        { (yyval.node) = new_while((yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1569 "build/parser.tab.c"
    break;

  case 33: /* stmt: FOR ID ASSIGN expr TO expr DO stmt  */
#line 192 "src/parser.y"
        { (yyval.node) = new_for((yyvsp[-6].sval), (yyvsp[-4].node), (yyvsp[-2].node), 0, (yyvsp[0].node), line_num); }
#line 1575 "build/parser.tab.c"
    break;

  case 34: /* stmt: FOR ID ASSIGN expr DOWNTO expr DO stmt  */
#line 194 "src/parser.y"
        { (yyval.node) = new_for((yyvsp[-6].sval), (yyvsp[-4].node), (yyvsp[-2].node), 1, (yyvsp[0].node), line_num); }
#line 1581 "build/parser.tab.c"
    break;

  case 35: /* stmt: WRITE LPAREN arg_list_opt RPAREN  */
#line 196 "src/parser.y"
        { (yyval.node) = new_write((yyvsp[-1].list), line_num); }
#line 1587 "build/parser.tab.c"
    break;

  case 36: /* stmt: WRITELN LPAREN arg_list_opt RPAREN  */
#line 198 "src/parser.y"
        { (yyval.node) = new_writeln((yyvsp[-1].list), line_num); }
#line 1593 "build/parser.tab.c"
    break;

  case 37: /* stmt: ID LPAREN arg_list_opt RPAREN  */
#line 200 "src/parser.y"
        { (yyval.node) = new_call_stmt((yyvsp[-3].sval), (yyvsp[-1].list), line_num); }
#line 1599 "build/parser.tab.c"
    break;

  case 38: /* stmt: stmt_list_block  */
#line 202 "src/parser.y"
        { (yyval.node) = (yyvsp[0].node); }
#line 1605 "build/parser.tab.c"
    break;

  case 39: /* arg_list_opt: %empty  */
#line 206 "src/parser.y"
                              { (yyval.list) = NULL; }
#line 1611 "build/parser.tab.c"
    break;

  case 40: /* arg_list_opt: arg_list  */
#line 207 "src/parser.y"
                               { (yyval.list) = (yyvsp[0].list); }
#line 1617 "build/parser.tab.c"
    break;

  case 41: /* arg_list: expr  */
#line 211 "src/parser.y"
                              { (yyval.list) = list_append(NULL, (yyvsp[0].node)); }
#line 1623 "build/parser.tab.c"
    break;

  case 42: /* arg_list: arg_list COMMA expr  */
#line 212 "src/parser.y"
                              { (yyval.list) = list_append((yyvsp[-2].list), (yyvsp[0].node)); }
#line 1629 "build/parser.tab.c"
    break;

  case 44: /* expr: expr EQ simple_expr  */
#line 217 "src/parser.y"
                              { (yyval.node) = new_binop(OP_EQ, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1635 "build/parser.tab.c"
    break;

  case 45: /* expr: expr NEQ simple_expr  */
#line 218 "src/parser.y"
                              { (yyval.node) = new_binop(OP_NEQ, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1641 "build/parser.tab.c"
    break;

  case 46: /* expr: expr LT simple_expr  */
#line 219 "src/parser.y"
                              { (yyval.node) = new_binop(OP_LT, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1647 "build/parser.tab.c"
    break;

  case 47: /* expr: expr LE simple_expr  */
#line 220 "src/parser.y"
                              { (yyval.node) = new_binop(OP_LE, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1653 "build/parser.tab.c"
    break;

  case 48: /* expr: expr GT simple_expr  */
#line 221 "src/parser.y"
                              { (yyval.node) = new_binop(OP_GT, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1659 "build/parser.tab.c"
    break;

  case 49: /* expr: expr GE simple_expr  */
#line 222 "src/parser.y"
                              { (yyval.node) = new_binop(OP_GE, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1665 "build/parser.tab.c"
    break;

  case 50: /* expr: expr AND simple_expr  */
#line 223 "src/parser.y"
                              { (yyval.node) = new_binop(OP_AND, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1671 "build/parser.tab.c"
    break;

  case 51: /* expr: expr OR simple_expr  */
#line 224 "src/parser.y"
                              { (yyval.node) = new_binop(OP_OR, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1677 "build/parser.tab.c"
    break;

  case 53: /* simple_expr: simple_expr PLUS term  */
#line 229 "src/parser.y"
                              { (yyval.node) = new_binop(OP_ADD, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1683 "build/parser.tab.c"
    break;

  case 54: /* simple_expr: simple_expr MINUS term  */
#line 230 "src/parser.y"
                              { (yyval.node) = new_binop(OP_SUB, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1689 "build/parser.tab.c"
    break;

  case 56: /* term: term TIMES factor  */
#line 235 "src/parser.y"
                              { (yyval.node) = new_binop(OP_MUL, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1695 "build/parser.tab.c"
    break;

  case 57: /* term: term SLASH factor  */
#line 236 "src/parser.y"
                              { (yyval.node) = new_binop(OP_DIV, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1701 "build/parser.tab.c"
    break;

  case 58: /* term: term DIV factor  */
#line 237 "src/parser.y"
                              { (yyval.node) = new_binop(OP_DIV, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1707 "build/parser.tab.c"
    break;

  case 59: /* term: term MOD factor  */
#line 238 "src/parser.y"
                              { (yyval.node) = new_binop(OP_MOD, (yyvsp[-2].node), (yyvsp[0].node), line_num); }
#line 1713 "build/parser.tab.c"
    break;

  case 60: /* factor: INT_LIT  */
#line 242 "src/parser.y"
                              { (yyval.node) = new_int_lit((yyvsp[0].ival), line_num); }
#line 1719 "build/parser.tab.c"
    break;

  case 61: /* factor: TRUE_LIT  */
#line 243 "src/parser.y"
                              { (yyval.node) = new_bool_lit(1, line_num); }
#line 1725 "build/parser.tab.c"
    break;

  case 62: /* factor: FALSE_LIT  */
#line 244 "src/parser.y"
                              { (yyval.node) = new_bool_lit(0, line_num); }
#line 1731 "build/parser.tab.c"
    break;

  case 63: /* factor: STR_LIT  */
#line 245 "src/parser.y"
                              { (yyval.node) = new_str_lit((yyvsp[0].sval), line_num); }
#line 1737 "build/parser.tab.c"
    break;

  case 64: /* factor: ID  */
#line 246 "src/parser.y"
                              { (yyval.node) = new_var_ref((yyvsp[0].sval), line_num); }
#line 1743 "build/parser.tab.c"
    break;

  case 65: /* factor: ARGC  */
#line 247 "src/parser.y"
                              { (yyval.node) = new_argc_ref(line_num); }
#line 1749 "build/parser.tab.c"
    break;

  case 66: /* factor: ARGV LBRACKET expr RBRACKET  */
#line 249 "src/parser.y"
                               { (yyval.node) = new_argv_ref((yyvsp[-1].node), line_num); }
#line 1755 "build/parser.tab.c"
    break;

  case 67: /* factor: ID LPAREN arg_list_opt RPAREN  */
#line 251 "src/parser.y"
                               { (yyval.node) = new_call((yyvsp[-3].sval), (yyvsp[-1].list), line_num); }
#line 1761 "build/parser.tab.c"
    break;

  case 68: /* factor: LPAREN expr RPAREN  */
#line 252 "src/parser.y"
                              { (yyval.node) = (yyvsp[-1].node); }
#line 1767 "build/parser.tab.c"
    break;

  case 69: /* factor: MINUS factor  */
#line 254 "src/parser.y"
                               { (yyval.node) = new_unop(OP_NEG, (yyvsp[0].node), line_num); }
#line 1773 "build/parser.tab.c"
    break;

  case 70: /* factor: NOT factor  */
#line 255 "src/parser.y"
                              { (yyval.node) = new_unop(OP_NOT, (yyvsp[0].node), line_num); }
#line 1779 "build/parser.tab.c"
    break;


#line 1783 "build/parser.tab.c"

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
      yyerror (YY_("syntax error"));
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

  return yyresult;
}

#line 258 "src/parser.y"


void yyerror(const char *msg) {
    fprintf(stderr, "Erro de sintaxe na linha %d: %s\n", line_num, msg);
    exit(1);
}
