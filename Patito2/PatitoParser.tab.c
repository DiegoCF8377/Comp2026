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
#line 1 "PatitoParser.y"

#include <stdio.h>
#include <stdlib.h>
#include "PatitoParser.tab.h"
#include "semantic_structures.h"
#include "semantic_cube.h"
#include "stack.h"
#include "quadruples.h"
#include <string.h>

Stack operator_stack;
Stack operand_stack;
Stack type_stack;

QuadrupleList quadruples;
static int temp_counter = 0;

PendingJumps pending_jumps;


void yyerror(const char *s);
int yylex(void);

extern FILE *yyin;
extern int yylineno;


static void generate_conditional_jump(
    int expression_type,
    bool jump_if_false
) {
    validate_condition(expression_type);

    char *condition_operand = NULL;
    int condition_type;

    if (!pop_expression_value(
        &condition_operand,
        &condition_type,
        &operand_stack,
        &type_stack
    )) {
        return;
    }

    if (jump_if_false) {
        add_gotoF(&quadruples, condition_operand);
    } else {
        add_gotoV(&quadruples, condition_operand);
    }

    // Guardar el índice del cuádruplo recién generado.
    push_current_position(
        &pending_jumps,
        &quadruples,
        -1
    );

    free(condition_operand);
}

static void finish_while_cycle(void) {

    // Guardar posición donde se generará el GOTO.
    size_t goto_position = get_current_position(&quadruples);

    // Generar salto incondicional.
    add_goto(&quadruples);

    // Resolver GOTOF.
    // Su destino será el siguiente cuádruplo.
    fill_quadruplePQ(
        &pending_jumps,
        &quadruples
    );

    // Recuperar inicio del ciclo.
    size_t loop_start;

    if (!pending_jumps_pop(
        &pending_jumps,
        &loop_start
    )) {
        fprintf(stderr, "Error: missing loop start position.\n");
        return;
    }

    // Actualizar destino del GOTO para regresar al inicio.
    char destination[32];

    snprintf(
        destination,
        sizeof(destination),
        "%zu",
        loop_start
    );

    quadruples_set_result(
        &quadruples,
        goto_position,
        destination
    );
}

#line 176 "PatitoParser.tab.c"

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

