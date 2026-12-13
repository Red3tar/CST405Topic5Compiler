/* =========================================================================
 *  TOPIC 5 · Compiling Control Flow — Decisions
 * FILE: semantic.c   —   Phase 3 — Semantic analysis
 * -------------------------------------------------------------------------
 * THE PIPELINE, AND WHERE THIS FILE SITS IN IT
 *   scanner -> parser -> ast -> semantic -> tac -> codegen
 *                               ^^^^^^^^  this file
 *
 * WHAT IS NEW IN TOPIC 5
 *   • NODE_IF checked: condition + then branch + optional else branch;
 *     nested ifs and else-if chains are handled by plain recursion
 *   • Logical operators &&, ||, ! checked for shape (operand count) and
 *     for constant operands that make them redundant
 *   • evalConstExpr(): compile-time evaluation of conditions (with
 *     short-circuit rules) → warnings for always-true / always-false
 *     conditions, i.e. dead branches
 *   • Division by a constant zero reported as an error
 *   • NODE_SWITCH checked: one default at most, no duplicate case values,
 *     one scope for the whole switch body
 *   • `break` is now also valid inside a switch
 *
 * WHAT COMES NEXT
 *   Topic 6 adds no new syntax: it measures, documents and hardens what you have.
 *
 * YOUR TASK
 *   Everything below marked  TODO (Topic 5)  is yours to write.
 *   Everything else already works — it is the Topic 4 compiler you
 *   have already built and tested.  Do not rewrite it; extend it.
 * ========================================================================= */

/* SEMANTIC ANALYSIS IMPLEMENTATION - WITH FUNCTION SUPPORT
 * Performs semantic checks on the Abstract Syntax Tree
 * Now supports functions, scopes, parameters, control flow
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"
#include "symtab.h"
#include "trace.h"

#define MAX_FUNCTIONS 100
#define MAX_PARAMS 20
#define MAX_SCOPE_DEPTH 10

/* Function symbol table entry */
typedef struct {
    char* name;
    int paramCount;
    char* params[MAX_PARAMS];
    int paramIsArray[MAX_PARAMS];  /* Track which params are arrays */
    int isDefined;
} FunctionSymbol;

/* Scope for variables */
typedef struct {
    char* names[MAX_VARS];
    int count;
} Scope;

/* Global semantic information */
static SemanticInfo semInfo;
static FunctionSymbol functions[MAX_FUNCTIONS];
static int functionCount = 0;
static Scope scopes[MAX_SCOPE_DEPTH];
static int scopeDepth = 0;
static char* currentFunction = NULL;
static int inFunction = 0;
/* Depth of break-valid contexts: loops, and from Topic 5 also switch */
static int breakDepth = 0;

/* Initialize semantic analyzer */
void initSemantic() {
    semInfo.errorCount = 0;
    semInfo.warningCount = 0;
    scopeDepth = 0;
    breakDepth = 0;
    functionCount   = 0;
    currentFunction = NULL;
    inFunction      = 0;

    /* The built-in: print(x) */
    functions[functionCount].name       = strdup("print");
    functions[functionCount].paramCount = 1;
    functions[functionCount].isDefined  = 1;
    functionCount++;

    trace("SEMANTIC ANALYZER: initialized\n\n");
}

/* Scope management */
static void enterScope() {
    if (scopeDepth >= MAX_SCOPE_DEPTH) {
        fprintf(stderr, "SEMANTIC ERROR: Maximum scope depth exceeded\n");
        semInfo.errorCount++;
        return;
    }
    scopes[scopeDepth].count = 0;
    scopeDepth++;
}

static void exitScope() {
    if (scopeDepth > 0) {
        /* Free variable names in this scope */
        for (int i = 0; i < scopes[scopeDepth - 1].count; i++) {
            free(scopes[scopeDepth - 1].names[i]);
        }
        scopeDepth--;
    }
}

/* Print current semantic scopes for debugging */
static void printSemanticScopes() {
    trace("\n┌─────────────────────────────────────────────────────────┐\n");
    trace("│ SEMANTIC SCOPE STACK (Depth: %d)                        \n", scopeDepth);
    trace("├─────────────────────────────────────────────────────────┤\n");

    if (scopeDepth == 0) {
        trace("│ (no active scopes)                                      │\n");
    } else {
        for (int depth = 0; depth < scopeDepth; depth++) {
            if (depth == 0) {
                trace("│ Scope[%d] GLOBAL (%d variables)                        \n", depth, scopes[depth].count);
            } else {
                if (inFunction && depth == scopeDepth - 1) {
                    trace("│ Scope[%d] Function '%s' (%d variables)              \n",
                           depth, currentFunction ? currentFunction : "unknown", scopes[depth].count);
                } else {
                    trace("│ Scope[%d] LOCAL (%d variables)                         \n", depth, scopes[depth].count);
                }
            }

            if (scopes[depth].count > 0) {
                trace("│   Variables: ");
                for (int i = 0; i < scopes[depth].count; i++) {
                    trace("%s", scopes[depth].names[i]);
                    if (i < scopes[depth].count - 1) trace(", ");
                }
                trace("\n");
            } else {
                trace("│   (empty)\n");
            }
        }
    }
    trace("└─────────────────────────────────────────────────────────┘\n\n");
}

/* Add variable to current scope */
/* RESERVED IDENTIFIERS
 * The intermediate-code generator invents names of its own: temporaries
 * t0, t1, ... and labels L0, L1, ...  If a user variable had one of those
 * shapes the back end could not tell them apart, so the language reserves
 * that namespace.  Reporting it here — in the semantic analyzer, with a line
 * number — is far kinder than a mysterious wrong answer at run time. */
