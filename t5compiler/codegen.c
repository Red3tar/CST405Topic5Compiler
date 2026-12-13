/* =========================================================================
 *  TOPIC 5 · Compiling Control Flow — Decisions
 * FILE: codegen.c   —   Phase 6 — MIPS code generation
 * -------------------------------------------------------------------------
 * THE PIPELINE, AND WHERE THIS FILE SITS IN IT
 *   scanner -> parser -> ast -> semantic -> tac -> codegen
 *                                                  ^^^^^^^  this file
 *
 * WHAT IS NEW IN TOPIC 5
 *   • Logical operators: operands normalized to 0/1 before the bitwise instruction
 *
 * WHAT COMES NEXT
 *   Topic 6 adds no new syntax: it measures, documents and hardens what you have.
 *
 * YOUR TASK
 *   Everything below marked  TODO (Topic 5)  is yours to write.
 *   Everything else already works — it is the Topic 4 compiler you
 *   have already built and tested.  Do not rewrite it; extend it.
 * ========================================================================= */

/* ============================================================================
 * PHASE 6 — MIPS CODE GENERATION
 * ----------------------------------------------------------------------------
 * Reads the optimized three-address code and writes MIPS assembly.
 *
 * The structure of this file mirrors the two problems named in codegen.h:
 *
 *   PART 1  Register cache   — allocate, spill, reload  ($t0-$t9)
 *   PART 2  Addressing       — turn a name into an address (global / local /
 *                              array element / array passed by reference)
 *   PART 3  Frame layout     — measure a function, emit prologue and epilogue
 *   PART 4  Instruction emit — one case per TAC opcode
 *
 * Read it in that order.  Nothing in PART 4 is complicated once PARTS 1-3
 * are understood; that is the whole point of separating them.
 * ==========================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "codegen.h"
#include "symtab.h"
#include "trace.h"

static FILE* out;                 /* The .s file being written              */

/* ==========================================================================
 * MEASUREMENT HOOKS (Topic 6)
 * --------------------------------------------------------------------------
 *   useUnoptimized  -O0     : translate the TAC list from BEFORE optimization,
 *                             so optimized and unoptimized runs can be compared.
 *   countDynamic    -count  : instrument the program.  Before every real
 *                             instruction we emit  addiu $s7, $s7, 1  and at
 *                             exit main prints $s7.  $s7 is safe to reserve
 *                             because nothing else in this back end touches
 *                             the $s registers.  The counting instructions
 *                             themselves are NOT counted.
 *
 * Every line of assembly goes through emit().  A line is an instruction if
 * it is indented and is not a comment; labels and directives start in
 * column 0.  emit() counts those lines (the static MIPS instruction count)
 * and, when -count is on, inserts the increment in front of each one.
 * Counts are of assembly lines: a pseudo-instruction such as `sle` or `la`
 * counts as 1 even if SPIM expands it into two machine instructions.
 * ========================================================================*/
static int useUnoptimized   = 0;
static int countDynamic     = 0;
static int staticInstrCount = 0;

void setCodegenOptions(int unoptimized, int countInstructions) {
    useUnoptimized = unoptimized;
    countDynamic   = countInstructions;
}

int getMIPSInstructionCount(void) { return staticInstrCount; }

static int isInstructionLine(const char* line) {
    if (line[0] != ' ' && line[0] != '\t') return 0;     /* label / directive */
    while (*line == ' ' || *line == '\t') line++;
    return *line != '\0' && *line != '#' && *line != '\n';
}

static void emit(const char* fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);

    /* One call may carry several lines ("li $v0, 1\n    syscall\n") */
    char* line = buf;
    while (*line) {
        char* nl = strchr(line, '\n');
        size_t len = nl ? (size_t)(nl - line + 1) : strlen(line);
        char save = line[len];
        line[len] = '\0';
        if (isInstructionLine(line)) {
            staticInstrCount++;
            if (countDynamic) fputs("    addiu $s7, $s7, 1\n", out);
        }
        fputs(line, out);
        line[len] = save;
        line += len;
    }
}
RegisterAllocator regAlloc;       /* The $t0-$t9 cache                      */