#include "PatitoParser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_Tprogram = 3,                   /* Tprogram  */
  YYSYMBOL_Tmain = 4,                      /* Tmain  */
  YYSYMBOL_Tend = 5,                       /* Tend  */
  YYSYMBOL_Tvar = 6,                       /* Tvar  */
  YYSYMBOL_Tint = 7,                       /* Tint  */
  YYSYMBOL_Tfloat = 8,                     /* Tfloat  */
  YYSYMBOL_Tvoid = 9,                      /* Tvoid  */
  YYSYMBOL_Tif = 10,                       /* Tif  */
  YYSYMBOL_Telse = 11,                     /* Telse  */
  YYSYMBOL_Twhile = 12,                    /* Twhile  */
  YYSYMBOL_Tdo = 13,                       /* Tdo  */
  YYSYMBOL_Tprint = 14,                    /* Tprint  */
  YYSYMBOL_Tread = 15,                     /* Tread  */
  YYSYMBOL_Treturn = 16,                   /* Treturn  */
  YYSYMBOL_semicolon = 17,                 /* semicolon  */
  YYSYMBOL_colon = 18,                     /* colon  */
  YYSYMBOL_comma = 19,                     /* comma  */
  YYSYMBOL_assign_op = 20,                 /* assign_op  */
  YYSYMBOL_lbrace = 21,                    /* lbrace  */
  YYSYMBOL_rbrace = 22,                    /* rbrace  */
  YYSYMBOL_lparen = 23,                    /* lparen  */
  YYSYMBOL_rparen = 24,                    /* rparen  */
  YYSYMBOL_lbracket = 25,                  /* lbracket  */
  YYSYMBOL_rbracket = 26,                  /* rbracket  */
  YYSYMBOL_gt = 27,                        /* gt  */
  YYSYMBOL_lt = 28,                        /* lt  */
  YYSYMBOL_ne = 29,                        /* ne  */
  YYSYMBOL_eq = 30,                        /* eq  */
  YYSYMBOL_plus = 31,                      /* plus  */
  YYSYMBOL_minus = 32,                     /* minus  */
  YYSYMBOL_mult = 33,                      /* mult  */
  YYSYMBOL_divi = 34,                      /* divi  */
  YYSYMBOL_cte_string = 35,                /* cte_string  */
  YYSYMBOL_cte_float = 36,                 /* cte_float  */
  YYSYMBOL_cte_int = 37,                   /* cte_int  */
  YYSYMBOL_id = 38,                        /* id  */
  YYSYMBOL_unknown = 39,                   /* unknown  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_PROGRAMA = 41,                  /* PROGRAMA  */
  YYSYMBOL_42_1 = 42,                      /* $@1  */
  YYSYMBOL_43_2 = 43,                      /* $@2  */
  YYSYMBOL_ProgramaFuncs = 44,             /* ProgramaFuncs  */
  YYSYMBOL_EXPRESION = 45,                 /* EXPRESION  */
  YYSYMBOL_46_3 = 46,                      /* $@3  */
  YYSYMBOL_47_4 = 47,                      /* $@4  */
  YYSYMBOL_48_5 = 48,                      /* $@5  */
  YYSYMBOL_49_6 = 49,                      /* $@6  */
  YYSYMBOL_ASSIGN = 50,                    /* ASSIGN  */
  YYSYMBOL_CTE = 51,                       /* CTE  */
  YYSYMBOL_STATEMENT = 52,                 /* STATEMENT  */
  YYSYMBOL_StatementInBrackets = 53,       /* StatementInBrackets  */
  YYSYMBOL_BODY = 54,                      /* BODY  */
  YYSYMBOL_BodyCont = 55,                  /* BodyCont  */
  YYSYMBOL_EXP = 56,                       /* EXP  */
  YYSYMBOL_57_7 = 57,                      /* $@7  */
  YYSYMBOL_58_8 = 58,                      /* $@8  */
  YYSYMBOL_TERMINO = 59,                   /* TERMINO  */
  YYSYMBOL_60_9 = 60,                      /* $@9  */
  YYSYMBOL_61_10 = 61,                     /* $@10  */
  YYSYMBOL_InnerF_CALL = 62,               /* InnerF_CALL  */
  YYSYMBOL_63_11 = 63,                     /* $@11  */
  YYSYMBOL_F_CALL = 64,                    /* F_CALL  */
  YYSYMBOL_FCallInitial = 65,              /* FCallInitial  */
  YYSYMBOL_FCallContinuation = 66,         /* FCallContinuation  */
  YYSYMBOL_67_12 = 67,                     /* $@12  */
  YYSYMBOL_FCallMultiple = 68,             /* FCallMultiple  */
  YYSYMBOL_RETURN = 69,                    /* RETURN  */
  YYSYMBOL_READ = 70,                      /* READ  */
  YYSYMBOL_VarsOpcional = 71,              /* VarsOpcional  */
  YYSYMBOL_VARS = 72,                      /* VARS  */
  YYSYMBOL_VarStart = 73,                  /* VarStart  */
  YYSYMBOL_74_13 = 74,                     /* $@13  */
  YYSYMBOL_IdList = 75,                    /* IdList  */
  YYSYMBOL_TYPE = 76,                      /* TYPE  */
  YYSYMBOL_PRINT = 77,                     /* PRINT  */
  YYSYMBOL_PrintContenido = 78,            /* PrintContenido  */
  YYSYMBOL_79_14 = 79,                     /* $@14  */
  YYSYMBOL_80_15 = 80,                     /* $@15  */
  YYSYMBOL_PrintContenidoContinuacion = 81, /* PrintContenidoContinuacion  */
  YYSYMBOL_CYCLE = 82,                     /* CYCLE  */
  YYSYMBOL_83_16 = 83,                     /* $@16  */
  YYSYMBOL_84_17 = 84,                     /* $@17  */
  YYSYMBOL_85_18 = 85,                     /* $@18  */
  YYSYMBOL_86_19 = 86,                     /* $@19  */
  YYSYMBOL_87_20 = 87,                     /* $@20  */
  YYSYMBOL_CONDITION = 88,                 /* CONDITION  */
  YYSYMBOL_89_21 = 89,                     /* $@21  */
  YYSYMBOL_ConditionElse = 90,             /* ConditionElse  */
  YYSYMBOL_91_22 = 91,                     /* $@22  */
  YYSYMBOL_FACTOR = 92,                    /* FACTOR  */
  YYSYMBOL_FactorStart = 93,               /* FactorStart  */
  YYSYMBOL_FactorContinuacion = 94,        /* FactorContinuacion  */
  YYSYMBOL_FUNCS = 95,                     /* FUNCS  */
  YYSYMBOL_96_23 = 96,                     /* $@23  */
  YYSYMBOL_97_24 = 97,                     /* $@24  */
  YYSYMBOL_98_25 = 98,                     /* $@25  */
  YYSYMBOL_FuncsType = 99,                 /* FuncsType  */
  YYSYMBOL_FuncsIDsOpcional = 100,         /* FuncsIDsOpcional  */
  YYSYMBOL_FuncsIDs = 101,                 /* FuncsIDs  */
  YYSYMBOL_102_26 = 102,                   /* $@26  */
  YYSYMBOL_FuncsIDsContinuacion = 103      /* FuncsIDsContinuacion  */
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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   138

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  64
/* YYNRULES -- Number of rules.  */
#define YYNRULES  101
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  178

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   294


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
      35,    36,    37,    38,    39
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   171,   171,   176,   171,   184,   185,   189,   195,   194,
     199,   199,   202,   202,   205,   205,   213,   245,   279,   315,
     316,   317,   318,   319,   320,   321,   322,   326,   327,   330,
     333,   334,   340,   339,   349,   348,   357,   367,   366,   376,
     375,   384,   392,   391,   407,   410,   411,   416,   415,   427,
     428,   432,   454,   478,   479,   483,   488,   487,   494,   502,
     507,   514,   519,   525,   529,   528,   539,   538,   568,   569,
     574,   576,   581,   573,   588,   597,   587,   647,   646,   657,
     656,   685,   697,   702,   707,   714,   719,   724,   731,   758,
     766,   772,   784,   765,   792,   797,   804,   805,   810,   809,
     818,   819
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "Tprogram", "Tmain", "Tend",
  "Tvar", "Tint", "Tfloat", "Tvoid", "Tif", "Telse", "Twhile", "Tdo",
  "Tprint", "Tread", "Treturn", "semicolon", "colon", "comma", "assign_op",
  "lbrace", "rbrace", "lparen", "rparen", "lbracket", "rbracket", "gt",
  "lt", "ne", "eq", "plus", "minus", "mult", "divi", "cte_string",
  "cte_float", "cte_int", "id", "unknown", "$accept", "PROGRAMA", "$@1",
  "$@2", "ProgramaFuncs", "EXPRESION", "$@3", "$@4", "$@5", "$@6",
  "ASSIGN", "CTE", "STATEMENT", "StatementInBrackets", "BODY", "BodyCont",
  "EXP", "$@7", "$@8", "TERMINO", "$@9", "$@10", "InnerF_CALL", "$@11",
  "F_CALL", "FCallInitial", "FCallContinuation", "$@12", "FCallMultiple",
  "RETURN", "READ", "VarsOpcional", "VARS", "VarStart", "$@13", "IdList",
  "TYPE", "PRINT", "PrintContenido", "$@14", "$@15",
  "PrintContenidoContinuacion", "CYCLE", "$@16", "$@17", "$@18", "$@19",
  "$@20", "CONDITION", "$@21", "ConditionElse", "$@22", "FACTOR",
  "FactorStart", "FactorContinuacion", "FUNCS", "$@23", "$@24", "$@25",
  "FuncsType", "FuncsIDsOpcional", "FuncsIDs", "$@26",
  "FuncsIDsContinuacion", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-98)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-57)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -98,    11,    38,   -98,   -19,    13,    32,    21,    25,   -98,
     -98,   -98,    17,   -98,   -98,   -98,   -98,   -98,    25,    33,
      48,    39,    66,   -98,   -98,    61,   -98,    58,    57,    43,
       2,    77,    45,    21,    62,   -98,   -98,    63,    64,    26,
       2,     8,   -98,     2,    67,    71,   -98,   -98,   -98,   -98,
     -98,   -98,   -98,    72,    60,   -98,   -98,    26,    68,     2,
      16,    54,    26,     7,     7,   -98,   -98,    70,    78,   -98,
     -23,    27,   -98,   -98,   -98,   -98,     2,    74,    26,   -98,
     -98,   -98,   -98,    48,    73,    80,    26,    84,   -98,   -98,
      81,    82,    83,   -98,   -98,   -98,   -98,   -98,   -98,   -98,
     -98,   -98,   -98,   -98,   -98,   -98,   -98,    85,    26,   -98,
      32,   -98,    86,    88,    89,    89,    92,    95,   -98,    26,
      26,    26,    26,    26,    26,    26,    26,   -98,   -98,    90,
     -98,    94,   -98,     2,   -98,    26,    16,   -98,   -98,   -98,
     -98,    35,    35,    35,    35,    27,    27,   -98,   -98,    96,
     -98,    45,   -98,    58,   105,   104,    97,   -98,    26,   -98,
     -98,   -98,   -98,   101,     2,   -98,   -98,    75,     2,   -98,
     -98,   102,   103,   -98,   106,   -98,   -98,   -98
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     0,     1,     0,     0,    54,     0,     6,    53,
      59,    55,     0,    61,    62,    94,     3,    95,     6,     0,
       0,     0,     0,     5,    90,     0,    60,     0,     0,    58,
      31,     0,    97,     0,     0,    70,    74,     0,     0,     0,
      27,     0,    20,    31,     0,     0,    23,    19,    25,    24,
      22,    21,     4,     0,     0,    96,    57,     0,     0,     0,
       0,     0,     0,     0,     0,    18,    17,    88,     0,    89,
       7,    36,    83,    41,    84,    85,    27,     0,     0,    42,
      30,    29,    44,     0,     0,     0,     0,     0,    66,    64,
       0,     0,     0,    88,    86,    87,    51,     8,    10,    14,
      12,    32,    34,    37,    39,    28,    26,     0,    46,    98,
      54,    77,     0,     0,    69,    69,     0,     0,    82,     0,
       0,     0,     0,     0,     0,     0,     0,    16,    47,     0,
      45,   101,    91,     0,    71,     0,     0,    67,    65,    63,
      52,     9,    11,    15,    13,    33,    35,    38,    40,    50,
      43,     0,    99,     0,    81,     0,     0,    68,     0,    48,
     100,    92,    79,     0,     0,    75,    49,     0,     0,    78,
      72,     0,     0,    80,     0,    76,    93,    73
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -98,   -98,   -98,   -98,    79,   -36,   -98,   -98,   -98,   -98,
     -98,   -98,   -39,    50,   -29,    87,   -97,   -98,   -98,   -55,
     -98,   -98,   -30,   -98,   -98,   -98,   -31,   -98,   -98,   -98,
     -98,    18,   -98,    98,   -98,   -98,   -18,   -98,    -4,   -98,
     -98,    20,   -98,   -98,   -98,   -98,   -98,   -98,   -98,   -98,
     -98,   -98,   -52,   -98,    12,   -98,   -98,   -98,   -98,   -98,
     -98,   -15,   -98,   -98
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,    22,    16,    89,   119,   120,   122,   121,
      42,    69,    43,    77,    31,    44,    70,   123,   124,    71,
     125,   126,    72,   108,    46,   129,   130,   149,   159,    47,
      48,     8,     9,    11,    33,    12,    17,    49,    90,   115,
     114,   137,    50,    58,   155,   174,    59,   171,    51,   133,
     163,   168,    73,    74,    75,    18,    28,   153,   167,    19,
      54,    55,   131,   152
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      45,    76,    25,    68,    97,    98,    99,   100,   101,   102,
      45,     3,    34,    45,    35,    36,    37,    38,    39,     5,
      87,    85,   141,   142,   143,   144,    92,    40,    78,    45,
       6,    79,    13,    14,    15,    20,    21,    76,     7,    62,
      41,     4,   107,    65,    66,    93,    45,    63,    64,    62,
     112,    88,    65,    66,    67,    13,    14,    63,    64,    10,
     103,   104,    65,    66,    67,   109,   101,   102,   145,   146,
      27,    24,   128,   147,   148,    94,    95,    26,    29,    30,
      32,   -56,    52,    53,    84,    57,    60,    61,    82,    81,
      83,    86,    91,    79,   154,    96,   113,    23,   110,   156,
     106,   172,   127,    45,   111,   116,   117,   118,   136,   139,
     134,   135,   140,   151,   150,   158,   162,   164,   169,   175,
     176,   165,   128,   177,   161,   170,   105,   166,   132,   173,
      80,    56,   157,     0,    45,   138,   160,     0,    45
};