static int isReservedName(const char* name) {
    if (!name || !name[0]) return 0;
    if (strncmp(name, "__sw", 4) == 0) return 1;          /* switch temporaries */
    if (name[0] != 't' && name[0] != 'L') return 0;
    if (!name[1]) return 0;
    for (int i = 1; name[i]; i++)
        if (name[i] < '0' || name[i] > '9') return 0;
    return 1;
}

static void reportReserved(const char* name, int lineno) {
    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
    fprintf(stderr, "║ SEMANTIC ERROR - Reserved Identifier                      ║\n");
    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
    fprintf(stderr, "  📍 Location: Line %d\n", lineno);
    fprintf(stderr, "  ❌ Error: '%s' is reserved for the compiler's own use\n", name);
    fprintf(stderr, "  📖 Note: names of the form t0, t1, ... are three-address-code\n");
    fprintf(stderr, "           temporaries and L0, L1, ... are generated labels.\n");
    fprintf(stderr, "  💡 Suggestion: rename the variable, for example '%s_' or 'total'\n\n", name);
}

static int addVarToScope(char* name) {
    if (scopeDepth == 0) {
        fprintf(stderr, "SEMANTIC ERROR: No scope to add variable to\n");
        return -1;
    }

    Scope* currentScope = &scopes[scopeDepth - 1];

    /* Check if already declared in current scope */
    for (int i = 0; i < currentScope->count; i++) {
        if (strcmp(currentScope->names[i], name) == 0) {
            return -1;  /* Already declared in this scope */
        }
    }

    /* Add to current scope */
    if (currentScope->count >= MAX_VARS) {
        fprintf(stderr, "SEMANTIC ERROR: Too many variables in scope\n");
        return -1;
    }

    currentScope->names[currentScope->count] = strdup(name);
    currentScope->count++;
    return 0;
}

/* Add array to current scope */
static int addArrayToScope(char* name, int size) {
    if (scopeDepth == 0) {
        fprintf(stderr, "SEMANTIC ERROR: No scope to add array to\n");
        return -1;
    }

    Scope* currentScope = &scopes[scopeDepth - 1];

    /* Check if already declared in current scope */
    for (int i = 0; i < currentScope->count; i++) {
        if (strcmp(currentScope->names[i], name) == 0) {
            return -1;  /* Already declared in this scope */
        }
    }

    /* Add to current scope */
    if (currentScope->count >= MAX_VARS) {
        fprintf(stderr, "SEMANTIC ERROR: Too many variables in scope\n");
        return -1;
    }

    currentScope->names[currentScope->count] = strdup(name);
    currentScope->count++;
    return 0;
}