/* Argument names buffered between TAC_ARG instructions and the TAC_CALL that
 * consumes them.  A call always takes the LAST n buffered names, which is
 * what makes nested calls such as f(1, g(2)) come out right. */
static char* argBuf[16];
static int   argBufCount = 0;

static int paramIndex = 0;        /* Which $aN the next parameter arrives in */
static int frameSize  = 0;        /* Size of the frame being generated       */
static const char* currentFunc = NULL;

/* ==========================================================================
 * NAME MANGLING
 * --------------------------------------------------------------------------
 * Source identifiers and assembler labels share one namespace, and the
 * assembler's namespace already contains every instruction mnemonic.  A user
 * who writes
 *         int add(int a, int b) { return a + b; }
 * would otherwise make us emit the label `add:` — and SPIM would reject the
 * file, pointing at a line the programmer never wrote.
 *
 * The fix every real compiler uses is to keep the two namespaces apart by
 * decorating names on the way out:
 *
 *      function add   ->   fn_add          global counter  ->  g_counter
 *      function main  ->   main            (the entry point must keep its name)
 *
 * Two static buffers are enough because no call site needs more than two
 * mangled names alive at once.
 * ========================================================================*/
static const char* funcLabel(const char* name) {
    static char buf[2][MAX_VAR_NAME + 8];
    static int which = 0;
    if (strcmp(name, "main") == 0) return "main";   /* the entry point */
    which ^= 1;
    snprintf(buf[which], sizeof buf[which], "fn_%s", name);
    return buf[which];
}

static const char* dataLabel(const char* name) {
    static char buf[2][MAX_VAR_NAME + 8];
    static int which = 0;
    which ^= 1;
    snprintf(buf[which], sizeof buf[which], "g_%s", name);
    return buf[which];
}

/* ==========================================================================
 * Small predicates used throughout
 * ========================================================================*/