static const yytype_int16 yycheck[] =
{
      30,    40,    20,    39,    27,    28,    29,    30,    31,    32,
      40,     0,    10,    43,    12,    13,    14,    15,    16,    38,
      59,    57,   119,   120,   121,   122,    62,    25,    20,    59,
      17,    23,     7,     8,     9,    18,    19,    76,     6,    23,
      38,     3,    78,    36,    37,    38,    76,    31,    32,    23,
      86,    35,    36,    37,    38,     7,     8,    31,    32,    38,
      33,    34,    36,    37,    38,    83,    31,    32,   123,   124,
       4,    38,   108,   125,   126,    63,    64,    38,    17,    21,
      23,    38,     5,    38,    24,    23,    23,    23,    17,    22,
      18,    23,    38,    23,   133,    17,    12,    18,    25,   135,
      26,    26,    17,   133,    24,    24,    24,    24,    19,    17,
      24,    23,    17,    19,    24,    19,    11,    13,    17,    17,
      17,    24,   158,    17,   153,   164,    76,   158,   110,   168,
      43,    33,   136,    -1,   164,   115,   151,    -1,   168
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    41,    42,     0,     3,    38,    17,     6,    71,    72,
      38,    73,    75,     7,     8,     9,    44,    76,    95,    99,
      18,    19,    43,    44,    38,    76,    38,     4,    96,    17,
      21,    54,    23,    74,    10,    12,    13,    14,    15,    16,
      25,    38,    50,    52,    55,    62,    64,    69,    70,    77,
      82,    88,     5,    38,   100,   101,    73,    23,    83,    86,
      23,    23,    23,    31,    32,    36,    37,    38,    45,    51,
      56,    59,    62,    92,    93,    94,    52,    53,    20,    23,
      55,    22,    17,    18,    24,    45,    23,    52,    35,    45,
      78,    38,    45,    38,    94,    94,    17,    27,    28,    29,
      30,    31,    32,    33,    34,    53,    26,    45,    63,    76,
      25,    24,    45,    12,    80,    79,    24,    24,    24,    46,
      47,    49,    48,    57,    58,    60,    61,    17,    45,    65,
      66,   102,    71,    89,    24,    23,    19,    81,    81,    17,
      17,    56,    56,    56,    56,    59,    59,    92,    92,    67,
      24,    19,   103,    97,    52,    84,    45,    78,    19,    68,
     101,    54,    11,    90,    13,    24,    66,    98,    91,    17,
      52,    87,    26,    52,    85,    17,    17,    17
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    42,    43,    41,    44,    44,    45,    46,    45,
      47,    45,    48,    45,    49,    45,    50,    51,    51,    52,
      52,    52,    52,    52,    52,    52,    52,    53,    53,    54,
      55,    55,    57,    56,    58,    56,    56,    60,    59,    61,
      59,    59,    63,    62,    64,    65,    65,    67,    66,    68,
      68,    69,    70,    71,    71,    72,    74,    73,    73,    75,
      75,    76,    76,    77,    79,    78,    80,    78,    81,    81,
      83,    84,    85,    82,    86,    87,    82,    89,    88,    91,
      90,    90,    92,    92,    92,    93,    93,    93,    94,    94,
      96,    97,    98,    95,    99,    99,   100,   100,   102,   101,
     103,   103
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,    10,     2,     0,     1,     0,     4,
       0,     4,     0,     4,     0,     4,     4,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     0,     2,     3,
       2,     0,     0,     4,     0,     4,     1,     0,     4,     0,
       4,     1,     0,     5,     2,     1,     0,     0,     3,     2,
       0,     3,     5,     1,     0,     2,     0,     6,     4,     1,
       3,     1,     1,     5,     0,     3,     0,     3,     2,     0,
       0,     0,     0,    10,     0,     0,     9,     0,     8,     0,
       3,     0,     3,     1,     1,     1,     2,     2,     1,     1,
       0,     0,     0,    13,     1,     1,     1,     0,     0,     5,
       2,     0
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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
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
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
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
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_cte_string: /* cte_string  */
#line 168 "PatitoParser.y"
            { free(((*yyvaluep).str)); }
#line 1345 "PatitoParser.tab.c"
        break;

    case YYSYMBOL_cte_float: /* cte_float  */
#line 168 "PatitoParser.y"
            { free(((*yyvaluep).str)); }
#line 1351 "PatitoParser.tab.c"
        break;

    case YYSYMBOL_cte_int: /* cte_int  */
#line 168 "PatitoParser.y"
            { free(((*yyvaluep).str)); }
#line 1357 "PatitoParser.tab.c"
        break;

    case YYSYMBOL_id: /* id  */
#line 168 "PatitoParser.y"
            { free(((*yyvaluep).str)); }
#line 1363 "PatitoParser.tab.c"
        break;

    case YYSYMBOL_IdList: /* IdList  */
#line 169 "PatitoParser.y"
            { idlist_destroy(((*yyvaluep).ids)); }
#line 1369 "PatitoParser.tab.c"
        break;

      default:
        break;
    }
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

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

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
  case 2: /* $@1: %empty  */