/* Check if variable is declared in any visible scope */
static int isVarDeclaredInScope(char* name) {
    /* Search from innermost to outermost scope */
    for (int depth = scopeDepth - 1; depth >= 0; depth--) {
        for (int i = 0; i < scopes[depth].count; i++) {
            if (strcmp(scopes[depth].names[i], name) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Function management */
static FunctionSymbol* findFunction(char* name) {
    for (int i = 0; i < functionCount; i++) {
        if (strcmp(functions[i].name, name) == 0) {
            return &functions[i];
        }
    }
    return NULL;
}

static int addFunction(char* name, int paramCount, char** params, int* paramIsArray) {
    if (functionCount >= MAX_FUNCTIONS) {
        fprintf(stderr, "SEMANTIC ERROR: Too many functions\n");
        return -1;
    }

    /* Check if function already exists */
    if (findFunction(name)) {
        fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
        fprintf(stderr, "║ SEMANTIC ERROR - Duplicate Function Definition            ║\n");
        fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
        fprintf(stderr, "  📍 Location: Function '%s'\n", name);
        fprintf(stderr, "  ❌ Error: This function is already defined elsewhere in the program\n");
        fprintf(stderr, "  💡 Suggestion: Each function can only be defined once\n");
        fprintf(stderr, "     → Option 1: Remove one of the duplicate definitions\n");
        fprintf(stderr, "     → Option 2: Rename one function: %s2(), my%s(), etc.\n", name, name);
        fprintf(stderr, "  📖 Note: If you want to use the function in multiple places,\n");
        fprintf(stderr, "     define it once and call it multiple times\n\n");
        semInfo.errorCount++;
        return -1;
    }

    functions[functionCount].name = strdup(name);
    functions[functionCount].paramCount = paramCount;
    for (int i = 0; i < paramCount; i++) {
        functions[functionCount].params[i] = strdup(params[i]);
        functions[functionCount].paramIsArray[i] = paramIsArray ? paramIsArray[i] : 0;
    }
    functions[functionCount].isDefined = 1;
    functionCount++;

    trace("  ✓ Function '%s' defined with %d parameter(s)\n", name, paramCount);
    return 0;
}

/* Count parameters in parameter list */
static int countParams(ASTNode* params, char** paramNames, int* paramIsArray) {
    if (!params) return 0;

    int count = 0;
    ASTNode* current = params;

    while (current && count < MAX_PARAMS) {
        if (current->type == NODE_PARAM) {
            paramNames[count] = current->data.param.name;
            paramIsArray[count] = 0;
            count++;
            break;
        } else if (current->type == NODE_ARRAY_DECL && current->data.array_decl.isParam) {
            paramNames[count] = current->data.array_decl.name;
            paramIsArray[count] = 1;
            count++;
            break;
        } else if (current->type == NODE_PARAM_LIST) {
            if (current->data.param_list.param) {
                if (current->data.param_list.param->type == NODE_PARAM) {
                    paramNames[count] = current->data.param_list.param->data.param.name;
                    paramIsArray[count] = 0;
                    count++;
                } else if (current->data.param_list.param->type == NODE_ARRAY_DECL) {
                    paramNames[count] = current->data.param_list.param->data.array_decl.name;
                    paramIsArray[count] = 1;
                    count++;
                } else if (current->data.param_list.param->type == NODE_PARAM_LIST) {
                    // Recursively process nested param list
                    int nestedCount = countParams(current->data.param_list.param,
                                                  &paramNames[count],
                                                  &paramIsArray[count]);
                    count += nestedCount;
                }
            }
            current = current->data.param_list.next;
        } else {
            break;
        }
    }

    return count;
}

/* Count arguments in argument list */
static int countArgs(ASTNode* args) {
    if (!args) return 0;

    if (args->type == NODE_ARG_LIST) {
        // Check if expr is also an ARG_LIST (nested)
        if (args->data.arg_list.expr && args->data.arg_list.expr->type == NODE_ARG_LIST) {
            // Nested ARG_LIST - recursively process
            return countArgs(args->data.arg_list.expr) + countArgs(args->data.arg_list.next);
        } else {
            // expr is actual expression, count it + rest
            return 1 + countArgs(args->data.arg_list.next);
        }
    } else {
        // Single argument (expression)
        return 1;
    }
}

/* Forward declarations */
static void checkExpr(ASTNode* node);
static void checkStmt(ASTNode* node);
static int addArrayToScope(char* name, int size);  /*#3*/

/* Forward declaration: checkStmt and checkStmtList are mutually recursive,
 * which is exactly what you want when the thing being checked is a tree. */
static void checkStmtList(ASTNode* node);

/* =========================================================================
 * TOPIC 5 HELPERS — Boolean values and constant conditions
 * -------------------------------------------------------------------------
 * C-minus has no separate `bool` type.  Like C, every int is usable as a
 * truth value: 0 means FALSE and any non-zero value means TRUE.  The
 * relational operators (<, >, <=, >=, ==, !=) and the logical operators
 * (&&, ||, !) always PRODUCE exactly 0 or 1.
 *
 * Because of that, the semantic phase never rejects an `if (x)` or an
 * `x && y` on type grounds — any int expression is a legal condition.
 * What it CAN do cheaply is notice when a condition is a compile-time
 * constant, because that almost always means a typo or dead code:
 *
 *     if (1)  { ... }   else { ... }   ← the else branch can never run
 *     if (x > 0 || 1)  { ... }         ← always true, the test is useless
 *
 * evalConstExpr() walks an expression tree and, if every leaf is a number
 * (or the result is decided by short-circuiting), computes its value.
 * It returns 1 and stores the value in *out when the expression is
 * constant, and returns 0 otherwise.  It mirrors the run-time semantics
 * exactly, INCLUDING short-circuit evaluation of && and ||:
 *
 *     0 && <anything>  is constant 0  even if <anything> is a variable
 *     1 || <anything>  is constant 1  even if <anything> is a variable
 * ========================================================================= */

/* Is `op` one of the three logical (Boolean) operators? */
static int isLogicalOp(char op) {
    return op == '&' || op == '|' || op == '!';
}

/* Is `op` one of the six relational operators?  ('l' = <=, 'g' = >=,
 * 'e' = ==, 'n' = !=  — see opText() in ast.c for the packed codes.) */
static int isRelationalOp(char op) {
    return op == '<' || op == '>' || op == 'l' || op == 'g' ||
           op == 'e' || op == 'n';
}

/* Try to evaluate `node` at compile time.  Returns 1 (and sets *out) when
 * the value is fully known, 0 when it depends on run-time data. */
static int evalConstExpr(ASTNode* node, int* out) {
    if (!node) return 0;

    if (node->type == NODE_NUM) {               /* a literal — trivially constant */
        *out = node->data.num;
        return 1;
    }
    if (node->type != NODE_BINOP) return 0;     /* variables, calls, arrays: unknown */

    char op = node->data.binop.op;
    int l, r;
    int lc = evalConstExpr(node->data.binop.left, &l);

    /* Unary operators have only a left operand */
    if (op == '!') { if (!lc) return 0; *out = !l;  return 1; }
    if (op == 'u') { if (!lc) return 0; *out = -l;  return 1; }

    /* Short-circuit: the left side alone can decide && and || */
    if (op == '&' && lc && l == 0) { *out = 0; return 1; }
    if (op == '|' && lc && l != 0) { *out = 1; return 1; }

    int rc = evalConstExpr(node->data.binop.right, &r);

    /* Short-circuit can also be decided by a constant RIGHT side when the
     * left side has no side effects worth keeping for the warning's sake:
     * x && 0 is always 0, x || 1 is always 1. */
    if (op == '&' && rc && r == 0) { *out = 0; return 1; }
    if (op == '|' && rc && r != 0) { *out = 1; return 1; }

    if (!lc || !rc) return 0;

    switch (op) {
        case '+': *out = l + r;  return 1;
        case '-': *out = l - r;  return 1;
        case '*': *out = l * r;  return 1;
        case '/': if (r == 0) return 0;          /* let the division check report it */
                  *out = l / r;  return 1;
        case '<': *out = l <  r; return 1;
        case '>': *out = l >  r; return 1;
        case 'l': *out = l <= r; return 1;
        case 'g': *out = l >= r; return 1;
        case 'e': *out = l == r; return 1;
        case 'n': *out = l != r; return 1;
        case '&': *out = (l != 0) && (r != 0); return 1;
        case '|': *out = (l != 0) || (r != 0); return 1;
        default:  return 0;
    }
}

/* Shared warning for a condition whose value never changes.
 * `what` names the construct ("if statement", "logical &&" ...). */
static void warnConstantCondition(const char* what, int lineno, int value) {
    fprintf(stderr, "\n⚠  WARNING (line %d): %s condition is always %s\n",
            lineno, what, value ? "TRUE" : "FALSE");
    if (value)
        fprintf(stderr, "   → the alternative path can never execute (dead code)\n\n");
    else
        fprintf(stderr, "   → the guarded code can never execute (dead code)\n\n");
    semInfo.warningCount++;
}

/* Check expression for semantic correctness */
static void checkExpr(ASTNode* node) {
    if (!node) return;

    switch(node->type) {
        case NODE_NUM:
            /* Literal numbers are always valid */
            break;

        case NODE_VAR:
            if (!isVarDeclaredInScope(node->data.name)) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - Undeclared Variable                      ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: Variable '%s' is used before being declared\n", node->data.name);
                fprintf(stderr, "  💡 Suggestion: Add a declaration before using this variable:\n");
                fprintf(stderr, "     → int %s;  (add this before line %d)\n", node->data.name, node->lineno);
                fprintf(stderr, "  📖 Note: In C-minus, all variables must be declared before use\n\n");
                semInfo.errorCount++;
            }
            break;

        case NODE_BINOP: {
            char op = node->data.binop.op;

            /* ---------------------------------------------------------
             * TOPIC 5: LOGICAL (BOOLEAN) OPERATORS  &&  ||  !
             * ---------------------------------------------------------
             * Shape rules (the parser should guarantee these, but the
             * semantic phase is the last line of defence before code
             * generation, and a NULL child there would crash the back end):
             *   &&  and  ||  are BINARY  → need a left AND a right operand
             *   !            is UNARY    → needs a left operand, no right
             * ------------------------------------------------------- */
            if (isLogicalOp(op)) {
                int binary = (op == '&' || op == '|');
                if (!node->data.binop.left || (binary && !node->data.binop.right)) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Malformed Logical Expression             ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: operator '%s' is missing an operand\n", opText(op));
                    fprintf(stderr, "  💡 Suggestion: %s\n\n",
                            binary ? "write it as  <expr> && <expr>  or  <expr> || <expr>"
                                   : "write it as  !<expr>");
                    semInfo.errorCount++;
                    break;
                }
                trace("  ✓ Logical operator '%s' (line %d)\n", opText(op), node->lineno);
            } else if (isRelationalOp(op)) {
                trace("  ✓ Relational operator '%s' (line %d)\n", opText(op), node->lineno);
            }

            /* Visit the operands — every variable inside a Boolean
             * expression must be declared, exactly as in arithmetic. */
            checkExpr(node->data.binop.left);
            if (node->data.binop.right) {  /* Unary minus and ! have no right operand */
                checkExpr(node->data.binop.right);
            }

            /* Short-circuit sanity: an operand that is a constant makes the
             * whole && / || pointless (x && 0 is always 0, x || 1 always 1).
             * Only warn on the operator itself here; a constant WHOLE
             * condition is reported by the statement that uses it. */
            if (op == '&' || op == '|') {
                int v;
                if (evalConstExpr(node->data.binop.right, &v) ||
                    evalConstExpr(node->data.binop.left,  &v)) {
                    fprintf(stderr, "\n⚠  WARNING (line %d): constant operand in logical '%s'\n",
                            node->lineno, opText(op));
                    fprintf(stderr, "   → one side never changes, so the expression may be "
                                    "partly or entirely redundant\n\n");
                    semInfo.warningCount++;
                }
            }

            /* Division by a constant zero is caught here too, since a
             * condition like (x / 0 > 1) would otherwise crash at run time. */
            if (op == '/') {
                int v;
                if (evalConstExpr(node->data.binop.right, &v) && v == 0) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Division by Zero                         ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: the divisor is the constant 0\n\n");
                    semInfo.errorCount++;
                }
            }
            break;
        }

        case NODE_FUNC_CALL: {
            FunctionSymbol* func = findFunction(node->data.func_call.name);
            if (!func) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - Undeclared Function                      ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: Function '%s()' is called but not declared\n", node->data.func_call.name);
                fprintf(stderr, "  💡 Suggestion: Make sure the function is defined before calling it\n");
                fprintf(stderr, "  📖 Example function definition:\n");
                fprintf(stderr, "     int %s(...params...) {\n", node->data.func_call.name);
                fprintf(stderr, "         // function body\n");
                fprintf(stderr, "         return value;\n");
                fprintf(stderr, "     }\n\n");
                semInfo.errorCount++;
            } else {
                int argCount = countArgs(node->data.func_call.args);
                if (argCount != func->paramCount) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Incorrect Argument Count                 ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: Function '%s()' expects %d argument(s), but got %d\n",
                            node->data.func_call.name, func->paramCount, argCount);
                    fprintf(stderr, "  💡 Suggestion: Check the function definition and match the parameters:\n");
                    fprintf(stderr, "     → Function defined with %d parameter(s)\n", func->paramCount);
                    fprintf(stderr, "     → You provided %d argument(s) in the call\n", argCount);
                    if (argCount < func->paramCount) {
                        fprintf(stderr, "     → Add %d more argument(s) to the function call\n",
                                func->paramCount - argCount);
                    } else {
                        fprintf(stderr, "     → Remove %d argument(s) from the function call\n",
                                argCount - func->paramCount);
                    }
                    fprintf(stderr, "\n");
                    semInfo.errorCount++;
                } else {
                    trace("  ✓ Function call '%s' has correct argument count\n",
                           node->data.func_call.name);
                }

                /* Check argument expressions */
                ASTNode* arg = node->data.func_call.args;
                while (arg) {
                    if (arg->type == NODE_ARG_LIST) {
                        checkExpr(arg->data.arg_list.expr);
                        arg = arg->data.arg_list.next;
                    } else {
                        checkExpr(arg);
                        break;
                    }
                }
            }
            break;
        }

        case NODE_ARRAY_INDEX:
            /* Check if array is declared */
            if (!isVarDeclaredInScope(node->data.array_index.name)) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - Undeclared Array                         ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: Array '%s' is used before being declared\n", node->data.array_index.name);
                fprintf(stderr, "  💡 Suggestion: Declare the array before using it:\n");
                fprintf(stderr, "     → int %s[SIZE];  (replace SIZE with the desired array length)\n", node->data.array_index.name);
                fprintf(stderr, "  📖 Example: int %s[10];  // Declares an array of 10 integers\n\n", node->data.array_index.name);
                semInfo.errorCount++;
            }
            /* Check index expression */
            checkExpr(node->data.array_index.index);
            break;

        default:
            break;
    }
}

