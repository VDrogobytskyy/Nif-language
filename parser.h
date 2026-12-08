#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "multi.h"
#include "semantic.h"
#include <map>
#include <utility>
#include <fstream>
#include <iomanip>
#include <set>

struct CilRecord {
    std::string name;
    std::vector<std::pair<std::string, std::string>> fields; // {fieldName, nifType}
};

struct CilGlobal {
    std::string cilName;
    std::string nifType;
    std::string cilType;
};

struct CodeModule{
    std::string name;
    std::string returnType = "Void";
    std::string nifReturnType = "Void";
    int arity = 0; // к-сть параметрів
    std::vector<FuncParam> params;
    std::vector<std::pair<std::string, std::string>> postfixCode;
    std::map<std::string, int> tableOfLabels;

    std::vector<std::pair<std::string, std::string>> psmVars;
    std::map<std::string, std::string> psmVarTypes;
    std::vector<std::pair<std::string, std::string>> loopLabels;

    std::unordered_map<std::string, std::string> pendingPsmNames;
    std::set<std::string> calledFuncs;
    std::string exitLabel;

    // КП5: структури модуля для CIL (.NET CLR)
    std::vector<std::pair<std::string, std::string>> cilLocals;
    std::set<std::string> cilUsedNames;
    std::vector<std::string> cilCode;
    std::unordered_map<std::string, std::string> pendingCilNames;
};

class Parser {
    private:
        std::vector<SymbolRow> tableOfSymb;
        int len_tableOfSymb;
        int numRow;          // поточний номер запису в таблиці
        int indt;            // поточна глибина відступу для консольного дерева
        const int stepIndt = 2; // крок відступу
        bool trace;          // чи друкувати красиве дерево розбору

        std::vector<FuncParam> pendingParams;
        bool hasReturn = false;
        // Допоміжні методи навігації та відступів
        std::string nextIndt();
        std::string predIndt();
        SymbolRow getSymb();
        bool isStartOfExpression(const SymbolRow& s);
        void failParse(const std::string& errorType, const std::string& expected = "");
        bool parseToken(const std::string& lexeme, const std::string& token);

        // 1. Верхній рівень та оголошення
        void parseProgram();
        void parseModuleItem();
        void parseImportDeclaration();
        void parseTypeAliasDeclaration();
        void parseRecordDeclaration();
        void parseFieldDeclaration();
        void parseFunctionDeclaration();
        void parseParameters();
        void parseParameter();
        std::string parseType();
        std::string parseReturnType();
        void parseVariableDeclaration();
        void parseConstantDeclaration();

        // 2. Блоки та інструкції керування
        void parseBlock();
        void parseBlockItem();
        void parseStatement();
        void parseIfStatement();
        void parseWhileStatement();
        void parseForStatement();
        void parseInputStatement();
        void parseOutputStatement();
        void parseReturnStatement();
        void parseBreakStatement();
        void parseContinueStatement();
        void parseIdentifierStatement(); // Присвоювання LValue = Expr або виклик функції

        std::string parseExpression();
        std::string parseLogicalOrExpr();
        std::string parseLogicalAndExpr();
        std::string parseEqualityExpr();
        std::string parseRelationalExpr();
        std::string parseAddExpr();
        std::string parseMultExpr();
        std::string parsePowerExpr();
        std::string parseUnaryExpr();
        std::string parsePostfixExpr();
        std::string parsePrimaryExpr();
        int parseArguments(const FuncSymb* fn);
        void parseArgument(const FuncParam* expectedParam, int argIdx);
        std::string parseLValueAddress(const SymbolRow& id, VarSymb* varInfo, bool checkConst, bool allowPsmUnsupported, const std::string& psmCtx);

        semantic sem;

        std::string checkBinaryOp(const std::string& lType, const std::string& op, const std::string& rType, int line);

        std::map<std::string, CodeModule> modules;
        std::vector<std::string> moduleOrder;
        CodeModule* curMod = nullptr;

        int labelCounter = 0;

        bool psmSupported = true;
        std::string psmUnsupportedMsg;

        std::vector<CilRecord> cilRecords;
        std::vector<CilGlobal> cilGlobals;
        std::set<std::string> cilGlobalNames;

        std::string exitLabel;        // мітка кінця програми (для return у main)
        void postfixCodeGen(const std::string& lex, const std::string& tok);
        std::string createLabel();
        void setValLabel(const std::string& label);
        void placeLabel(const std::string& label);
        std::string toPsmType(const std::string& nifType, int line);
        std::string registerPsmVar(const std::string& name, const std::string& nifType, int line);
        std::string psmName(const std::string& name);
        void genUnsupported(const std::string& what, int line);
        void genIntToDoubleAt(size_t pos);
        std::string genBinaryOp(const std::string& lType, const std::string& op, const std::string& rType, size_t lEnd, size_t lEndCil, int line);

        // КП5: допоміжні методи генерації CIL (.NET CLR)
        std::string cilId(const std::string& name) const;
        std::string toCilType(const std::string& nifType) const;
        std::string toCilTypeToken(const std::string& nifType) const;
        std::string toCilParamType(const FuncParam& p) const;
        std::string registerCilLocal(const std::string& name, const std::string& nifType);
        std::string registerCilGlobal(const std::string& name, const std::string& nifType);
        void cilCodeGen(const std::string& instr);
        void cilInsertAt(size_t pos, const std::string& instr);
        void emitCilConvR8();
        void emitCilConvR8At(size_t pos);
        void emitCilVarAddress(const VarSymb* v);
        void emitCilVarLoad(const VarSymb* v);
        void emitCilLoadIndirect(const std::string& nifType);
        void emitCilStoreIndirect(const std::string& nifType);
        void emitCilArrayLoad(const std::string& elemType);
        void emitCilDefaultArrayInit(const VarSymb* v);
        void emitCilInitRecordArrays(const VarSymb* v, const std::string& recType, const std::vector<std::string>& prefixInstrs);
        void emitCilDefaultReturn(const std::string& nifType);
        void emitCilCall(const FuncSymb* fn);
        void emitCilPrint(const std::string& exprType);
        void emitCilReadConvert(const std::string& targetType);

    public:
        Parser(const std::vector<SymbolRow>& symbols, bool enableTrace = true);
        bool run();

        void printPostfixCode();
        bool savePostfixCode(const std::string& fileName);
        void saveModule(const CodeModule& mod, const std::string& filePath, const std::string& baseName);

        // КП5: вивід та збереження CIL (.il)
        void printCilCode();
        bool saveCilCode(const std::string& fileName);
};