#line 171 "PatitoParser.y"
           {add_goto(&quadruples); 
            push_current_position(
              &pending_jumps,
              &quadruples,
              -1);}
#line 1646 "PatitoParser.tab.c"
    break;

  case 3: /* $@2: %empty  */
#line 176 "PatitoParser.y"
                                                               {fill_quadruplePQ(&pending_jumps,&quadruples);}
#line 1652 "PatitoParser.tab.c"
    break;

  case 4: /* PROGRAMA: $@1 Tprogram id semicolon VarsOpcional ProgramaFuncs $@2 Tmain BODY Tend  */
#line 177 "PatitoParser.y"
    {
        printf("Function name: %s\n", (yyvsp[-7].str));
        free((yyvsp[-7].str));
    }
#line 1661 "PatitoParser.tab.c"
    break;

  case 7: /* EXPRESION: EXP  */
#line 190 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 1669 "PatitoParser.tab.c"
    break;

  case 8: /* $@3: %empty  */
#line 195 "PatitoParser.y"
      {stack_push_operator(&operator_stack, gt);}
#line 1675 "PatitoParser.tab.c"
    break;

  case 9: /* EXPRESION: EXP gt $@3 EXP  */
#line 197 "PatitoParser.y"
      {(yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter); }
#line 1681 "PatitoParser.tab.c"
    break;

  case 10: /* $@4: %empty  */