/* Check statement */
static void checkStmt(ASTNode* node) {
    if (!node) return;

    switch(node->type) {
        case NODE_DECL:
            if (isReservedName(node->data.decl.name)) {
                reportReserved(node->data.decl.name, node->lineno);
                semInfo.errorCount++;
                break;
            }
            if (addVarToScope(node->data.decl.name) == -1) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - Duplicate Variable Declaration           ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: Variable '%s' is already declared in the current scope\n", node->data.decl.name);
                fprintf(stderr, "  💡 Suggestion: Choose a different variable name or remove the duplicate declaration\n");
                fprintf(stderr, "  📖 Note: Each variable can only be declared once per scope\n");
                fprintf(stderr, "     → Use assignment (=) to change the value of an existing variable\n");
                fprintf(stderr, "     → Or use a different name: %s2, my%s, etc.\n\n", node->data.decl.name, node->data.decl.name);
                semInfo.errorCount++;
            } else {
                trace("  ✓ Variable '%s' declared (line %d)\n", node->data.decl.name, node->lineno);
            }
            break;

        case NODE_ASSIGN:
            if (node->data.assign.arrayLHS) {
                /* Array element assignment: arr[i] = expr */
                checkExpr(node->data.assign.arrayLHS);
                trace("  ✓ Array element assignment is valid (line %d)\n", node->lineno);
            } else {
                /* Scalar assignment: x = expr */
                if (!isVarDeclaredInScope(node->data.assign.var)) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Assignment to Undeclared Variable        ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: Trying to assign to variable '%s' which hasn't been declared\n", node->data.assign.var);
                    fprintf(stderr, "  💡 Suggestion: Declare the variable before assigning to it:\n");
                    fprintf(stderr, "     → Add this before line %d:\n", node->lineno);
                    fprintf(stderr, "       int %s;\n", node->data.assign.var);
                    fprintf(stderr, "  📖 Remember: Variables must be declared before use in C-minus\n\n");
                    semInfo.errorCount++;
                } else {
                    trace("  ✓ Assignment to '%s' is valid (line %d)\n", node->data.assign.var, node->lineno);
                }
            }
            checkExpr(node->data.assign.value);
            break;

        case NODE_PRINT:
            checkExpr(node->data.expr);
            trace("  ✓ Print statement is valid\n");
            break;

        case NODE_RETURN:
            if (!inFunction) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - Misplaced Return Statement               ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: Return statement found outside of a function\n");
                fprintf(stderr, "  💡 Suggestion: Return statements can only appear inside functions\n");
                fprintf(stderr, "     → Move this return statement inside a function body\n");
                fprintf(stderr, "     → Or remove it if it's not needed\n");
                fprintf(stderr, "  📖 Example of correct usage:\n");
                fprintf(stderr, "     int myFunction() {\n");
                fprintf(stderr, "         return 42;  ✓  (inside function - OK)\n");
                fprintf(stderr, "     }\n\n");
                semInfo.errorCount++;
            } else {
                trace("  ✓ Return statement in function '%s'\n", currentFunction);
                checkExpr(node->data.ret.expr);
            }
            break;

