%{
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
%}

%code requires {
    #include "semantic_structures.h"
}

%define parse.trace
%define parse.error detailed


%token Tprogram
%token Tmain
%token Tend
%token Tvar
%token Tint
%token Tfloat
%token Tvoid
%token Tif
%token Telse
%token Twhile
%token Tdo
%token Tprint
%token Tread
%token Treturn

%token semicolon
%token colon
%token comma
%token assign_op
%token lbrace
%token rbrace
%token lparen
%token rparen
%token lbracket
%token rbracket

%token gt
%token lt
%token ne
%token eq
%token plus
%token minus
%token mult
%token divi

%token <str> cte_string
%token <str> cte_float
%token <str> cte_int
%token <str> id

%token unknown


%union {
    char *str;
    int type;
    IdList *ids;
}
%type <type> TYPE FuncsType
%type <type> EXPRESION EXP TERMINO FACTOR CTE
%type <type> InnerF_CALL FactorStart FactorContinuacion

%type <ids> IdList

%destructor { free($$); } <str>
%destructor { idlist_destroy($$); } <ids>
%%
PROGRAMA : {add_goto(&quadruples); 
            push_current_position(
              &pending_jumps,
              &quadruples,
              -1);} 
              Tprogram id semicolon VarsOpcional ProgramaFuncs {fill_quadruplePQ(&pending_jumps,&quadruples);} Tmain BODY Tend
    {
        printf("Function name: %s\n", $3);
        free($3);
    }
;

ProgramaFuncs
    : FUNCS ProgramaFuncs
    | %empty
    ;

EXPRESION
    : EXP
      {
          $$ = $1;
      }

    | EXP gt
      {stack_push_operator(&operator_stack, gt);}
      EXP
      {$$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter); }

    | EXP lt{stack_push_operator(&operator_stack, lt);}
      EXP{$$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}

    | EXP eq {stack_push_operator(&operator_stack, eq);}
      EXP {$$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}

    | EXP ne {stack_push_operator(&operator_stack, ne);}
      EXP {$$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);}
    ;




