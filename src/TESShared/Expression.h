// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Expression.h).
#ifndef TESSHARED_EXPRESSION_H
#define TESSHARED_EXPRESSION_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/GenericStack.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESScript.h"
#include "Types.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/TESScriptVariable.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
#ifdef VIBLIVION_OBSE
#include <cstddef>
#include <memory>
#endif

// Scratch buffer of the script runner.
// Type location src: OR PDB.
// CLASS CExpression. Name src: OR PDB
class CExpression
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EXPRESSION_ERROR ExpressionError() { return m_ExpressionError; }
    // FUNCTION PC1.2.1 0x004F32E0 XB1.2.1 ? PC1.2 0x004F3340 PC1.1 0x004E9020 PC1.0 0x004E94E0 XB1.0 ?.
    CExpression();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~CExpression();
    // Evaluates a compiled expression. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F3620 XB1.2.1 0x82236A78 PC1.2 0x004F3680 PC1.1 0x004E9370 PC1.0 0x004E9830 XB1.0 ?.
    double Eval(const char* sptr, TESObjectREFR* apFunctionOwner, TESObjectREFR* apContainer, Script* script,
        ScriptLocals* scriptLocals, SInt32 postfixSize, bool abEndian);
private:
    // Records an evaluation error and logs its text.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F3300 XB1.2.1 ? PC1.2 0x004F3360 PC1.1 0x004E8D10 PC1.0 0x004E91D0 XB1.0 ?.
    void SetError(EXPRESSION_ERROR errorCode);
public:
    // Reads the next token of a compiled expression.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F3320 XB1.2.1 0x82236670 PC1.2 0x004F3380 PC1.1 0x004E8D30 PC1.0 0x004E91F0 XB1.0 ?.
    UInt32 GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData);

private:
#ifdef VIBLIVION_OBSE
    UInt32 GetNextTokenBounded(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian,
        char** apScriptData, const char* apInputEnd);
#endif
    EXPRESSION_ERROR m_ExpressionError;                  // 000. Name src: OR PDB
    char m_Infix[0x200];             // 004 the bracketed infix being converted. Name src: OR PDB
    char m_Postfix[0x200];           // 204 the postfix output. Name src: OR PDB
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;   // 404 operator stack of InfixToPostfix. Name src: OR PDB
    Stack<ExpressionOperand, 32> m_operandStack;       // 508. Name src: OR PDB
#ifdef VIBLIVION_OBSE
    static constexpr size_t kObseExprBufSize = 0x4000;
    std::unique_ptr<char[]> m_pObseScratch;
#endif
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4080 XB1.2.1 0x82236360 PC1.2 0x004F40E0 PC1.1 0x004E9040 PC1.0 0x004E9500 XB1.0 ?.
    char* InfixToPostfix(char* apInfix, UInt32& auiSize);
};

static_assert(sizeof(CExpression) <= 4096, "Keep CExpression small for 1 MB Switch/POSIX thread stacks");

extern const char* expressionErrors[7];

#endif // TESSHARED_EXPRESSION_H