/* --------------------------------------------------------------
 * TOPIC 5: IF / IF-ELSE / NESTED IF
 * --------------------------------------------------------------
 * A NODE_IF has three children:
 *     condition  — an expression (any int; 0 = false, non-zero = true)
 *     then_stmt  — a statement (often a block)
 *     else_stmt  — a statement, or NULL when there was no `else`
 *
 * Nested ifs need NO special code: then_stmt / else_stmt are checked
 * with checkStmt(), and if either one is itself a NODE_IF we simply
 * come back into this case one level deeper.  The dangling-else rule
 * (else binds to the nearest if) was already settled by the parser,
 * so by the time the tree reaches us each else is on the right if.
 *
 * Checks performed:
 *   1. ERROR   the condition is missing
 *   2. (all)   every name in the condition is declared  (via checkExpr)
 *   3. WARNING the condition is a compile-time constant  → dead branch
 *   4. WARNING the then-branch is missing
 *   5. (all)   both branches are themselves semantically valid
 *
 * `break` validity is inherited, not changed: an if inside a loop
 * may contain break; an if on its own may not.  That falls out
 * naturally because we do not touch breakDepth here.
 * -------------------------------------------------------------- */
        case NODE_IF: {
            trace("  ✓ Checking if%s statement at line %d\n",
                  node->data.if_stmt.else_stmt ? "-else" : "", node->lineno);

            /* 1–3: the condition */
            if (!node->data.if_stmt.condition) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - If Statement Missing Condition           ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  💡 Suggestion: write  if (<expression>) <statement>\n\n");
                semInfo.errorCount++;
            } else {
                checkExpr(node->data.if_stmt.condition);

                /* Report on the CONDITION's line: the IF node itself is built
                 * only after the parser has peeked past the then-branch to see
                 * whether an `else` follows, so its lineno can be one late. */
                int value;
                if (evalConstExpr(node->data.if_stmt.condition, &value)) {
                    warnConstantCondition(node->data.if_stmt.else_stmt ? "if-else statement"
                                                                         : "if statement",
                                          node->data.if_stmt.condition->lineno, value);
                }
            }

            /* 4–5: the THEN branch */
            if (!node->data.if_stmt.then_stmt) {
                fprintf(stderr, "\n⚠  WARNING (line %d): if statement has an empty THEN branch\n\n",
                        node->lineno);
                semInfo.warningCount++;
            } else {
                checkStmt(node->data.if_stmt.then_stmt);   /* may recurse into a nested if */
            }

            /* 5: the optional ELSE branch.  `else if` chains arrive here as
             * an else_stmt that is itself a NODE_IF — handled by recursion. */
            if (node->data.if_stmt.else_stmt) {
                if (node->data.if_stmt.else_stmt->type == NODE_IF)
                    trace("  ✓ else-if chain continues at line %d\n",
                          node->data.if_stmt.else_stmt->lineno);
                checkStmt(node->data.if_stmt.else_stmt);
            }
            break;
        }

        case NODE_WHILE:
            trace("  ✓ Checking while loop at line %d\n", node->lineno);

            /* Check condition expression */
            if (!node->data.while_stmt.condition) {
                fprintf(stderr, "Semantic Error at line %d: While loop missing condition\n",
                        node->lineno);
                semInfo.errorCount++;
            } else {
                checkExpr(node->data.while_stmt.condition);

                /* Warn about constant conditions */
                if (node->data.while_stmt.condition->type == NODE_NUM) {
                    int value = node->data.while_stmt.condition->data.num;
                    if (value == 0) {
                        fprintf(stderr, "Warning at line %d: While loop condition is always false (dead code)\n",
                                node->lineno);
                    } else {
                        fprintf(stderr, "Warning at line %d: While loop condition is always true (potential infinite loop)\n",
                                node->lineno);
                    }
                }
            }

            /* Check body — break is valid inside a while loop */
            if (!node->data.while_stmt.body) {
                fprintf(stderr, "Warning at line %d: While loop has empty body\n",
                        node->lineno);
            } else {
                breakDepth++;
                checkStmt(node->data.while_stmt.body);
                breakDepth--;
            }
            break;

        case NODE_FOR:
            /* FOR LOOP SEMANTIC CHECKS
             * Verify each of the three header components and the body.
             */
            trace("  ✓ Checking for loop at line %d\n", node->lineno);

            /* Check init expression (optional) */
            if (node->data.for_stmt.init) {
                checkStmt(node->data.for_stmt.init);
            }

            /* Check condition expression (optional – NULL means infinite loop) */
            if (node->data.for_stmt.condition) {
                checkExpr(node->data.for_stmt.condition);

                /* Warn if condition is a numeric constant */
                if (node->data.for_stmt.condition->type == NODE_NUM) {
                    int value = node->data.for_stmt.condition->data.num;
                    if (value == 0) {
                        fprintf(stderr, "Warning at line %d: For loop condition is always false (loop body never executes)\n",
                                node->lineno);
                        semInfo.warningCount++;
                    } else {
                        fprintf(stderr, "Warning at line %d: For loop condition is always true (potential infinite loop)\n",
                                node->lineno);
                        semInfo.warningCount++;
                    }
                }
            } else {
                /* No condition → always true, warn about potential infinite loop */
                fprintf(stderr, "Warning at line %d: For loop has no condition (runs indefinitely)\n",
                        node->lineno);
                semInfo.warningCount++;
            }

            /* Check update expression (optional) */
            if (node->data.for_stmt.update) {
                checkStmt(node->data.for_stmt.update);
            }

            /* Check body — break is valid inside a for loop */
            if (!node->data.for_stmt.body) {
                fprintf(stderr, "Warning at line %d: For loop has empty body\n",
                        node->lineno);
                semInfo.warningCount++;
            } else {
                breakDepth++;
                checkStmt(node->data.for_stmt.body);
                breakDepth--;
            }
            break;


        case NODE_BLOCK:
            enterScope();
            checkStmtList(node->data.block.stmt_list);
            exitScope();
            break;

        case NODE_FUNC_CALL:
            /* Function call as statement */
            checkExpr(node);
            break;


        case NODE_STMT_LIST:
            /* The grammar is left-recursive, so a statement list can contain
             * another statement list.  Handling that here (not only in
             * checkStmtList) is what lets the recursion bottom out. */
            checkStmtList(node);
            break;