ASSIGN
    : id assign_op EXPRESION semicolon
      {
          char *expression_operand = NULL;
          int expression_type;

          if (pop_expression_value(&expression_operand, &expression_type,&operand_stack,&type_stack)) {

                validate_assignment($1, expression_type);

                int address = get_variable_address($1);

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

          free($1);
      }
    ;


CTE
    : cte_int
      {
          /*
           * Obtener la dirección virtual de la constante.
           */
          int address = get_constant_address($1, Tint);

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

          $$ = Tint;

          free($1);
      }

    | cte_float
 {
          /*
           * Obtener la dirección virtual de la constante.
           */
          int address = get_constant_address($1, Tfloat);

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

          $$ = Tfloat;

          free($1);
      }
    ;

STATEMENT
    : RETURN
    | ASSIGN
    | CONDITION
    | CYCLE
    | F_CALL
    | PRINT
    | READ
    | lbracket StatementInBrackets rbracket
    ;

StatementInBrackets
    : %empty
    | STATEMENT StatementInBrackets
    ;

BODY : lbrace BodyCont rbrace;

BodyCont
    : STATEMENT BodyCont
    | %empty
    ;


EXP
    : EXP plus
      {
          stack_push_operator(&operator_stack, plus);
      }
      TERMINO
      {
          $$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }

    | EXP minus
      {
          stack_push_operator(&operator_stack, minus);
      }
      TERMINO
      {
          $$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }

    | TERMINO
      {
          $$ = $1;
      }
    ;



TERMINO
    : TERMINO mult
      {
          stack_push_operator(&operator_stack, mult);
      }
      FACTOR
      {
          $$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }

    | TERMINO divi
      {
          stack_push_operator(&operator_stack, divi);
      }
      FACTOR
      {
          $$ = reduce_pending_operation(&operator_stack,&quadruples,&operand_stack,&type_stack,&temp_counter);
      }

    | FACTOR
      {
          $$ = $1;
      }
    ;

InnerF_CALL
    : id lparen
      {
          begin_function_call($1,&quadruples);
      }
      FCallInitial rparen
      {
          $$ = finish_function_call(
              &quadruples,
              &operand_stack,
              &type_stack
          );

          free($1);
      }
    ;

F_CALL : InnerF_CALL semicolon;

FCallInitial
    : FCallContinuation
    | %empty
    ;

FCallContinuation
    : EXPRESION
      {
          emit_function_parameter(
              &quadruples,
              &operand_stack,
              &type_stack
          );
      }
      FCallMultiple
    ;

FCallMultiple
    : comma FCallContinuation
    | %empty
    ;

RETURN
    : Treturn EXPRESION semicolon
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
    ;

READ
    : Tread lparen id rparen semicolon
      {
            validate_read($3);

            int address = get_variable_address($3);

            char address_str[32];

            snprintf(address_str, sizeof(address_str), "%d", address);

            quadruples_add(
                &quadruples,
                "19",//READ
                "-",
                "-",
                address_str
                );

            free($3);
      }
    ;


VarsOpcional
    : VARS
    | %empty
    ;

VARS
    : Tvar VarStart
    ;

VarStart
    : IdList colon TYPE semicolon
      {
          declare_id_list($1, $3);
          idlist_destroy($1);
      }
      VarStart

    | IdList colon TYPE semicolon
      {
          declare_id_list($1, $3);
          idlist_destroy($1);
      }
    ;

IdList
    : id
      {
          $$ = idlist_create($1);
      }

    | IdList comma id
      {
          $$ = idlist_append($1, $3);
      }
    ;

TYPE
    : Tint
      {
          $$ = Tint;
      }

    | Tfloat
      {
          $$ = Tfloat;
      }
    ;
PRINT
    : Tprint lparen PrintContenido rparen semicolon
    ;
PrintContenido
    : EXPRESION
      {
          emit_print(
              &quadruples,
              &operand_stack,
              &type_stack
          );
      }
      PrintContenidoContinuacion

    | cte_string
      {
          // Obtener direccion virtual del string.
          int address = get_string_constant_address($1);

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

          free($1);

      }
      PrintContenidoContinuacion
    ;

PrintContenidoContinuacion
    : comma PrintContenido
    | %empty
    ;

CYCLE
    : Twhile
      {push_current_position(&pending_jumps,&quadruples,0);}
      lparen EXPRESION rparen
      {
          // 2. Generar GOTOF y guardar posición pendiente.
          generate_conditional_jump($4, true);
      }
      Tdo STATEMENT
      {
          // 3. Regresar al inicio y resolver salida.
          finish_while_cycle();
      }
      semicolon

    | Tdo
      {
          // Guardar inicio del ciclo DO-WHILE.
          push_current_position(
              &pending_jumps,
              &quadruples,
              0
          );
      }
      STATEMENT Twhile lparen EXPRESION rparen
      {
          // Evaluar condición al final del ciclo.
          validate_condition($6);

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
      semicolon
    ;

CONDITION
    : Tif lparen EXPRESION rparen
      {
          generate_conditional_jump($3, true);
      }
      STATEMENT
      ConditionElse
      semicolon
    ;

ConditionElse
    : Telse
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
      STATEMENT
      {
          // Resolver GOTO: destino = final del IF-ELSE.
          fill_quadruplePQ(
              &pending_jumps,
              &quadruples
          );
      }

    | %empty
      {
          // IF sin ELSE:
          // Resolver GOTOF al siguiente cuádruplo.
          fill_quadruplePQ(
              &pending_jumps,
              &quadruples
          );
      }
    ;

FACTOR
    : lparen EXPRESION rparen
      {
          $$ = $2;
      }

    | InnerF_CALL
      {
          $$ = $1;
      }

    | FactorStart
      {
          $$ = $1;
      }
    ;

FactorStart
    : FactorContinuacion
      {
          $$ = $1;
      }

    | plus FactorContinuacion
      {
          $$ = $2;
      }

    | minus FactorContinuacion
      {
          $$ = apply_unary_minus(&quadruples,&operand_stack,&type_stack,&temp_counter);
      }
    ;

FactorContinuacion
    : id
 {
          int variable_type = get_variable_type($1);

          int address = get_variable_address($1);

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

          $$ = variable_type;

          free($1);
      }

    | CTE
      {
          $$ = $1;
      }
    ;

FUNCS
    : FuncsType id
      {
          begin_function($2, $1);
          free($2);
      }
      lparen FuncsIDsOpcional rparen
      lbracket VarsOpcional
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
      BODY
      {emit_endproc(&quadruples);}
      rbracket semicolon
      {
          finish_function();
      }
    ;
    
FuncsType
    : Tvoid
      {
          $$ = Tvoid;
      }

    | TYPE
      {
          $$ = $1;
      }
    ;

FuncsIDsOpcional
    : FuncsIDs
    | %empty
    ;

FuncsIDs
    : id colon TYPE
      {
          declare_parameter($1, $3);
          free($1);
      }
      FuncsIDsContinuacion
    ;

FuncsIDsContinuacion
    : comma FuncsIDs
    | %empty
    ;

%%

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