/* Is this TAC operand a literal integer rather than a name? */
static int isConstant(const char* s) {
    if (!s || !*s) return 0;
    int i = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (!s[i]) return 0;
    for (; s[i]; i++) if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

/* Is this a compiler-generated temporary (t0, t1, ...)?  Temporaries are
 * reserved identifiers — semantic.c rejects user variables of this shape —
 * so the test is safe. */
static int isTemp(const char* s) {
    if (!s || s[0] != 't' || !s[1]) return 0;
    for (int i = 1; s[i]; i++) if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

/* ==========================================================================
 * PART 1 — REGISTER CACHE
 * --------------------------------------------------------------------------
 * Ten registers stand in for an unbounded set of TAC names.  The rules:
 *
 *   ensureReg(name)  the register must hold the CURRENT value of `name`
 *                    (load it from memory if it is not already cached)
 *   defReg(name)     the register is about to be OVERWRITTEN with a new
 *                    value of `name` (no load needed; mark it dirty)
 *   scratchReg()     an anonymous register for address arithmetic
 *
 * When no register is free the least-recently-used one is evicted.  Eviction
 * writes the value back first if it is dirty AND the name has a memory home.
 * Literals and scratch values have no home, so evicting them is free.
 * ========================================================================*/

static void emitStoreHome(int reg, const char* name);
static void emitLoadHome(int reg, const char* name);

void initRegAlloc(void) {
    for (int i = 0; i < NUM_TEMP_REGS; i++) {
        regAlloc.regs[i].varName[0] = '\0';
        regAlloc.regs[i].isDirty    = 0;
        regAlloc.regs[i].inUse      = 0;
        regAlloc.regs[i].hasHome    = 0;
        regAlloc.regs[i].lastUsed   = 0;
    }
    regAlloc.timestamp  = 0;
    regAlloc.spillCount = 0;
    regAlloc.loadCount  = 0;
}

/* Which register currently caches `name`?  -1 if none. */
static int findVarReg(const char* name) {
    for (int i = 0; i < NUM_TEMP_REGS; i++) {
        if (regAlloc.regs[i].inUse && strcmp(regAlloc.regs[i].varName, name) == 0) {
            regAlloc.regs[i].lastUsed = ++regAlloc.timestamp;
            return i;
        }
    }
    return -1;
}

/* Least-recently-used register — the one whose value we can most afford
 * to lose.  A real compiler would use liveness information here; LRU is a
 * good approximation and is easy to reason about in class. */
static int selectVictimReg(void) {
    int victim = 0, oldest = regAlloc.regs[0].lastUsed;
    for (int i = 1; i < NUM_TEMP_REGS; i++) {
        /* Values with no memory home are the cheapest to discard */
        if (!regAlloc.regs[i].hasHome && regAlloc.regs[i].inUse) return i;
        if (regAlloc.regs[i].lastUsed < oldest) {
            oldest = regAlloc.regs[i].lastUsed;
            victim = i;
        }
    }
    return victim;
}

/* Write a register back to its memory home and mark it clean. */
static void spillReg(int r) {
    if (regAlloc.regs[r].inUse && regAlloc.regs[r].isDirty && regAlloc.regs[r].hasHome) {
        emit("    # spill: %s -> memory\n", regAlloc.regs[r].varName);
        emitStoreHome(r, regAlloc.regs[r].varName);
        regAlloc.spillCount++;
    }
    regAlloc.regs[r].isDirty = 0;
}

/* Grab a register for `name`.  `load` says whether the register must be
 * primed with the value already in memory. */
static int getReg(const char* name, int hasHome, int load) {
    int r = findVarReg(name);
    if (r != -1) return r;                       /* Already cached          */

    for (r = 0; r < NUM_TEMP_REGS; r++)          /* A free register?        */
        if (!regAlloc.regs[r].inUse) break;

    if (r == NUM_TEMP_REGS) {                    /* None free — evict LRU   */
        r = selectVictimReg();
        spillReg(r);
    }

    strncpy(regAlloc.regs[r].varName, name, MAX_VAR_NAME - 1);
    regAlloc.regs[r].varName[MAX_VAR_NAME - 1] = '\0';
    regAlloc.regs[r].inUse    = 1;
    regAlloc.regs[r].isDirty  = 0;
    regAlloc.regs[r].hasHome  = hasHome;
    regAlloc.regs[r].lastUsed = ++regAlloc.timestamp;

    if (load) {
        emitLoadHome(r, name);
        regAlloc.loadCount++;
    }
    return r;
}

/* Register holding the current value of `name` (loading it if necessary). */
static int ensureReg(const char* name) { return getReg(name, 1, 1); }

/* Register that will RECEIVE a new value for `name`. */
static int defReg(const char* name) {
    int r = getReg(name, 1, 0);
    regAlloc.regs[r].isDirty = 1;
    return r;
}

/* Anonymous register for address arithmetic; never written back, because it
 * holds an address we computed rather than a value the program named. */
static int scratchCounter = 0;
static int scratchReg(void) {
    char n[MAX_VAR_NAME];
    snprintf(n, sizeof n, "#s%d", scratchCounter++);
    return getReg(n, 0, 0);
}
static void releaseReg(int r) {
    if (r < 0) return;
    regAlloc.regs[r].inUse      = 0;
    regAlloc.regs[r].isDirty    = 0;
    regAlloc.regs[r].hasHome    = 0;
    regAlloc.regs[r].varName[0] = '\0';
}

/* Materialise any TAC operand — literal or name — into a register. */
static int operandReg(const char* s) {
    if (isConstant(s)) {
        char n[MAX_VAR_NAME];
        snprintf(n, sizeof n, "#k%s", s);
        int r = findVarReg(n);
        if (r != -1) return r;
        r = getReg(n, 0, 0);
        emit("    li   $t%d, %s\n", r, s);
        return r;
    }
    return ensureReg(s);
}

/* Write every dirty register back to memory, then forget all cached values.
 * Called before `jal` (the callee owns $t0-$t9) and before any label, since
 * control may reach a label from somewhere with a different cache state. */
static void flushRegisters(const char* why) {
    int any = 0;
    for (int i = 0; i < NUM_TEMP_REGS; i++)
        if (regAlloc.regs[i].inUse && regAlloc.regs[i].isDirty && regAlloc.regs[i].hasHome) any = 1;
    if (any) emit("    # write back live values (%s)\n", why);
    for (int i = 0; i < NUM_TEMP_REGS; i++) {
        spillReg(i);
        releaseReg(i);
    }
}

void printRegAllocStats(void) {
    printf("  Register spills (store to memory) : %d\n", regAlloc.spillCount);
    printf("  Register reloads (load from memory): %d\n", regAlloc.loadCount);
}

/* ==========================================================================
 * PART 2 — ADDRESSING
 * --------------------------------------------------------------------------
 * Turning a name into an address is the whole difference between a global,
 * a local, and an array parameter.  All three cases live here so that the
 * instruction cases in PART 4 never have to think about it.
 * ========================================================================*/

static void emitLoadHome(int reg, const char* name) {
    Symbol* s = lookupSymbol(name);
    if (!s) {
        fprintf(stderr, "codegen: '%s' has no storage assigned "
                        "(internal error in function '%s')\n",
                name, currentFunc ? currentFunc : "?");
        exit(1);
    }
    if (s->isGlobal) emit("    lw   $t%d, %s\n", reg, dataLabel(s->name));
    else             emit("    lw   $t%d, %d($sp)        # %s\n", reg, s->offset, s->name);
}

static void emitStoreHome(int reg, const char* name) {
    Symbol* s = lookupSymbol(name);
    if (!s) {
        fprintf(stderr, "codegen: '%s' has no storage assigned "
                        "(internal error in function '%s')\n",
                name, currentFunc ? currentFunc : "?");
        exit(1);
    }
    if (s->isGlobal) emit("    sw   $t%d, %s\n", reg, dataLabel(s->name));
    else             emit("    sw   $t%d, %d($sp)        # %s\n", reg, s->offset, s->name);
}

/* Put the ADDRESS of element 0 of `arrName` into a fresh scratch register.
 *
 *   global array      la   $t, name          (address of the .data label)
 *   local array       addi $t, $sp, offset   (the elements live in the frame)
 *   array parameter   lw   $t, offset($sp)   (the slot holds someone else's
 *                                             base address — pass by reference)
 */
static int arrayBaseReg(const char* arrName) {
    Symbol* s = lookupSymbol(arrName);
    if (!s || !s->isArray) {
        fprintf(stderr, "codegen: '%s' is not an array\n", arrName);
        exit(1);
    }
    int r = scratchReg();
    if (s->isGlobal)          emit("    la   $t%d, %s              # base of %s\n", r, dataLabel(s->name), s->name);
    else if (s->isParamArray) emit("    lw   $t%d, %d($sp)        # base of %s (by reference)\n", r, s->offset, s->name);
    else                      emit("    addi $t%d, $sp, %d        # base of %s\n", r, s->offset, s->name);
    return r;
}

/* Address of arrName[indexOperand]: base + index*4 */
static int elementAddrReg(const char* arrName, const char* indexOperand) {
    int base = arrayBaseReg(arrName);
    int idx  = operandReg(indexOperand);
    int off  = scratchReg();
    emit("    sll  $t%d, $t%d, 2         # index * 4 bytes\n", off, idx);
    emit("    add  $t%d, $t%d, $t%d       # base + offset\n", base, base, off);
    releaseReg(off);
    return base;                 /* caller releases */
}

/* ==========================================================================
 * PART 3 — FRAME LAYOUT
 * --------------------------------------------------------------------------
 * Before emitting a single instruction of a function we walk its TAC once and
 * hand a memory home to every name it mentions.  Doing this up front is what
 * lets the register allocator spill anything at any moment.
 * ========================================================================*/

/* Give `name` a home if it does not have one yet (used for temporaries). */
static void reserveTemp(const char* name) {
    if (!name || isConstant(name)) return;
    if (!isTemp(name)) return;              /* declared names get homes from
                                             * their DECL/PARAM instruction */
    if (lookupSymbol(name)) return;
    addVar((char*)name, "int");
}

/* Walk one function's TAC (FUNC_BEGIN .. FUNC_END), populate the local symbol
 * table, and return the total frame size in bytes. */
static int layoutFrame(TACInstr* funcBegin) {
    initSymTab();

    for (TACInstr* c = funcBegin->next; c && c->op != TAC_FUNC_END; c = c->next) {
        switch (c->op) {
            case TAC_PARAM:
                /* arg1 carries "int[]" for arrays passed by reference */
                if (c->arg1 && strcmp(c->arg1, "int[]") == 0) addArrayParam(c->result);
                else                                          addVar(c->result, "int");
                break;
            case TAC_DECL:
                addVar(c->result, c->arg1 ? c->arg1 : "int");
                break;
            case TAC_ARRAY_DECL:
                addArray(c->result, atoi(c->arg1));
                break;
            default: break;
        }
        /* Any temporary mentioned anywhere needs a home too */
        reserveTemp(c->result);
        reserveTemp(c->arg1);
        reserveTemp(c->arg2);
    }

    /* locals + saved $ra + alignment padding, rounded up to a multiple of 8 */
    int size = getLocalBytes() + 8;
    if (size % 8) size += 8 - (size % 8);
    return size;
}

static void emitPrologue(const char* name, int size) {
    emit("\n# ==== function %s ====\n", name);
    emit("%s:\n", funcLabel(name));
    emit("    addi $sp, $sp, -%d        # build activation record\n", size);
    emit("    sw   $ra, %d($sp)        # save return address\n", size - 4);
    if (countDynamic && strcmp(name, "main") == 0)
        fputs("    li   $s7, 0              # [count] reset instruction counter\n", out);
}

/* Print the dynamic instruction count just before main exits.  Written with
 * fputs, not emit(), so the reporting code is not itself counted.  The two
 * exit instructions that follow are added in by hand. */
static void emitCountReport(void) {
    fputs("    addiu $s7, $s7, 2         # [count] the li/syscall exit pair below\n"
          "    la   $a0, __icmsg         # [count] report\n"
          "    li   $v0, 4\n    syscall\n"
          "    move $a0, $s7\n"
          "    li   $v0, 1\n    syscall\n"
          "    la   $a0, __nl\n    li   $v0, 4\n    syscall\n", out);
}

static void emitEpilogue(const char* name, int size) {
    emit("%s__epilogue:\n", funcLabel(name));
    emit("    lw   $ra, %d($sp)        # restore return address\n", size - 4);
    emit("    addi $sp, $sp, %d        # discard activation record\n", size);
    if (strcmp(name, "main") == 0 && countDynamic) {
        emitCountReport();
        fputs("    li   $v0, 10             # syscall 10 = exit\n    syscall\n", out);
        staticInstrCount += 2;
    } else if (strcmp(name, "main") == 0) {
        emit("    li   $v0, 10             # syscall 10 = exit\n");
        emit("    syscall\n");
    } else {
        emit("    jr   $ra                 # return to caller\n");
    }
}

/* ==========================================================================
 * PART 4 — INSTRUCTION SELECTION
 * ========================================================================*/

/* MIPS mnemonic for each arithmetic / relational / logical TAC opcode.
 * SPIM accepts the three-operand pseudo-instructions used here (mul, div,
 * slt, sgt, sle, sge, seq, sne), expanding them to real instructions. */
static const char* mnemonicFor(TACOp op) {
    switch (op) {
        case TAC_ADD: return "add";
        case TAC_SUB: return "sub";
        case TAC_MUL: return "mul";
        case TAC_DIV: return "div";
        case TAC_LT:  return "slt";
        case TAC_GT:  return "sgt";
        case TAC_LE:  return "sle";
        case TAC_GE:  return "sge";
        case TAC_EQ:  return "seq";
        case TAC_NE:  return "sne";
        /* Topic 5: bitwise and/or.  Only correct for && and || because the
         * TAC_AND/TAC_OR case below first turns both operands into 0 or 1. */
        case TAC_AND: return "and";
        case TAC_OR:  return "or";
        default:      return NULL;
    }
}

/* Emit the .data section: one entry per global declaration. */
static void emitDataSection(TACInstr* head) {
    initGlobalScope();
    emit("# ============ Generated MIPS ============\n");
    emit(".data\n");
    /* The newline string is emitted first and everything after it is word
     * aligned explicitly: .asciiz leaves the location counter on an odd byte,
     * and `lw`/`sw` on a misaligned address raises an address-error exception
     * in SPIM.  Forgetting .align here is a classic first bug. */
    emit("__nl: .asciiz \"\\n\"\n");
    if (countDynamic)
        emit("__icmsg: .asciiz \"instructions executed: \"\n");

    int inFunction = 0;
    for (TACInstr* c = head; c; c = c->next) {
        if (c->op == TAC_FUNC_BEGIN) { inFunction = 1; continue; }
        if (c->op == TAC_FUNC_END)   { inFunction = 0; continue; }
        if (inFunction) continue;                 /* only file-scope declarations */

        if (c->op == TAC_DECL) {
            addGlobalVar(c->result, c->arg1 ? c->arg1 : "int");
            emit(".align 2\n%s: .word 0            # int %s\n",
                    dataLabel(c->result), c->result);
        } else if (c->op == TAC_ARRAY_DECL) {
            int n = atoi(c->arg1);
            addGlobalArray(c->result, n);
            emit(".align 2\n%s: .space %d          # int %s[%d]\n",
                    dataLabel(c->result), n * 4, c->result, n);
        }
    }
    emit("\n.text\n.globl main\n");
}

void generateMIPSFromTAC(const char* filename) {
    out = fopen(filename, "w");
    if (!out) { fprintf(stderr, "Cannot open output file %s\n", filename); exit(1); }

    initRegAlloc();
    staticInstrCount = 0;

    TACList* tac = useUnoptimized ? getUnoptimizedTAC() : getOptimizedTAC();
    if (!tac || !tac->head) {
        fprintf(stderr, "Error: no TAC to translate\n");
        fclose(out);
        return;
    }

    /* Pass 1: globals -> .data */
    emitDataSection(tac->head);

    /* Pass 2: one function at a time */
    for (TACInstr* c = tac->head; c; c = c->next) {

        if (c->op != TAC_FUNC_BEGIN) continue;   /* file-scope decls already done */

        currentFunc = c->result;
        frameSize   = layoutFrame(c);
        trace("\n  Activation record for '%s': %d bytes\n", currentFunc, frameSize);
        printSymTab();
        paramIndex  = 0;
        argBufCount = 0;
        initRegAlloc();

        emitPrologue(currentFunc, frameSize);

        for (TACInstr* i = c->next; i && i->op != TAC_FUNC_END; i = i->next) {
            switch (i->op) {

            /* ---------- storage declarations: no code, just a comment ----- */
            case TAC_DECL: {
                Symbol* s = lookupSymbol(i->result);
                emit("    # int %s  ->  %d($sp)\n", i->result, s ? s->offset : -1);
                break;
            }
            case TAC_ARRAY_DECL: {
                Symbol* s = lookupSymbol(i->result);
                emit("    # int %s[%s]  ->  %d($sp)\n",
                        i->result, i->arg1, s ? s->offset : -1);
                break;
            }

            /* ---------- parameters arrive in $a0-$a3 --------------------- */
            case TAC_PARAM: {
                Symbol* s = lookupSymbol(i->result);
                if (paramIndex >= MAX_ARGS) {
                    fprintf(stderr,
                        "codegen: function '%s' declares more than %d parameters; "
                        "this compiler passes arguments in $a0-$a3 only.\n",
                        currentFunc, MAX_ARGS);
                    exit(1);
                }
                emit("    sw   $a%d, %d($sp)        # parameter %s\n",
                        paramIndex, s->offset, i->result);
                paramIndex++;
                break;
            }

            /* ---------- arithmetic, comparison ---------------------------- */
            case TAC_ADD: case TAC_SUB: case TAC_MUL: case TAC_DIV:
            case TAC_LT:  case TAC_GT:  case TAC_LE:  case TAC_GE:
            case TAC_EQ:  case TAC_NE:
            {
                int a = operandReg(i->arg1);
                int b = operandReg(i->arg2);
                int d = defReg(i->result);
                emit("    %-4s $t%d, $t%d, $t%d       # %s = %s %s %s\n",
                        mnemonicFor(i->op), d, a, b,
                        i->result, i->arg1, mnemonicFor(i->op), i->arg2);
                break;
            }

            case TAC_NEG: {
                int a = operandReg(i->arg1);
                int d = defReg(i->result);
                emit("    sub  $t%d, $zero, $t%d     # %s = -%s\n", d, a, i->result, i->arg1);
                break;
            }

/* --------------------------------------------------------------
 * TODO (Topic 5)
 * LOGICAL OPERATORS.  The trap here is that MIPS `and` and `or` are
 * BITWISE:  2 and 1  is 0, but in C  2 && 1  is 1.  So normalize each
 * operand to exactly 0 or 1 first ( sne $t, $operand, $zero ) and
 * only then apply the bitwise instruction.
 *   !x  is just  seq $d, $x, $zero.
 * -------------------------------------------------------------- */
            /* WHY NOT NORMALIZE IN PLACE?
             * $ta and $tb may be the cache registers that still hold the
             * VARIABLES named in arg1/arg2.  Writing 0/1 into them would
             * silently change those variables' values for every later
             * instruction (x = 5; print(x && 1); print(x) would print 1).
             * So the operands are only READ:
             *   $v1 <- (b != 0)   scratch; $v1 is never used by the cache
             *   $td <- (a != 0)   the destination, safe even if d == a or d == b
             *   $td <- $td and/or $v1
             * $v1 is read before $td is written, so d == b is also safe.
             *
             * NOTE: both sides are always evaluated (no short-circuit),
             * following the course checklist.  C would skip the right side
             * of `0 && x` / `1 || x`; that matters only when the right side
             * has a side effect (a call) or could fault (x / 0). */
            case TAC_AND: case TAC_OR: {
                int a = operandReg(i->arg1);
                int b = operandReg(i->arg2);
                int d = defReg(i->result);
                emit("    sne  $v1, $t%d, $zero     # (%s != 0) -> 0/1\n", b, i->arg2);
                emit("    sne  $t%d, $t%d, $zero     # (%s != 0) -> 0/1\n", d, a, i->arg1);
                emit("    %-4s $t%d, $t%d, $v1       # %s = %s %s %s\n",
                        mnemonicFor(i->op), d, d,
                        i->result, i->arg1, i->op == TAC_AND ? "&&" : "||", i->arg2);
                break;
            }
            case TAC_NOT: {
                int a = operandReg(i->arg1);
                int d = defReg(i->result);
                emit("    seq  $t%d, $t%d, $zero     # %s = !%s\n", d, a, i->result, i->arg1);
                break;
            }
            /* ---------- assignment --------------------------------------- */
            case TAC_ASSIGN: {
                int a = operandReg(i->arg1);
                int d = defReg(i->result);
                if (a != d) emit("    move $t%d, $t%d            # %s = %s\n", d, a, i->result, i->arg1);
                break;
            }

            /* ---------- print: syscall 1 (int) then syscall 4 (newline) --- */
            case TAC_PRINT: {
                int a = operandReg(i->arg1);
                emit("    move $a0, $t%d            # print %s\n", a, i->arg1);
                emit("    li   $v0, 1\n    syscall\n");
                emit("    la   $a0, __nl\n    li   $v0, 4\n    syscall\n");
                break;
            }

            /* ---------- control flow -------------------------------------
             * Registers are flushed at every label and every branch, because
             * two different paths may reach the same point with different
             * values cached.  Flushing is the simple, always-correct choice;
             * eliminating redundant flushes is a classic optimisation
             * exercise (see the Topic 4 activities).                       */
            case TAC_LABEL:
                flushRegisters("control-flow join");
                emit("%s:\n", i->result);
                break;

            case TAC_GOTO:
                flushRegisters("before branch");
                emit("    j    %s\n", i->arg1 ? i->arg1 : i->result);
                break;

            case TAC_IF_FALSE: {
                int a = operandReg(i->arg1);
                emit("    # if !%s goto %s\n", i->arg1, i->arg2);
                int t = a;
                flushRegisters("before conditional branch");
                emit("    beq  $t%d, $zero, %s\n", t, i->arg2);
                break;
            }
            case TAC_IF_TRUE: {
                int a = operandReg(i->arg1);
                emit("    # if %s goto %s\n", i->arg1, i->arg2);
                int t = a;
                flushRegisters("before conditional branch");
                emit("    bne  $t%d, $zero, %s\n", t, i->arg2);
                break;
            }


            /* ---------- calls --------------------------------------------- */
            case TAC_ARG:
                if (argBufCount < (int)(sizeof argBuf / sizeof argBuf[0]))
                    argBuf[argBufCount++] = i->arg1;
                break;

            case TAC_CALL: {
                int n = atoi(i->arg2 ? i->arg2 : "0");
                if (n > MAX_ARGS) {
                    fprintf(stderr, "codegen: call to '%s' passes %d arguments; "
                                    "this compiler supports at most %d ($a0-$a3).\n",
                            i->arg1, n, MAX_ARGS);
                    exit(1);
                }
                /* A call consumes the LAST n buffered arguments, which keeps
                 * nested calls such as f(1, g(2)) in the right order. */
                int first = argBufCount - n;
                if (first < 0) first = 0;

                /* Materialise arguments into $a0-$a3 while $t regs are still
                 * valid, THEN flush, THEN jump. */
                for (int k = 0; k < n; k++) {
                    const char* a = argBuf[first + k];
                    Symbol* s = lookupSymbol(a);
                    if (s && s->isArray) {
                        /* Arrays are passed by reference: hand over the base address */
                        int r = arrayBaseReg(a);
                        emit("    move $a%d, $t%d            # argument %s (array base)\n", k, r, a);
                        releaseReg(r);
                    } else {
                        int r = operandReg(a);
                        emit("    move $a%d, $t%d            # argument %s\n", k, r, a);
                    }
                }
                argBufCount = first;

                flushRegisters("caller-saved registers before call");
                emit("    jal  %s\n", funcLabel(i->arg1));

                int d = defReg(i->result);
                emit("    move $t%d, $v0            # %s = return value\n", d, i->result);
                break;
            }

            case TAC_RETURN:
                if (i->arg1) {
                    int a = operandReg(i->arg1);
                    emit("    move $v0, $t%d            # return %s\n", a, i->arg1);
                }
                flushRegisters("before return");
                emit("    j    %s__epilogue\n", funcLabel(currentFunc));
                break;

            /* ---------- arrays -------------------------------------------- */
            case TAC_ARRAY_LOAD: {                /* result = arr[index] */
                int addr = elementAddrReg(i->arg1, i->arg2);
                int d    = defReg(i->result);
                emit("    lw   $t%d, 0($t%d)         # %s = %s[%s]\n",
                        d, addr, i->result, i->arg1, i->arg2);
                releaseReg(addr);
                break;
            }
            case TAC_ARRAY_STORE: {               /* arr[index] = value */
                int val  = operandReg(i->result);
                int addr = elementAddrReg(i->arg1, i->arg2);
                emit("    sw   $t%d, 0($t%d)         # %s[%s] = %s\n",
                        val, addr, i->arg1, i->arg2, i->result);
                releaseReg(addr);
                break;
            }

            default:
                break;
            }
        }

        flushRegisters("end of function body");
        emitEpilogue(currentFunc, frameSize);
    }

    fclose(out);
}