/* --------------------------------------------------------------
 * TOPIC 5 (optional feature): SWITCH
 * --------------------------------------------------------------
 * A NODE_SWITCH holds the controlling expression and the head of a
 * linked list of NODE_CASE clauses (in source order).
 *
 * Checks performed:
 *   1. (all)   the controlling expression is valid       (checkExpr)
 *   2. WARNING the controlling expression is a constant
 *   3. ERROR   more than ONE `default:` clause
 *   4. ERROR   two `case` labels with the same value
 *   5. WARNING a switch with no clauses at all
 *   6. (all)   every clause body is valid, with `break` allowed
 *
 * Duplicate-case detection keeps the values seen so far in a small
 * array.  Case labels are NUM tokens, so their values are known now,
 * at compile time — that is exactly why C requires constant labels.
 *
 * Scope: the whole `{ ... }` of a switch is ONE block in C, so a
 * single scope is opened around all the clauses (a variable declared
 * under `case 1:` is visible under `case 2:`, as in C).
 *
 * breakDepth is raised while checking the clause bodies, so `break`
 * is legal there and leaves the SWITCH.  A switch nested in a loop
 * simply stacks one more level on top of the loop's.
 * -------------------------------------------------------------- */
        case NODE_SWITCH: {
            trace("  ✓ Checking switch statement at line %d\n", node->lineno);

            /* 1–2: the controlling expression */
            if (!node->data.switch_stmt.expr) {
                fprintf(stderr, "Semantic Error at line %d: switch missing controlling expression\n",
                        node->lineno);
                semInfo.errorCount++;
            } else {
                checkExpr(node->data.switch_stmt.expr);
                int v;
                if (evalConstExpr(node->data.switch_stmt.expr, &v)) {
                    fprintf(stderr, "\n⚠  WARNING (line %d): switch expression is the constant %d"
                                    " — only one clause can ever run\n\n", node->lineno, v);
                    semInfo.warningCount++;
                }
            }

            /* 5: an empty switch is legal but pointless */
            if (!node->data.switch_stmt.cases) {
                fprintf(stderr, "\n⚠  WARNING (line %d): switch statement has no case clauses\n\n",
                        node->lineno);
                semInfo.warningCount++;
                break;
            }

            #define MAX_CASES 256
            int seenValues[MAX_CASES];  /* case constants already used */
            int seenLines[MAX_CASES];   /* ...and where, for the error message */
            int seenCount   = 0;
            int defaultLine = -1;       /* -1 = no default seen yet */

            enterScope();               /* the switch body is one block */
            breakDepth++;               /* break is valid inside the clauses */

            for (ASTNode* c = node->data.switch_stmt.cases; c; c = c->data.case_stmt.next) {
                if (c->type != NODE_CASE) continue;   /* defensive: list must hold only cases */

                if (c->data.case_stmt.isDefault) {
                    /* 3: at most one default */
                    if (defaultLine != -1) {
                        fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                        fprintf(stderr, "║ SEMANTIC ERROR - Multiple default Labels                  ║\n");
                        fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                        fprintf(stderr, "  📍 Location: Line %d\n", c->lineno);
                        fprintf(stderr, "  ❌ Error: this switch already has a default (line %d)\n", defaultLine);
                        fprintf(stderr, "  💡 Suggestion: keep only one `default:` clause\n\n");
                        semInfo.errorCount++;
                    } else {
                        defaultLine = c->lineno;
                        trace("    ✓ default clause\n");
                    }
                } else {
                    /* 4: no duplicate case values */
                    int value = c->data.case_stmt.value;
                    int dupLine = -1;
                    for (int i = 0; i < seenCount; i++)
                        if (seenValues[i] == value) { dupLine = seenLines[i]; break; }

                    if (dupLine != -1) {
                        fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                        fprintf(stderr, "║ SEMANTIC ERROR - Duplicate case Label                     ║\n");
                        fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                        fprintf(stderr, "  📍 Location: Line %d\n", c->lineno);
                        fprintf(stderr, "  ❌ Error: `case %d:` already appears at line %d\n", value, dupLine);
                        fprintf(stderr, "  💡 Suggestion: each case value must be unique in one switch;\n");
                        fprintf(stderr, "     to share code, stack the labels:  case 4: case 5: ...\n\n");
                        semInfo.errorCount++;
                    } else if (seenCount < MAX_CASES) {
                        seenValues[seenCount] = value;
                        seenLines[seenCount]  = c->lineno;
                        seenCount++;
                        trace("    ✓ case %d\n", value);
                    }
                }

                /* 6: the clause body (NULL = empty body = fall-through) */
                checkStmtList(c->data.case_stmt.body);
            }

            breakDepth--;
            exitScope();
            #undef MAX_CASES

            trace("  ✓ switch has %d case label(s)%s\n", seenCount,
                  defaultLine != -1 ? " and a default" : "");
            break;
        }

        case NODE_CASE:
            /* A case clause is only meaningful inside a switch, where it is
             * handled above.  Reaching one here means the tree is malformed. */
            fprintf(stderr, "Semantic Error at line %d: case label outside of a switch\n",
                    node->lineno);
            semInfo.errorCount++;
            break;

        case NODE_BREAK:
            if (breakDepth == 0) {
                fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                fprintf(stderr, "║ SEMANTIC ERROR - break outside switch or loop             ║\n");
                fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                fprintf(stderr, "  ❌ Error: 'break' statement is not inside a switch, for, or while\n");
                fprintf(stderr, "  💡 Suggestion: Move 'break' inside a switch or loop body\n\n");
                semInfo.errorCount++;
            } else {
                trace("  ✓ break statement at line %d\n", node->lineno);
            }
            break;

        case NODE_ARRAY_DECL:
            if (isReservedName(node->data.array_decl.name)) {
                reportReserved(node->data.array_decl.name, node->lineno);
                semInfo.errorCount++;
                break;
            }
            if (node->data.array_decl.isParam) {
                /* Array parameter - don't check size */
                if (addArrayToScope(node->data.array_decl.name, 0) == -1) {
                    fprintf(stderr, "  ✗ SEMANTIC ERROR (line %d): Array parameter '%s' already declared\n",
                            node->lineno, node->data.array_decl.name);
                    semInfo.errorCount++;
                } else {
                    trace("  ✓ Array parameter '%s[]' declared (line %d)\n",
                           node->data.array_decl.name, node->lineno);
                }
            } else {
                /* Array declaration - check size is positive */
                if (node->data.array_decl.size <= 0) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Invalid Array Size                       ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: Array '%s' declared with invalid size: %d\n",
                            node->data.array_decl.name, node->data.array_decl.size);
                    fprintf(stderr, "  💡 Suggestion: Array size must be a positive integer (> 0)\n");
                    fprintf(stderr, "     → Change: int %s[%d];  ✗\n", node->data.array_decl.name, node->data.array_decl.size);
                    fprintf(stderr, "     → To:     int %s[10]; ✓  (or any positive number)\n", node->data.array_decl.name);
                    fprintf(stderr, "  📖 Common mistake: Using 0 or negative numbers for array size\n\n");
                    semInfo.errorCount++;
                } else if (addArrayToScope(node->data.array_decl.name, node->data.array_decl.size) == -1) {
                    fprintf(stderr, "\n╔════════════════════════════════════════════════════════════╗\n");
                    fprintf(stderr, "║ SEMANTIC ERROR - Duplicate Array Declaration              ║\n");
                    fprintf(stderr, "╚════════════════════════════════════════════════════════════╝\n");
                    fprintf(stderr, "  📍 Location: Line %d\n", node->lineno);
                    fprintf(stderr, "  ❌ Error: Array '%s' is already declared in this scope\n", node->data.array_decl.name);
                    fprintf(stderr, "  💡 Suggestion: Remove the duplicate declaration or use a different name\n");
                    fprintf(stderr, "     → Option 1: Delete this line if it's redundant\n");
                    fprintf(stderr, "     → Option 2: Use a different name: %s2, my%s, etc.\n",
                            node->data.array_decl.name, node->data.array_decl.name);
                    fprintf(stderr, "  📖 Note: Each array can only be declared once per scope\n\n");
                    semInfo.errorCount++;
                } else {
                    trace("  ✓ Array '%s[%d]' declared (line %d)\n",
                           node->data.array_decl.name, node->data.array_decl.size, node->lineno);
                }
            }
            break;

        default:
            break;
    }
}