#line 199 "PatitoParser.y"
            {stack_push_operator(&operator_stack, lt);}
#line 1687 "PatitoParser.tab.c"
    break;

  case 11: /* EXPRESION: EXP lt $@4 EXP  */
#line 200 "PatitoParser.y"
         {(yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}
#line 1693 "PatitoParser.tab.c"
    break;

  case 12: /* $@5: %empty  */
#line 202 "PatitoParser.y"
             {stack_push_operator(&operator_stack, eq);}
#line 1699 "PatitoParser.tab.c"
    break;

  case 13: /* EXPRESION: EXP eq $@5 EXP  */
#line 203 "PatitoParser.y"
          {(yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}
#line 1705 "PatitoParser.tab.c"
    break;

  case 14: /* $@6: %empty  */
#line 205 "PatitoParser.y"
             {stack_push_operator(&operator_stack, ne);}
#line 1711 "PatitoParser.tab.c"
    break;

  case 15: /* EXPRESION: EXP ne $@6 EXP  */
#line 206 "PatitoParser.y"
          {(yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}
#line 1717 "PatitoParser.tab.c"
    break;

  case 16: /* ASSIGN: id assign_op EXPRESION semicolon  */
#line 214 "PatitoParser.y"
      {
          char *expression_operand = NULL;
          int expression_type;

          if (pop_expression_value(&expression_operand, &expression_type,&operand_stack,&type_stack)) {

                validate_assignment((yyvsp[-3].str), expression_type);

                int address = get_variable_address((yyvsp[-3].str));

                char address_str[32];

                snprintf(address_str, sizeof(address_str), "%d", address);

                quadruples_add(
                    &quadruples,
                    "1",//=
                    expression_operand,
                    "-",
                    address_str
                );

                free(expression_operand);
          }

          free((yyvsp[-3].str));
      }
#line 1749 "PatitoParser.tab.c"
    break;

  case 17: /* CTE: cte_int  */
#line 246 "PatitoParser.y"
      {
          /*
           * Obtener la dirección virtual de la constante.
           */
          int address = get_constant_address((yyvsp[0].str), Tint);

          char address_str[32];

          /*
           * Convertir la dirección a string.
           */
          snprintf(
              address_str,
              sizeof(address_str),
              "%d",
              address
          );

          /*
           * Guardar dirección y tipo en las pilas.
           */
          push_expression_value(
              address_str,
              Tint,
              &operand_stack,
              &type_stack
          );

          (yyval.type) = Tint;

          free((yyvsp[0].str));
      }
#line 1786 "PatitoParser.tab.c"
    break;

  case 18: /* CTE: cte_float  */
#line 280 "PatitoParser.y"
 {
          /*
           * Obtener la dirección virtual de la constante.
           */
          int address = get_constant_address((yyvsp[0].str), Tfloat);

          char address_str[32];

          /*
           * Convertir la dirección a string.
           */
          snprintf(
              address_str,
              sizeof(address_str),
              "%d",
              address
          );

          /*
           * Guardar dirección y tipo en las pilas.
           */
          push_expression_value(
              address_str,
              Tfloat,
              &operand_stack,
              &type_stack
          );

          (yyval.type) = Tfloat;

          free((yyvsp[0].str));
      }
#line 1823 "PatitoParser.tab.c"
    break;

  case 32: /* $@7: %empty  */
#line 340 "PatitoParser.y"
      {
          stack_push_operator(&operator_stack, plus);
      }
#line 1831 "PatitoParser.tab.c"
    break;

  case 33: /* EXP: EXP plus $@7 TERMINO  */
#line 344 "PatitoParser.y"
      {
          (yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
#line 1839 "PatitoParser.tab.c"
    break;

  case 34: /* $@8: %empty  */
#line 349 "PatitoParser.y"
      {
          stack_push_operator(&operator_stack, minus);
      }
#line 1847 "PatitoParser.tab.c"
    break;

  case 35: /* EXP: EXP minus $@8 TERMINO  */
#line 353 "PatitoParser.y"
      {
          (yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
#line 1855 "PatitoParser.tab.c"
    break;

  case 36: /* EXP: TERMINO  */
#line 358 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 1863 "PatitoParser.tab.c"
    break;

  case 37: /* $@9: %empty  */
#line 367 "PatitoParser.y"
      {
          stack_push_operator(&operator_stack, mult);
      }
#line 1871 "PatitoParser.tab.c"
    break;

  case 38: /* TERMINO: TERMINO mult $@9 FACTOR  */
#line 371 "PatitoParser.y"
      {
          (yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
#line 1879 "PatitoParser.tab.c"
    break;

  case 39: /* $@10: %empty  */
#line 376 "PatitoParser.y"
      {
          stack_push_operator(&operator_stack, divi);
      }
#line 1887 "PatitoParser.tab.c"
    break;

  case 40: /* TERMINO: TERMINO divi $@10 FACTOR  */
#line 380 "PatitoParser.y"
      {
          (yyval.type) = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
#line 1895 "PatitoParser.tab.c"
    break;

  case 41: /* TERMINO: FACTOR  */
#line 385 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 1903 "PatitoParser.tab.c"
    break;

  case 42: /* $@11: %empty  */
#line 392 "PatitoParser.y"
      {
          begin_function_call((yyvsp[-1].str),&quadruples);
      }
#line 1911 "PatitoParser.tab.c"
    break;

  case 43: /* InnerF_CALL: id lparen $@11 FCallInitial rparen  */
#line 396 "PatitoParser.y"
      {
          (yyval.type) = finish_function_call(
              &quadruples,
              &operand_stack,
              &type_stack
          );

          free((yyvsp[-4].str));
      }
#line 1925 "PatitoParser.tab.c"
    break;

  case 47: /* $@12: %empty  */
#line 416 "PatitoParser.y"
      {
          emit_function_parameter(
              &quadruples,
              &operand_stack,
              &type_stack
          );
      }
#line 1937 "PatitoParser.tab.c"
    break;

  case 51: /* RETURN: Treturn EXPRESION semicolon  */
#line 433 "PatitoParser.y"
      {
          char *operand = NULL;
          int expression_type;

          if (pop_expression_value(&operand, &expression_type,&operand_stack,&type_stack)) {
              validate_return(expression_type);

              quadruples_add(
                  &quadruples,
                  "15",//Return
                  operand,
                  "-",
                  "-"
              );

              free(operand);
          }
      }
#line 1960 "PatitoParser.tab.c"
    break;

  case 52: /* READ: Tread lparen id rparen semicolon  */
#line 455 "PatitoParser.y"
      {
            validate_read((yyvsp[-2].str));

            int address = get_variable_address((yyvsp[-2].str));

            char address_str[32];

            snprintf(address_str, sizeof(address_str), "%d", address);

            quadruples_add(
                &quadruples,
                "19",//READ
                "-",
                "-",
                address_str
                );

            free((yyvsp[-2].str));
      }
#line 1984 "PatitoParser.tab.c"
    break;

  case 56: /* $@13: %empty  */
#line 488 "PatitoParser.y"
      {
          declare_id_list((yyvsp[-3].ids), (yyvsp[-1].type));
          idlist_destroy((yyvsp[-3].ids));
      }
#line 1993 "PatitoParser.tab.c"
    break;

  case 58: /* VarStart: IdList colon TYPE semicolon  */
#line 495 "PatitoParser.y"
      {
          declare_id_list((yyvsp[-3].ids), (yyvsp[-1].type));
          idlist_destroy((yyvsp[-3].ids));
      }
#line 2002 "PatitoParser.tab.c"
    break;

  case 59: /* IdList: id  */
#line 503 "PatitoParser.y"
      {
          (yyval.ids) = idlist_create((yyvsp[0].str));
      }
#line 2010 "PatitoParser.tab.c"
    break;

  case 60: /* IdList: IdList comma id  */
#line 508 "PatitoParser.y"
      {
          (yyval.ids) = idlist_append((yyvsp[-2].ids), (yyvsp[0].str));
      }
#line 2018 "PatitoParser.tab.c"
    break;

  case 61: /* TYPE: Tint  */
#line 515 "PatitoParser.y"
      {
          (yyval.type) = Tint;
      }
#line 2026 "PatitoParser.tab.c"
    break;

  case 62: /* TYPE: Tfloat  */
#line 520 "PatitoParser.y"
      {
          (yyval.type) = Tfloat;
      }
#line 2034 "PatitoParser.tab.c"
    break;

  case 64: /* $@14: %empty  */
#line 529 "PatitoParser.y"
      {
          emit_print(
              &quadruples,
              &operand_stack,
              &type_stack
          );
      }
#line 2046 "PatitoParser.tab.c"
    break;

  case 66: /* $@15: %empty  */
#line 539 "PatitoParser.y"
      {
          // Obtener direccion virtual del string.
          int address = get_string_constant_address((yyvsp[0].str));

          char address_str[32];

          snprintf(
              address_str,
              sizeof(address_str),
              "%d",
              address
          );

          // Generar cuádruplo PRINT.
          quadruples_add(
              &quadruples,
              "20",//PRINT
              address_str,
              "-",
              "-"
          );

          free((yyvsp[0].str));

      }
#line 2076 "PatitoParser.tab.c"
    break;

  case 70: /* $@16: %empty  */
#line 574 "PatitoParser.y"
      {push_current_position(&pending_jumps,&quadruples,0);}
#line 2082 "PatitoParser.tab.c"
    break;

  case 71: /* $@17: %empty  */
#line 576 "PatitoParser.y"
      {
          // 2. Generar GOTOF y guardar posición pendiente.
          generate_conditional_jump((yyvsp[-1].type), true);
      }
#line 2091 "PatitoParser.tab.c"
    break;

  case 72: /* $@18: %empty  */
#line 581 "PatitoParser.y"
      {
          // 3. Regresar al inicio y resolver salida.
          finish_while_cycle();
      }
#line 2100 "PatitoParser.tab.c"
    break;

  case 74: /* $@19: %empty  */
#line 588 "PatitoParser.y"
      {
          // Guardar inicio del ciclo DO-WHILE.
          push_current_position(
              &pending_jumps,
              &quadruples,
              0
          );
      }
#line 2113 "PatitoParser.tab.c"
    break;

  case 75: /* $@20: %empty  */
#line 597 "PatitoParser.y"
      {
          // Evaluar condición al final del ciclo.
          validate_condition((yyvsp[-1].type));

          char *condition_operand = NULL;
          int condition_type;

          if (pop_expression_value(
              &condition_operand,
              &condition_type,
              &operand_stack,
              &type_stack
          )) {

              size_t loop_start;

              if (pending_jumps_pop(
                  &pending_jumps,
                  &loop_start
              )) {

                  size_t jump_position = add_gotoV(
                      &quadruples,
                      condition_operand
                  );

                  char destination[32];

                  snprintf(
                      destination,
                      sizeof(destination),
                      "%zu",
                      loop_start
                  );

                  quadruples_set_result(
                      &quadruples,
                      jump_position,
                      destination
                  );
              }

              free(condition_operand);
          }
      }
#line 2163 "PatitoParser.tab.c"
    break;

  case 77: /* $@21: %empty  */
#line 647 "PatitoParser.y"
      {
          generate_conditional_jump((yyvsp[-1].type), true);
      }
#line 2171 "PatitoParser.tab.c"
    break;

  case 79: /* $@22: %empty  */
#line 657 "PatitoParser.y"
      {
          // Generar salto para evitar ejecutar el ELSE.
          add_goto(&quadruples);
          // Resolver GOTOF: destino = inicio del ELSE.
          fill_quadruplePQ(
              &pending_jumps,
              &quadruples
          );



          push_current_position(
              &pending_jumps,
              &quadruples,
              -1
          );


      }
#line 2195 "PatitoParser.tab.c"
    break;

  case 80: /* ConditionElse: Telse $@22 STATEMENT  */
#line 677 "PatitoParser.y"
      {
          // Resolver GOTO: destino = final del IF-ELSE.
          fill_quadruplePQ(
              &pending_jumps,
              &quadruples
          );
      }
#line 2207 "PatitoParser.tab.c"
    break;

  case 81: /* ConditionElse: %empty  */
#line 686 "PatitoParser.y"
      {
          // IF sin ELSE:
          // Resolver GOTOF al siguiente cuádruplo.
          fill_quadruplePQ(
              &pending_jumps,
              &quadruples
          );
      }
#line 2220 "PatitoParser.tab.c"
    break;

  case 82: /* FACTOR: lparen EXPRESION rparen  */
#line 698 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[-1].type);
      }
#line 2228 "PatitoParser.tab.c"
    break;

  case 83: /* FACTOR: InnerF_CALL  */
#line 703 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2236 "PatitoParser.tab.c"
    break;

  case 84: /* FACTOR: FactorStart  */
#line 708 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2244 "PatitoParser.tab.c"
    break;

  case 85: /* FactorStart: FactorContinuacion  */
#line 715 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2252 "PatitoParser.tab.c"
    break;

  case 86: /* FactorStart: plus FactorContinuacion  */
#line 720 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2260 "PatitoParser.tab.c"
    break;

  case 87: /* FactorStart: minus FactorContinuacion  */
#line 725 "PatitoParser.y"
      {
          (yyval.type) = apply_unary_minus(&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
#line 2268 "PatitoParser.tab.c"
    break;

  case 88: /* FactorContinuacion: id  */
#line 732 "PatitoParser.y"
 {
          int variable_type = get_variable_type((yyvsp[0].str));

          int address = get_variable_address((yyvsp[0].str));

          char address_str[32];

          snprintf(
              address_str,
              sizeof(address_str),
              "%d",
              address
          );

          push_expression_value(
              address_str,
              variable_type,
              &operand_stack,
              &type_stack
          );

          (yyval.type) = variable_type;

          free((yyvsp[0].str));
      }
#line 2298 "PatitoParser.tab.c"
    break;

  case 89: /* FactorContinuacion: CTE  */
#line 759 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2306 "PatitoParser.tab.c"
    break;

  case 90: /* $@23: %empty  */
#line 766 "PatitoParser.y"
      {
          begin_function((yyvsp[0].str), (yyvsp[-1].type));
          free((yyvsp[0].str));
      }
#line 2315 "PatitoParser.tab.c"
    break;

  case 91: /* $@24: %empty  */
#line 772 "PatitoParser.y"
      {
          /*
           * Guardar el índice del primer cuádruplo
           * del cuerpo de la función.
           */
          if (semantic_context.current_function != NULL) {

              semantic_context.current_function->start_quad =
                  (int)get_current_position(&quadruples);
          }
      }
#line 2331 "PatitoParser.tab.c"
    break;

  case 92: /* $@25: %empty  */
#line 784 "PatitoParser.y"
      {emit_endproc(&quadruples);}
#line 2337 "PatitoParser.tab.c"
    break;

  case 93: /* FUNCS: FuncsType id $@23 lparen FuncsIDsOpcional rparen lbracket VarsOpcional $@24 BODY $@25 rbracket semicolon  */
#line 786 "PatitoParser.y"
      {
          finish_function();
      }
#line 2345 "PatitoParser.tab.c"
    break;

  case 94: /* FuncsType: Tvoid  */
#line 793 "PatitoParser.y"
      {
          (yyval.type) = Tvoid;
      }
#line 2353 "PatitoParser.tab.c"
    break;

  case 95: /* FuncsType: TYPE  */
#line 798 "PatitoParser.y"
      {
          (yyval.type) = (yyvsp[0].type);
      }
#line 2361 "PatitoParser.tab.c"
    break;

  case 98: /* $@26: %empty  */
#line 810 "PatitoParser.y"
      {
          declare_parameter((yyvsp[-2].str), (yyvsp[0].type));
          free((yyvsp[-2].str));
      }
#line 2370 "PatitoParser.tab.c"
    break;


#line 2374 "PatitoParser.tab.c"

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
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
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
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 822 "PatitoParser.y"


void yyerror(const char *s) {
    fprintf(stderr,
        "[SYNTAX ERROR] Line %d: %s\n",
        yylineno,
        s
    );
}

int main(int argc, char **argv) {

    if (argc < 2) {
        printf("Usage: %s <source_file>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");

    if (!input) {
        perror("Error opening source file");
        return 1;
    }

    yyin = input;
    
    stack_init(&operator_stack, 20);
    stack_init(&operand_stack, 20);
    stack_init(&type_stack, 20);

    quadruples_init(&quadruples, 100);

    pending_jumps_init(&pending_jumps, 20);

    init_semantic_cube();
    init_semantic_context();

    yydebug = 0;

    int result = yyparse();

    if (result == 0 && semantic_context.semantic_errors == 0) {
        printf("\nCompilation successful!\n");
    } else {
        printf("\nCompilation failed.\n");
        printf("Semantic errors: %d\n",
            semantic_context.semantic_errors);
    }

    fclose(input);

    FILE *output = fopen("compiler_output.txt", "w");

    if (output == NULL) {
        perror("Error al crear el archivo");
        return EXIT_FAILURE;
    }
    print_constant_table(output);
    quadruples_print(&quadruples, output);

    fclose(output);
    
    printf("\nGENERATED QUADRUPLES:\n");
    quadruples_print(&quadruples, stdout);

    stack_destroy(&operator_stack);
    stack_destroy(&operand_stack);
    stack_destroy(&type_stack);

    pending_jumps_destroy(&pending_jumps);
    
    quadruples_destroy(&quadruples);
    
    return (result != 0 || semantic_context.semantic_errors > 0);
}