/* Check statement list */
static void checkStmtList(ASTNode* node) {
    if (!node) return;

    if (node->type == NODE_STMT_LIST) {
        checkStmt(node->data.stmtlist.stmt);
        checkStmtList(node->data.stmtlist.next);
    } else {
        checkStmt(node);
    }
}

/* Recursively add parameters to function scope */
static void addParamsToScope(ASTNode* param) {
    if (!param) return;

    if (param->type == NODE_PARAM) {
        addVarToScope(param->data.param.name);
        trace("  ✓ Parameter '%s' added to function scope\n", param->data.param.name);
    } else if (param->type == NODE_ARRAY_DECL && param->data.array_decl.isParam) {
        addArrayToScope(param->data.array_decl.name, 0);
        trace("  ✓ Array parameter '%s[]' added to function scope\n",
               param->data.array_decl.name);
    } else if (param->type == NODE_PARAM_LIST) {
        // Recursively process nested param list
        addParamsToScope(param->data.param_list.param);
        addParamsToScope(param->data.param_list.next);
    }
}

/* Check function definition */
static void checkFuncDef(ASTNode* node) {
    if (!node || node->type != NODE_FUNC_DEF) return;

    /* Function should already be registered from first pass */
    /* Enter function scope */
    currentFunction = node->data.func_def.name;
    inFunction = 1;
    enterScope();
    trace("  Entered function '%s' scope\n", currentFunction);
    printSemanticScopes();

    /* Add all parameters to scope */
    int paramAdded = 0;
    if (node->data.func_def.params) {
        addParamsToScope(node->data.func_def.params);
        paramAdded = 1;
    }

    if (paramAdded) {
        printSemanticScopes();
    }

    /* Check function body */
    checkStmt(node->data.func_def.body);

    /* Exit function scope */
    trace("  Exiting function '%s' scope\n", currentFunction);
    exitScope();
    printSemanticScopes();
    inFunction = 0;
    currentFunction = NULL;
}

/* Register function (first pass) */
static void registerFunction(ASTNode* node) {
    if (!node || node->type != NODE_FUNC_DEF) return;

    char* paramNames[MAX_PARAMS];
    int paramIsArray[MAX_PARAMS];
    int paramCount = countParams(node->data.func_def.params, paramNames, paramIsArray);
    addFunction(node->data.func_def.name, paramCount, paramNames, paramIsArray);
}

/* Helper to recursively register all functions in AST */
static void registerFunctions(ASTNode* node) {
    if (!node) return;
    if (node->type == NODE_STMT_LIST) {
        registerFunctions(node->data.stmtlist.stmt);
        registerFunctions(node->data.stmtlist.next);
    } else if (node->type == NODE_FUNC_DEF) {
        registerFunction(node);
    }
}

/* Helper to recursively check all functions/statements in AST */
static void checkFunctions(ASTNode* node);  /* Forward declaration */

static void checkFunctions(ASTNode* node) {
    if (!node) return;
    if (node->type == NODE_STMT_LIST) {
        checkFunctions(node->data.stmtlist.stmt);
        checkFunctions(node->data.stmtlist.next);
    } else if (node->type == NODE_FUNC_DEF) {
        trace("─── Checking function: %s ───\n", node->data.func_def.name);
        checkFuncDef(node);
        trace("\n");
    } else if (node->type == NODE_DECL) {
        extern SemanticInfo semInfo;  /* Access global */
        if (addVarToScope(node->data.decl.name) == -1) {
            fprintf(stderr, "  ✗ SEMANTIC ERROR: Global variable '%s' already declared\n",
                    node->data.decl.name);
            semInfo.errorCount++;
        } else {
            trace("  ✓ Global variable '%s' declared\n", node->data.decl.name);
        }
    } else {
        checkStmt(node);
    }
}

/* Perform complete semantic analysis */
int performSemanticAnalysis(ASTNode* root) {
    if (!root) {
        fprintf(stderr, "SEMANTIC ERROR: No AST to analyze\n");
        return -1;
    }

    trace("Running semantic analysis with function support...\n\n");

    /* Enter global scope */
    enterScope();
    trace("Entered global scope\n");
    printSemanticScopes();

    /* FIRST PASS: register every function signature, so that a call may
     * appear before the definition it refers to. */
    trace("Pass 1: Registering all functions\n");
    trace("───────────────────────────────\n");
    registerFunctions(root);
    trace("\n");

    /* SECOND PASS: now that every name is known, check the bodies. */
    trace("Pass 2: Checking function bodies\n");
    trace("─────────────────────────────────\n");
    checkFunctions(root);

    /* Exit global scope */
    exitScope();

    return semInfo.errorCount > 0 ? -1 : 0;
}

/* Print semantic analysis summary */
void printSemanticSummary() {
    trace("═══════════════════════════════════════════\n");
    trace("SEMANTIC ANALYSIS SUMMARY\n");
    trace("═══════════════════════════════════════════\n");
    trace("Functions defined:  %d\n", functionCount);
    trace("Errors found:       %d\n", semInfo.errorCount);
    trace("Warnings found:     %d\n", semInfo.warningCount);
    trace("\n");

    if (semInfo.errorCount == 0) {
        trace("✓ Semantic analysis passed - program is semantically correct!\n");
    } else {
        trace("✗ Semantic analysis failed - fix errors before proceeding\n");
    }
    trace("═══════════════════════════════════════════\n\n");
}
