#include "parser.h"


// Конструктор: приймає вектор карток-токенів від Lexer
Parser::Parser(const std::vector<SymbolRow>& symbols, bool enableTrace) 
    : tableOfSymb(symbols), len_tableOfSymb(symbols.size()), numRow(0), indt(0), trace(enableTrace) {
        modules["main"] = CodeModule{};
        modules["main"].name = "main";
        modules["main"].returnType = "void";
        modules["main"].nifReturnType = "Void";
        modules["main"].arity = 0;
        moduleOrder.push_back("main");
        curMod = &modules["main"];
    }

// Збільшити відступ
std::string Parser::nextIndt() {
    indt += stepIndt;
    return std::string(indt, ' ');
}

// Зменшити відступ
std::string Parser::predIndt() {
    indt = std::max(0, indt - stepIndt);
    return std::string(indt, ' ');
}

// Прочитати поточний токен під курсором без зсуву
SymbolRow Parser::getSymb() {
    if (numRow < len_tableOfSymb) {
        return tableOfSymb[numRow];
    }
    return {numRow > 0 ? tableOfSymb.back().line : 1, "EOF", "EOF", ""};
}

// Перевірка, чи може токен бути початком виразу
bool Parser::isStartOfExpression(const SymbolRow& s) {
    if (s.token == "unsigned_int" || s.token == "unsigned_double" || 
        s.token == "bool_const" || s.token == "string_const" || 
        s.token == "identifier" || s.lexeme == "(" || 
        s.lexeme == "+" || s.lexeme == "-" || s.lexeme == "!") {
        return true;
    }
    return false;
}

void Parser::failParse(const std::string& errorType, const std::string& expected) {
    SymbolRow s = getSymb();
    std::cerr << "\n[Parser ERROR] In line " << s.line << ": " << errorType << "\n";
    std::cerr << "\"Found: '" << s.lexeme << "' (token: " << s.token << ")\n";
    if (!expected.empty()) {
        std::cerr << "\tExpected: " << expected << "\n";
    }
    std::cerr << "\tPosition in table of symbol: record № " << (numRow + 1) << " of " << len_tableOfSymb << "\n";
    exit(1);
}

// Перевірка та споживання очікуваного термінала
bool Parser::parseToken(const std::string& lexeme, const std::string& token) {
    if (numRow >= len_tableOfSymb) {
        std::cerr << "\n[Parser ERROR] Unexpected program end!\n";
        std::cerr << "\tWaited: '" << lexeme << "' (" << token << ")\n";
        exit(1001);
    }

    SymbolRow s = tableOfSymb[numRow];
    bool match = false;
    if (!lexeme.empty()) {
        match = (s.lexeme == lexeme && s.token == token);
    } else {
        match = (s.token == token);
    }

    if (match) {
        if (trace) {
            std::string in = nextIndt();
            std::cout << in << "parseToken: In line " << s.line 
                      << " found ('" << s.lexeme << "', " << s.token << ")\n";
            predIndt();
        }
        numRow++; // зсуваємо курсор на наступний токен
        return true;
    } else {
        std::string exp = (!lexeme.empty() ? ("'" + lexeme + "' (token: " + token + ")") : ("token " + token));
        failParse("token mismatch", exp);
        return false;
    }
}

// Головна функція запуску
bool Parser::run() {
    if (trace) std::cout << "\n>>> Початок семантичного аналізу <<<\n";
    parseProgram();
    if (modules.count("main")) {
        CodeModule* saved = curMod;
        curMod = &modules["main"];
        if (!modules["main"].exitLabel.empty()) {
            placeLabel(modules["main"].exitLabel);
        }
        if (curMod->cilCode.empty() || curMod->cilCode.back() != "ret") {
            cilCodeGen("ret");
        }
        curMod = saved;
    }
    if (trace) std::cout << "\n>>> Семантичний аналіз завершився успішно! <<<\n";
    return true;
}

// Program = { ModuleItem }
void Parser::parseProgram() {
    if (trace) std::cout << nextIndt() << "parseProgram():" << std::endl;
    while (numRow < len_tableOfSymb) {
        parseModuleItem();
    }
    if (trace) predIndt();
}

// ModuleItem = Import | TypeAlias | Record | Fun | Var | Let | Statement
void Parser::parseModuleItem() {
    SymbolRow s = getSymb();
    if (trace) std::cout << nextIndt() << "parseModuleItem():" << std::endl;

    if (s.lexeme == "import") parseImportDeclaration();
    else if (s.lexeme == "typealias") parseTypeAliasDeclaration();
    else if (s.lexeme == "record") parseRecordDeclaration();
    else if (s.lexeme == "fun") parseFunctionDeclaration();
    else if (s.lexeme == "var") parseVariableDeclaration();
    else if (s.lexeme == "let") parseConstantDeclaration();
    else parseStatement(); // Топ-левел інструкції (script style)

    if (trace) predIndt();
}

// import Identifier
void Parser::parseImportDeclaration() {
    if (trace) std::cout << nextIndt() << "parseImportDeclaration():" << std::endl;
    parseToken("import", "keyword");
    parseToken("", "identifier");
    if (trace) predIndt();
}

// typealias Identifier = Type
void Parser::parseTypeAliasDeclaration() {
    if (trace) std::cout << nextIndt() << "parseTypeAliasDeclaration():" << std::endl;
    parseToken("typealias", "keyword");
    SymbolRow aliasId = getSymb();
    parseToken("", "identifier");
    parseToken("=", "assign_op");
    std::string realType = parseType();
    
    sem.declareTypealias(aliasId.lexeme, realType);
    if (trace) predIndt();
}

// record Identifier { var ... }
void Parser::parseRecordDeclaration() {
    if (trace) std::cout << nextIndt() << "parseRecordDeclaration():" << std::endl;
    parseToken("record", "keyword");
    SymbolRow recId = getSymb();

    parseToken("", "identifier");
    parseToken("{", "brackets_op");

    std::unordered_map<std::string, std::string> fields;
    CilRecord cilRec;
    cilRec.name = recId.lexeme;
    while (getSymb().lexeme == "var") {
        parseToken("var", "keyword");
        SymbolRow fId = getSymb();
        parseToken("", "identifier");
        parseToken(":", "punct");
        std::string fType = parseType();
        if (fields.count(fId.lexeme)) {
            std::cerr << "[Semantic Error]\nIn line: " << fId.line
                      << ": DuplicateField - record '" << recId.lexeme
                      << "' already contains field '" << fId.lexeme << "'\n" << std::endl;
            exit(1);
        }
        fields[fId.lexeme] = fType;
        cilRec.fields.push_back({fId.lexeme, fType});
    }

    parseToken("}", "brackets_op");

    sem.declareRecord(recId.lexeme, fields);
    cilRecords.push_back(cilRec);

    if (trace) predIndt();
}

void Parser::parseFieldDeclaration() {
    if (trace) std::cout << nextIndt() << "parseFieldDeclaration():" << std::endl;
    parseToken("var", "keyword");
    parseToken("", "identifier");
    parseToken(":", "punct");
    parseType();
    if (trace) predIndt();
}

// fun Identifier( [Parameters] ) : ReturnType Block
void Parser::parseFunctionDeclaration() {
    if (trace) std::cout << nextIndt() << "parseFunctionDeclaration():" << std::endl;
    parseToken("fun", "keyword");
    SymbolRow fn = getSymb();

    parseToken("", "identifier");
    parseToken("(", "brackets_op");

    pendingParams.clear();

    if (getSymb().lexeme != ")") {
        parseParameters();
    }
    parseToken(")", "brackets_op");
    parseToken(":", "punct");
    std::string return_type = parseReturnType();

    sem.declareFunc(fn.lexeme, return_type, pendingParams, fn.line);

    // ===== КП4: перемикання активного модуля на модуль функції =====
    std::string fnName = fn.lexeme;
    bool isMain = (fnName == "main");
    CodeModule* prevMod = curMod;
    if (!isMain) {
        CodeModule& newMod = modules[fnName];
        newMod.name = fnName;
        newMod.returnType = toPsmType(return_type, fn.line);
        newMod.nifReturnType = return_type;
        newMod.arity = static_cast<int>(pendingParams.size());
        newMod.params = pendingParams;
        newMod.exitLabel = "";
        for (const auto& p : pendingParams) {
            newMod.cilUsedNames.insert(p.name);
        }
        moduleOrder.push_back(fnName);
        curMod = &newMod;
    }
    hasReturn = false;
    parseBlock();
    if (!isMain) {
        // Якщо функція типу Void не завершилась інструкцією RET — додаємо її автоматично
        if (curMod->postfixCode.empty() || curMod->postfixCode.back().first != "RET") {
            if (return_type == "Void") {
                postfixCodeGen("RET", "RET");
            }
        }
        if (!curMod->exitLabel.empty()) {
            placeLabel(curMod->exitLabel);
            if (return_type == "Void" && (curMod->postfixCode.empty() || curMod->postfixCode.back().first != "RET")) {
                postfixCodeGen("RET", "RET");
            }
        }
        // КП5: гарантуємо коректну кінцівку CIL-методу (CLR JIT вимагає ret у кінці потоку)
        if (curMod->cilCode.empty() || curMod->cilCode.back() != "ret") {
            if (return_type == "Void") cilCodeGen("ret");
            else emitCilDefaultReturn(return_type);
        }
        curMod = prevMod; // повертаємо генерацію назад у головний модуль (main)
    }

    if (return_type != "Void" && !hasReturn) {
        std::cerr << "[Semantic Error]\nIn line: " << fn.line 
                  << ": MissingReturnStatement - function '" << fn.lexeme 
                  << "' with return type '" << return_type << "' must contain a return statement\n" << std::endl;
        exit(1);
    }

    if (trace) predIndt();
}

void Parser::parseParameters() {
    if (trace) std::cout << nextIndt() << "parseParameters():" << std::endl;
    parseParameter();
    while (getSymb().lexeme == ",") {
        parseToken(",", "punct");
        parseParameter();
    }
    if (trace) predIndt();
}

// [ 'ref' ] Identifier ':' Type
void Parser::parseParameter() {
    if (trace) std::cout << nextIndt() << "parseParameter():" << std::endl;
    bool isRef = false;

    if (getSymb().lexeme == "ref") {
        SymbolRow refTok = getSymb();
        isRef = true;
        parseToken("ref", "keyword");
        genUnsupported("pass-by-reference parameter 'ref'", refTok.line); // КП4
    }
    SymbolRow id = getSymb();
    parseToken("", "identifier");
    parseToken(":", "punct");
    std::string type = parseType();
    
    pendingParams.push_back({id.lexeme, type, isRef});

    if (trace) predIndt();
}
// Type = ScalarType | ArrayType '[' Type ']' | UserType
std::string Parser::parseType() {
    if (trace) std::cout << nextIndt() << "parseType():" << std::endl;
    SymbolRow s = getSymb();

    std::string returned_type_value = "";

    if (s.lexeme == "[") {
        parseToken("[", "brackets_op");
        std::string innerType = parseType();
        parseToken("]", "brackets_op");
        returned_type_value = "[" + innerType + "]"; 
    } else if (s.token == "type_name") {
        returned_type_value = s.lexeme;
        parseToken(s.lexeme, "type_name");
    } else if (s.token == "identifier") {
        returned_type_value = s.lexeme;
        parseToken("", "identifier");
        
        if (sem.hasTypealias(returned_type_value)) {
            returned_type_value = sem.getTypealias(returned_type_value);
        }
    } else {
        failParse("Incorrect data type", "Int, Double, Bool, String, [Type] or user type");
    }
    if (trace) predIndt();

    return returned_type_value;
}

std::string Parser::parseReturnType() {
    if (trace) std::cout << nextIndt() << "parseReturnType():" << std::endl;
    std::string type = "Void";

    if (getSymb().lexeme == "Void") {
        parseToken("Void", "type_name");
        type = "Void";
    } else {
        type = parseType();
    }
    if (trace) predIndt();

    return type;
}

// var Identifier ':' Type [ '=' Expression ]
void Parser::parseVariableDeclaration() {
    if (trace) std::cout << nextIndt() << "parseVariableDeclaration():" << std::endl;
    parseToken("var", "keyword");

    SymbolRow id = getSymb();
    parseToken("", "identifier");
    parseToken(":", "punct");

    std::string delcared_type = parseType();

    sem.declareVar(id.lexeme, delcared_type, false, id.line);

    // КП4: реєструємо змінну для секції .vars
    std::string pName = registerPsmVar(id.lexeme, delcared_type, id.line);
    VarSymb* v = sem.findVar(id.lexeme);
    if (v) v->psmName = pName;

    // КП5: реєструємо змінну в CLR (глобальна -> static field, локальна -> .locals)
    if (v) {
        if (sem.scopeDepth() == 1 && curMod && curMod->name == "main") {
            v->storage = VarStorage::Global;
            v->cilName = registerCilGlobal(id.lexeme, delcared_type);
        } else {
            v->storage = VarStorage::Local;
            v->cilName = registerCilLocal(id.lexeme, delcared_type);
        }
    }

    if (getSymb().lexeme == "=") {
        parseToken("=", "assign_op");
        postfixCodeGen(pName, "l-val");                       // КП4
        if (v) emitCilVarAddress(v);                          // КП5
        std::string expr_Type = parseExpression();
        sem.checkAssignType(id.lexeme, expr_Type, id.line);
        if (delcared_type == "Double" && expr_Type == "Int") { // КП4/КП5: Int -> Double
            postfixCodeGen("i2f", "conv");
            emitCilConvR8();
        }
        postfixCodeGen("=", "assign_op");                     // КП4
        emitCilStoreIndirect(delcared_type);                  // КП5
    } else if (v && delcared_type.size() > 2 && delcared_type.front() == '[' && delcared_type.back() == ']') {
        emitCilDefaultArrayInit(v);                           // КП5: виділення пам'яті масиву [T]
    } else if (v && sem.hasRecord(delcared_type)) {
        emitCilInitRecordArrays(v, delcared_type, {});        // КП5: ініціалізація масивів у полях record
    }
    if (trace) predIndt();
}

// let Identifier ':' Type '=' Expression
void Parser::parseConstantDeclaration() {
    if (trace) std::cout << nextIndt() << "parseConstantDeclaration():" << std::endl;
    parseToken("let", "keyword");

    SymbolRow id = getSymb();
    parseToken("", "identifier");
    parseToken(":", "punct");

    std::string delcared_type = parseType();
    sem.declareVar(id.lexeme, delcared_type, true, id.line);

    // КП4: реєструємо константу в секції .vars
    std::string pName = registerPsmVar(id.lexeme, delcared_type, id.line);
    VarSymb* v = sem.findVar(id.lexeme);
    if (v) v->psmName = pName;

    // КП5: реєструємо константу в CLR
    if (v) {
        if (sem.scopeDepth() == 1 && curMod && curMod->name == "main") {
            v->storage = VarStorage::Global;
            v->cilName = registerCilGlobal(id.lexeme, delcared_type);
        } else {
            v->storage = VarStorage::Local;
            v->cilName = registerCilLocal(id.lexeme, delcared_type);
        }
    }

    parseToken("=", "assign_op");
    postfixCodeGen(pName, "l-val");                           // КП4
    if (v) emitCilVarAddress(v);                              // КП5
    std::string expr_Type = parseExpression();
    sem.checkAssignType(id.lexeme, expr_Type, id.line);
    if (delcared_type == "Double" && expr_Type == "Int") {    // КП4/КП5
        postfixCodeGen("i2f", "conv");
        emitCilConvR8();
    }
    postfixCodeGen("=", "assign_op");                         // КП4
    emitCilStoreIndirect(delcared_type);                      // КП5
    if (trace) predIndt();
}
// Block = '{' { BlockItem } '}'
void Parser::parseBlock() {
    if (trace) std::cout << nextIndt() << "parseBlock():" << std::endl;
    sem.enter_scope();

    for (const auto& p : pendingParams) {
        sem.declareVar(p.name, p.type, p.isConst, getSymb().line);
        VarSymb* v = sem.findVar(p.name);
        if (v) {
            v->isAssigned = true;
            // КП4: прив'язка PSM-імені для параметра функції або ітератора циклу for
            if (curMod) {
                auto it = curMod->pendingPsmNames.find(p.name);
                if (it != curMod->pendingPsmNames.end()) {
                    v->psmName = it->second;
                    curMod->pendingPsmNames.erase(it);
                } else {
                    std::string pName = registerPsmVar(p.name, p.type, getSymb().line);
                    v->psmName = pName;
                }
                // КП5: прив'язка CIL-імені
                auto cit = curMod->pendingCilNames.find(p.name);
                if (cit != curMod->pendingCilNames.end()) {
                    v->storage = VarStorage::Local;
                    v->cilName = cit->second;
                    curMod->pendingCilNames.erase(cit);
                } else {
                    v->storage = p.isRef ? VarStorage::RefParam : VarStorage::Param;
                    v->cilName = p.name;
                }
            }
        }
    }

    pendingParams.clear();

    parseToken("{", "brackets_op");
    while (numRow < len_tableOfSymb && getSymb().lexeme != "}") {
        parseBlockItem();
    }
    parseToken("}", "brackets_op");
    sem.exit_scope();
    if (trace) predIndt();
}

// BlockItem = Declaration | Statement
void Parser::parseBlockItem() {
    SymbolRow s = getSymb();
    if (trace) std::cout << nextIndt() << "parseBlockItem():" << std::endl;
    if (s.lexeme == "var") parseVariableDeclaration();
    else if (s.lexeme == "let") parseConstantDeclaration();
    else if (s.lexeme == "typealias") parseTypeAliasDeclaration();
    else if (s.lexeme == "record") parseRecordDeclaration();
    else parseStatement();
    if (trace) predIndt();
}

void Parser::parseStatement() {
    SymbolRow s = getSymb();
    if (trace) std::cout << nextIndt() << "parseStatement():" << std::endl;

    if (s.lexeme == "if") parseIfStatement();
    else if (s.lexeme == "while") parseWhileStatement();
    else if (s.lexeme == "for") parseForStatement();
    else if (s.lexeme == "read") parseInputStatement();
    else if (s.lexeme == "print") parseOutputStatement();
    else if (s.lexeme == "return") parseReturnStatement();
    else if (s.lexeme == "break") parseBreakStatement();
    else if (s.lexeme == "continue") parseContinueStatement();
    else if (s.lexeme == "{") parseBlock();
    else if (s.token == "identifier") parseIdentifierStatement();
    else {
        failParse("unexpected start of the instructions", "if, while, for, print, read, return, { or identifier");
    }
    if (trace) predIndt();
}

// if Expression Block [ else ( Block | IfStatement ) ]
void Parser::parseIfStatement() {
    if (trace) std::cout << nextIndt() << "parseIfStatement():" << std::endl;

    SymbolRow s = getSymb();
    parseToken("if", "keyword");

    std::string type = parseExpression();
    if(type != "Bool"){
        std::cerr << "[Semantic Error]\nIn line: " << s.line << ": NonBooleanCondition - require Bool type, got " << type << "\n" << std::endl;
        exit(1);
    }

    // КП4: ПОЛІЗ(cond) mElse JF ПОЛІЗ(then) [mEnd JMP mElse : ПОЛІЗ(else) mEnd :] | [mElse :]
    std::string mElse = createLabel();
    postfixCodeGen(mElse, "label");
    postfixCodeGen("JF", "jf");
    cilCodeGen("brfalse " + mElse);                           // КП5

    parseBlock();
    if (numRow < len_tableOfSymb && getSymb().lexeme == "else") {
        std::string mEnd = createLabel();
        postfixCodeGen(mEnd, "label");
        postfixCodeGen("JMP", "jump");
        cilCodeGen("br " + mEnd);                             // КП5
        placeLabel(mElse);

        parseToken("else", "keyword");
        if (getSymb().lexeme == "if") {
            parseIfStatement();
        } else {
            parseBlock();
        }
        placeLabel(mEnd);
    } else {
        placeLabel(mElse);
    }
    if (trace) predIndt();
}

// while Expression Block
void Parser::parseWhileStatement() {
    if (trace) std::cout << nextIndt() << "parseWhileStatement():" << std::endl;

    SymbolRow s = getSymb();
    parseToken("while", "keyword");
    sem.enter_loop();

    // КП4: mStart : ПОЛІЗ(cond) mEnd JF ПОЛІЗ(body) mStart JMP mEnd :
    std::string mStart = createLabel();
    std::string mEnd = createLabel();
    placeLabel(mStart);

    std::string type = parseExpression();
    if(type != "Bool"){
        std::cerr << "[Semantic Error]\nIn line: " << s.line << ": NonBooleanCondition - require Bool type, got " << type << "\n" << std::endl;
        exit(1);
    }
    postfixCodeGen(mEnd, "label");
    postfixCodeGen("JF", "jf");
    cilCodeGen("brfalse " + mEnd);                            // КП5

    if (curMod) curMod->loopLabels.push_back({mStart, mEnd});
    parseBlock();
    if (curMod) curMod->loopLabels.pop_back();

    postfixCodeGen(mStart, "label");
    postfixCodeGen("JMP", "jump");
    cilCodeGen("br " + mStart);                               // КП5
    placeLabel(mEnd);
    sem.exit_loop();
    if (trace) predIndt();
}

// for Identifier in Expression '..' Expression Block
void Parser::parseForStatement() {
    if (trace) std::cout << nextIndt() << "parseForStatement():" << std::endl;
    parseToken("for", "keyword");
    sem.enter_loop();
    SymbolRow iter = getSymb();
    parseToken("", "identifier");
    parseToken("in", "keyword");

    // КП4: i = start; __forEnd = end;
    //      mCond : i __forEnd <= mEnd JF  body  mStep : i i 1 + =  mCond JMP  mEnd :
    std::string iName   = registerPsmVar(iter.lexeme, "Int", iter.line);
    std::string endName = registerPsmVar("__forEnd", "Int", iter.line);
    std::string cilIName   = registerCilLocal(iter.lexeme, "Int");
    std::string cilEndName = registerCilLocal("__forEnd", "Int");

    postfixCodeGen(iName, "l-val");
    cilCodeGen("ldloca " + cilId(cilIName));
    std::string startType = parseExpression();
    postfixCodeGen("=", "assign_op");
    cilCodeGen("stind.i4");

    parseToken("..", "range_op");

    postfixCodeGen(endName, "l-val");
    cilCodeGen("ldloca " + cilId(cilEndName));
    std::string endType = parseExpression();
    postfixCodeGen("=", "assign_op");
    cilCodeGen("stind.i4");

    if (startType != "Int" || endType != "Int") {
        std::cerr << "[Semantic Error]\nIn line: " << iter.line << ": NonIntegerRange - range bounds must be Int, got "
                  << startType << " .. " << endType << "\n" << std::endl;
        exit(1);
    }

    std::string mCond = createLabel();
    std::string mStep = createLabel();
    std::string mEnd  = createLabel();

    placeLabel(mCond);
    postfixCodeGen(iName, "r-val");
    postfixCodeGen(endName, "r-val");
    postfixCodeGen("<=", "rel_op");
    postfixCodeGen(mEnd, "label");
    postfixCodeGen("JF", "jf");

    cilCodeGen("ldloc " + cilId(cilIName));
    cilCodeGen("ldloc " + cilId(cilEndName));
    cilCodeGen("cgt");
    cilCodeGen("ldc.i4.0");
    cilCodeGen("ceq");
    cilCodeGen("brfalse " + mEnd);

    pendingParams.push_back({iter.lexeme, "Int", false, true});
    if (curMod) curMod->pendingPsmNames[iter.lexeme] = iName;
    if (curMod) curMod->pendingCilNames[iter.lexeme] = cilIName;
    if (curMod) curMod->loopLabels.push_back({mStep, mEnd});
    parseBlock();
    if (curMod) curMod->loopLabels.pop_back();

    placeLabel(mStep);
    postfixCodeGen(iName, "l-val");
    postfixCodeGen(iName, "r-val");
    postfixCodeGen("1", "int");
    postfixCodeGen("+", "math_op");
    postfixCodeGen("=", "assign_op");
    postfixCodeGen(mCond, "label");
    postfixCodeGen("JMP", "jump");

    cilCodeGen("ldloca " + cilId(cilIName));
    cilCodeGen("ldloc " + cilId(cilIName));
    cilCodeGen("ldc.i4 1");
    cilCodeGen("add");
    cilCodeGen("stind.i4");
    cilCodeGen("br " + mCond);

    placeLabel(mEnd);

    sem.exit_loop();
    if (trace) predIndt();
}
// КП5: уніфікований розбір адреси LValue (змінна / поле запису / елемент масиву)
std::string Parser::parseLValueAddress(const SymbolRow& id, VarSymb* varInfo, bool checkConst,
                                       bool allowPsmUnsupported, const std::string& psmCtx) {
    if (!varInfo) {
        std::cerr << "[Semantic Error]\nIn line: " << id.line << ": Undeclared variable!\nvariable: " << id.lexeme << std::endl;
        exit(1);
    }
    if (checkConst && varInfo->isConst && varInfo->isAssigned) {
        std::cerr << "[Semantic Error]\nIn line: " << id.line << ": ConstantModification - cannot reassign const variable: " << id.lexeme << std::endl;
        exit(1);
    }

    std::string currentType = varInfo->VarType;
    bool hasSuffix = false;
    emitCilVarAddress(varInfo);

    while (getSymb().lexeme == "[" || getSymb().lexeme == ".") {
        hasSuffix = true;
        if (allowPsmUnsupported) {
            genUnsupported(psmCtx, id.line); // КП4: попереджає PSM, але не зупиняє КП5
        }
        if (getSymb().lexeme == "[") {
            SymbolRow bracket = getSymb();
            if (!(currentType.size() > 2 && currentType.front() == '[' && currentType.back() == ']')) {
                std::cerr << "[Semantic Error]\nIn line: " << bracket.line
                          << ": NotAnArray - cannot index type: " << currentType << "\n" << std::endl;
                exit(1);
            }
            cilCodeGen("ldind.ref");
            parseToken("[", "brackets_op");
            std::string type = parseExpression();
            if (type != "Int") {
                std::cerr << "[Semantic Error]\nIn line: " << bracket.line
                          << ": InvalidIndexType - must be Int, got: " << type << "\n" << std::endl;
                exit(1);
            }
            parseToken("]", "brackets_op");

            std::string elemType = currentType.substr(1, currentType.size() - 2);
            cilCodeGen("ldelema " + toCilTypeToken(elemType));
            currentType = elemType;
        } else {
            SymbolRow dot = getSymb();
            parseToken(".", "punct");
            SymbolRow field = getSymb();
            parseToken("", "identifier");

            if (!sem.hasRecord(currentType)) {
                std::cerr << "[Semantic Error]\nIn line: " << dot.line
                          << ": NotARecord - cannot access field '" << field.lexeme
                          << "' on type '" << currentType << "'\n" << std::endl;
                exit(1);
            }
            if (!sem.hasRecordField(currentType, field.lexeme)) {
                std::cerr << "[Semantic Error]\nIn line: " << field.line
                          << ": NoSuchField - record '" << currentType
                          << "' does not contain field '" << field.lexeme << "'\n" << std::endl;
                exit(1);
            }
            std::string fieldType = sem.getRecordFieldType(currentType, field.lexeme);
            cilCodeGen("ldflda " + toCilType(fieldType) + " " + cilId(currentType) + "::" + cilId(field.lexeme));
            currentType = fieldType;
        }
    }

    if (!hasSuffix) {
        postfixCodeGen(psmName(id.lexeme), "l-val"); // КП4
    }
    return currentType;
}

// read ( & LValue )
void Parser::parseInputStatement() {
    if (trace) std::cout << nextIndt() << "parseInputStatement():" << std::endl;
    parseToken("read", "keyword");
    parseToken("(", "brackets_op");
    parseToken("&", "ref_op");

    SymbolRow id = getSymb();
    parseToken("", "identifier");
    VarSymb* v = sem.findVar(id.lexeme);

    std::string varType = parseLValueAddress(id, v, true, true, "read() into array element / record field");
    if (v) v->isAssigned = true;

    // КП4: генерація читання з консолі: x l-val INP inp_op [s2i|s2f conv] = assign_op
    postfixCodeGen("INP", "inp_op");
    if (varType == "Int")          postfixCodeGen("s2i", "conv");
    else if (varType == "Double")  postfixCodeGen("s2f", "conv");
    else if (varType != "String")  genUnsupported("read() for type " + varType, id.line);
    postfixCodeGen("=", "assign_op");

    // КП5: CIL-читання (включно з Bool, полями записів та елементами масивів)
    if (varType != "Int" && varType != "Double" && varType != "Bool" && varType != "String") {
        std::cerr << "[Semantic Error]\nIn line: " << id.line
                  << ": UnsupportedReadType - cannot read scalar input into type: " << varType << "\n" << std::endl;
        exit(1);
    }
    cilCodeGen("call string [mscorlib]System.Console::ReadLine()");
    emitCilReadConvert(varType);
    emitCilStoreIndirect(varType);

    parseToken(")", "brackets_op");
    if (trace) predIndt();
}

// print ( [ Arguments ] )
void Parser::parseOutputStatement() {
    if (trace) std::cout << nextIndt() << "parseOutputStatement():" << std::endl;
    parseToken("print", "keyword");
    parseToken("(", "brackets_op");
    if (getSymb().lexeme != ")") {
        SymbolRow argTok = getSymb();
        std::string exprType = parseExpression();
        if (exprType == "Void") {
            std::cerr << "[Semantic Error]\nIn line: " << argTok.line
                      << ": InvalidPrintArgument - cannot print expression of type Void\n" << std::endl;
            exit(1);
        }
        postfixCodeGen("OUT", "out_op");
        emitCilPrint(exprType);
        while (getSymb().lexeme == ",") {
            parseToken(",", "punct");
            argTok = getSymb();
            exprType = parseExpression();
            if (exprType == "Void") {
                std::cerr << "[Semantic Error]\nIn line: " << argTok.line
                          << ": InvalidPrintArgument - cannot print expression of type Void\n" << std::endl;
                exit(1);
            }
            postfixCodeGen("OUT", "out_op");
            emitCilPrint(exprType);
        }
    } else {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine()");
    }
    parseToken(")", "brackets_op");
    if (trace) predIndt();
}
// return [ Expression ]
void Parser::parseReturnStatement() {
    if (trace) std::cout << nextIndt() << "parseReturnStatement():" << std::endl;
    SymbolRow retTok = getSymb();
    hasReturn = true;
    parseToken("return", "keyword");
    if (curMod && curMod->name != "main") {
        bool hasExpr = isStartOfExpression(getSymb()) && (curMod->nifReturnType != "Void" || getSymb().line == retTok.line);
        if (hasExpr) {
            std::string exprType = parseExpression();
            if (curMod->nifReturnType == "Double" && exprType == "Int") {
                postfixCodeGen("i2f", "conv");
                emitCilConvR8();
            } else if (curMod->nifReturnType != exprType) {
                std::cerr << "[Semantic Error]\nIn line: " << retTok.line
                          << ": ReturnTypeMismatch - function '" << curMod->name
                          << "' expects " << curMod->nifReturnType << ", got " << exprType << "\n" << std::endl;
                exit(1);
            }
        } else if (curMod->nifReturnType != "Void") {
            std::cerr << "[Semantic Error]\nIn line: " << retTok.line
                      << ": MissingReturnValue - function '" << curMod->name
                      << "' must return a value of type " << curMod->nifReturnType << "\n" << std::endl;
            exit(1);
        }
        postfixCodeGen("RET", "RET");
        cilCodeGen("ret");
    } else {
        if (isStartOfExpression(getSymb()) && getSymb().line == retTok.line) {
            std::cerr << "[Semantic Error]\nIn line: " << retTok.line
                      << ": ReturnTypeMismatch - function 'main' expects Void, cannot return a value\n" << std::endl;
            exit(1);
        }
        if (curMod) {
            if (curMod->exitLabel.empty()) curMod->exitLabel = createLabel();
            postfixCodeGen(curMod->exitLabel, "label");
            postfixCodeGen("JMP", "jump");
            cilCodeGen("ret");
        }
    }
    if (trace) predIndt();
}

void Parser::parseBreakStatement() {
    if (trace) std::cout << nextIndt() << "parseBreakStatement():" << std::endl;
    SymbolRow s = getSymb();
    sem.loop_control(s.lexeme, s.line);
    parseToken("break", "keyword");
    if (curMod && !curMod->loopLabels.empty()) {
        postfixCodeGen(curMod->loopLabels.back().second, "label");
        postfixCodeGen("JMP", "jump");
        cilCodeGen("br " + curMod->loopLabels.back().second);
    }
    if (trace) predIndt();
}

void Parser::parseContinueStatement() {
    if (trace) std::cout << nextIndt() << "parseContinueStatement():" << std::endl;
    SymbolRow s = getSymb();
    sem.loop_control(s.lexeme, s.line);
    parseToken("continue", "keyword");
    if (curMod && !curMod->loopLabels.empty()) {
        postfixCodeGen(curMod->loopLabels.back().first, "label");
        postfixCodeGen("JMP", "jump");
        cilCodeGen("br " + curMod->loopLabels.back().first);
    }
    if (trace) predIndt();
}
// LValue '=' Expression  АБО  FunctionCall
void Parser::parseIdentifierStatement() {
    if (trace) std::cout << nextIndt() << "parseIdentifierStatement():" << std::endl;
    
    SymbolRow id = getSymb();
    parseToken("", "identifier");

    if (getSymb().lexeme == "(") {
        SymbolRow paren = getSymb();
        FuncSymb* fn = sem.findFunc(id.lexeme);
        if (!fn) {
            std::cerr << "[Semantic Error]\nIn line: " << id.line
                      << ": UndeclaredFunction - function '" << id.lexeme << "' is not declared\n" << std::endl;
            exit(1);
        }

        parseToken("(", "brackets_op");
        int argCount = 0;
        if (getSymb().lexeme != ")") {
            argCount = parseArguments(fn);
        }
        parseToken(")", "brackets_op");

        if (argCount != static_cast<int>(fn->params.size())) {
            std::cerr << "[Semantic Error]\nIn line: " << paren.line
                      << ": ArgumentCountMismatch - function '" << fn->name
                      << "' expects " << fn->params.size()
                      << " arguments, got " << argCount << "\n" << std::endl;
            exit(1);
        }

        // КП4 / КП5: генерація виклику функції
        postfixCodeGen(id.lexeme, "CALL");
        if (curMod) curMod->calledFuncs.insert(id.lexeme);
        if (fn->returnType != "Void") {
            postfixCodeGen("POP", "stack_op");
        }
        emitCilCall(fn);
        if (fn->returnType != "Void") {
            cilCodeGen("pop");
        }
        if (trace) predIndt();
        return;
    }

    VarSymb* varInfo = sem.findVar(id.lexeme);
    std::string currentType = parseLValueAddress(id, varInfo, true, true, "array element / record field assignment");

    if (getSymb().lexeme == "=") {
        parseToken("=", "assign_op");
        std::string expr_Type = parseExpression();
        if (currentType != "" && currentType != (varInfo ? varInfo->VarType : "")) {
            bool all_good = (currentType == expr_Type) || (currentType == "Double" && expr_Type == "Int");
            if (!all_good) {
                std::cerr << "[Semantic Error]\nIn line: " << id.line << ": TypeMismatch - cannot assign: " << expr_Type 
                          << " to element of type: " << currentType << "\n" << std::endl; 
                exit(1);
            }
            if (varInfo) varInfo->isAssigned = true;
        } else {
            sem.checkAssignType(id.lexeme, expr_Type, id.line);
        }
        if (currentType == "Double" && expr_Type == "Int") {    // КП4/КП5: Int -> Double
            postfixCodeGen("i2f", "conv");
            emitCilConvR8();
        }
        postfixCodeGen("=", "assign_op");                     // КП4
        emitCilStoreIndirect(currentType);                    // КП5
    } else {
        failParse("unexpected token after identifier", "'=' (appropriation) або '(' (function call)");
    }
    if (trace) predIndt();
}
// Рівень 1: Expression -> LogicalOrExpr
std::string Parser::parseExpression() {
    if (trace) std::cout << nextIndt() << "parseExpression():" << std::endl;
    std::string type = parseLogicalOrExpr();
    if (trace) predIndt();

    return type;
}

// Рівень 2: LogicalOrExpr -> LogicalAndExpr { '||' LogicalAndExpr }
std::string Parser::parseLogicalOrExpr() {
    if (trace) std::cout << nextIndt() << "parseLogicalOrExpr():" << std::endl;
    std::string type = parseLogicalAndExpr();
    while (getSymb().lexeme == "||") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken("||", "logical_op");
        std::string rType = parseLogicalAndExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 3: LogicalAndExpr -> EqualityExpr { '&&' EqualityExpr }
std::string Parser::parseLogicalAndExpr() {
    if (trace) std::cout << nextIndt() << "parseLogicalAndExpr():" << std::endl;
    std::string type = parseEqualityExpr();
    while (getSymb().lexeme == "&&") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken("&&", "logical_op");
        std::string rType = parseEqualityExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 4: EqualityExpr -> RelationalExpr { ('==' | '!=') RelationalExpr }
std::string Parser::parseEqualityExpr() {
    if (trace) std::cout << nextIndt() << "parseEqualityExpr():" << std::endl;
    std::string type = parseRelationalExpr();
    while (getSymb().lexeme == "==" || getSymb().lexeme == "!=") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken(op.lexeme, "rel_op");
        std::string rType = parseRelationalExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 5: RelationalExpr -> AddExpr { ('<' | '<=' | '>' | '>=') AddExpr }
std::string Parser::parseRelationalExpr() {
    if (trace) std::cout << nextIndt() << "parseRelationalExpr():" << std::endl;
    std::string type = parseAddExpr();
    while (getSymb().lexeme == "<" || getSymb().lexeme == "<=" || 
           getSymb().lexeme == ">" || getSymb().lexeme == ">=") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken(op.lexeme, "rel_op");
        std::string rType = parseAddExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 6: AddExpr -> MultExpr { ('+' | '-') MultExpr }
std::string Parser::parseAddExpr() {
    if (trace) std::cout << nextIndt() << "parseAddExpr():" << std::endl;
    std::string type = parseMultExpr();
    while (getSymb().lexeme == "+" || getSymb().lexeme == "-") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken(op.lexeme, "add_op");
        std::string rType = parseMultExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 7: MultExpr -> PowerExpr { ('*' | '/' | '%') PowerExpr }
std::string Parser::parseMultExpr() {
    if (trace) std::cout << nextIndt() << "parseMultExpr():" << std::endl;
    std::string type = parsePowerExpr();
    while (getSymb().lexeme == "*" || getSymb().lexeme == "/" || getSymb().lexeme == "%") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken(op.lexeme, "mult_op");
        std::string rType = parsePowerExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 8: PowerExpr -> UnaryExpr [ '**' PowerExpr ] (Правоасоціативний!)
std::string Parser::parsePowerExpr() {
    if (trace) std::cout << nextIndt() << "parsePowerExpr():" << std::endl;
    std::string type = parseUnaryExpr();
    if (getSymb().lexeme == "**") {
        SymbolRow op = getSymb();
        size_t lEnd = curMod ? curMod->postfixCode.size() : 0;
        size_t lEndCil = curMod ? curMod->cilCode.size() : 0;
        parseToken("**", "exp_op");
        std::string rType = parsePowerExpr();
        type = genBinaryOp(type, op.lexeme, rType, lEnd, lEndCil, op.line);
    }
    if (trace) predIndt();
    return type;
}

// Рівень 9: UnaryExpr -> ('+' | '-' | '!') UnaryExpr | PostfixExpr
std::string Parser::parseUnaryExpr() {
    SymbolRow s = getSymb();
    if (trace) std::cout << nextIndt() << "parseUnaryExpr():" << std::endl;

    std::string type = "";

    if (s.lexeme == "+" || s.lexeme == "-") {
        parseToken(s.lexeme, "add_op");
        type = parseUnaryExpr();
        if (type != "Int" && type != "Double") {
            std::cerr << "[Semantic Error]\nIn line: " << s.line
                      << ": TypeMismatch - unary '" << s.lexeme
                      << "' requires Int or Double, got: " << type << "\n" << std::endl;
            exit(1);
        }
        if (s.lexeme == "-") {
            postfixCodeGen("NEG", "math_op");   // КП4
            cilCodeGen("neg");                    // КП5
        }
    } else if (s.lexeme == "!") {
        parseToken("!", "logical_op");
        type = parseUnaryExpr();
        if (type != "Bool") {
            std::cerr << "[Semantic Error]\nIn line: " << s.line
                      << ": TypeMismatch - unary '!' requires Bool, got: " << type << "\n" << std::endl;
            exit(1);
        }
        postfixCodeGen("NOT", "bool_op");         // КП4
        cilCodeGen("ldc.i4.0");                   // КП5
        cilCodeGen("ceq");
    } else {
        type = parsePostfixExpr();
    }
    if (trace) predIndt();

    return type;
}
// Рівень 10: PostfixExpr -> PrimaryExpr { FunctionCall | ArrayAccess | FieldAccess }
std::string Parser::parsePostfixExpr() {
    if (trace) std::cout << nextIndt() << "parsePostfixExpr():" << std::endl;

    SymbolRow fnRow = getSymb();

    std::string type = parsePrimaryExpr();
    while (true) {
        if (getSymb().lexeme == "(") {
            SymbolRow paren = getSymb();
            FuncSymb* fn = sem.findFunc(fnRow.lexeme);
            if (!fn) {
                std::cerr << "[Semantic Error]\nIn line: " << fnRow.line
                          << ": UndeclaredFunction - function '" << fnRow.lexeme << "' is not declared\n" << std::endl;
                exit(1);
            }
            parseToken("(", "brackets_op");
            int argCount = 0;
            if (getSymb().lexeme != ")") {
                argCount = parseArguments(fn);
            }
            parseToken(")", "brackets_op");
            if (argCount != static_cast<int>(fn->params.size())) {
                std::cerr << "[Semantic Error]\nIn line: " << paren.line 
                          << ": ArgumentCountMismatch - function '" << fn->name 
                          << "' expects " << fn->params.size() 
                          << " arguments, got " << argCount << "\n" << std::endl;
                exit(1);
            }
            // КП4 / КП5: виклик функції у виразі (результат залишається на стеку)
            postfixCodeGen(fnRow.lexeme, "CALL");
            if (curMod) curMod->calledFuncs.insert(fnRow.lexeme);
            emitCilCall(fn);
            type = fn->returnType;
        } else if (getSymb().lexeme == "[") {
            SymbolRow bracket = getSymb();
            genUnsupported("array element access", bracket.line);  // КП4
            if (!(type.size() > 2 && type.front() == '[' && type.back() == ']')) {
                std::cerr << "[Semantic Error]\nIn line: " << bracket.line
                          << ": NotAnArray - cannot index type: " << type << "\n" << std::endl;
                exit(1);
            }
            parseToken("[", "brackets_op");
            std::string idxType = parseExpression();
            if (idxType != "Int") {
                std::cerr << "[Semantic Error]\nIn line: " << bracket.line 
                          << ": InvalidIndexType - must be Int, got: " << idxType << "\n" << std::endl;
                exit(1);
            }
            parseToken("]", "brackets_op");
            std::string elemType = type.substr(1, type.size() - 2);
            emitCilArrayLoad(elemType);                            // КП5
            type = elemType;
        } else if (getSymb().lexeme == ".") {
            SymbolRow dot = getSymb();
            genUnsupported("record field access", dot.line);       // КП4
            parseToken(".", "punct");
            SymbolRow field = getSymb();
            parseToken("", "identifier");
            if (!sem.hasRecord(type)) {
                std::cerr << "[Semantic Error]\nIn line: " << dot.line
                          << ": NotARecord - cannot access field '" << field.lexeme
                          << "' on type '" << type << "'\n" << std::endl;
                exit(1);
            }
            if (!sem.hasRecordField(type, field.lexeme)) {
                std::cerr << "[Semantic Error]\nIn line: " << field.line 
                          << ": NoSuchField - record '" << type 
                          << "' does not contain field '" << field.lexeme << "'\n" << std::endl;
                exit(1);
            }
            std::string fieldType = sem.getRecordFieldType(type, field.lexeme);
            cilCodeGen("ldfld " + toCilType(fieldType) + " " + cilId(type) + "::" + cilId(field.lexeme)); // КП5
            type = fieldType;
        } else {
            break;
        }
    }
    if (trace) predIndt();

    return type;
}

// Рівень 11: PrimaryExpr -> Const | Identifier | '(' Expression ')'
std::string Parser::parsePrimaryExpr() {
    SymbolRow s = getSymb();
    if (trace) std::cout << nextIndt() << "parsePrimaryExpr():" << std::endl;

    std::string returned_value = "";

    if (s.token == "unsigned_int"){
        returned_value = "Int";
        parseToken(s.lexeme, s.token);
        std::string clean = s.lexeme;                                 // КП4: 1_000 -> 1000
        clean.erase(std::remove(clean.begin(), clean.end(), '_'), clean.end());
        postfixCodeGen(clean, "int");
        cilCodeGen("ldc.i4 " + clean);                                // КП5
    } else if (s.token == "unsigned_double"){
        returned_value = "Double";
        parseToken(s.lexeme, s.token);
        std::string clean = s.lexeme;                                 // КП4
        clean.erase(std::remove(clean.begin(), clean.end(), '_'), clean.end());
        postfixCodeGen(clean, "float");
        cilCodeGen("ldc.r8 " + clean);                                // КП5
    } else if (s.token == "bool_const"){
        returned_value = "Bool";
        parseToken(s.lexeme, s.token);
        postfixCodeGen(s.lexeme, "bool");                             // КП4
        cilCodeGen(s.lexeme == "true" ? "ldc.i4.1" : "ldc.i4.0");     // КП5
    } else if(s.token == "string_const"){
        returned_value = "String";
        parseToken(s.lexeme, s.token);
        std::string str = s.lexeme;                                   // КП4: PSM вимагає "..."
        if (str.size() < 2 || str.front() != '"' || str.back() != '"') str = "\"" + str + "\"";
        postfixCodeGen(str, "string");
        cilCodeGen("ldstr " + str);                                   // КП5
    } else if (s.token == "identifier") {
        FuncSymb* fn = sem.findFunc(s.lexeme);
        if (fn && numRow + 1 < len_tableOfSymb && tableOfSymb[numRow + 1].lexeme == "(") {
            returned_value = fn->returnType;
            parseToken("", "identifier");
        } else {
            returned_value = sem.useVar(s.lexeme, s.line);
            VarSymb* v = sem.findVar(s.lexeme);
            parseToken("", "identifier");
            postfixCodeGen(psmName(s.lexeme), "r-val");               // КП4
            if (v) emitCilVarLoad(v);                                 // КП5
        }
    } else if (s.lexeme == "(") {
        parseToken("(", "brackets_op");
        returned_value = parseExpression();
        parseToken(")", "brackets_op");
    } else {
        failParse("expected primal expression", "constant, identifier or '('");
    }
    if (trace) predIndt();

    return returned_value;
}
// Arguments = Argument { ',' Argument }
int Parser::parseArguments(const FuncSymb* fn) {
    if (trace) std::cout << nextIndt() << "parseArguments():" << std::endl;
    int idx = 0;
    const FuncParam* p0 = (fn && idx < static_cast<int>(fn->params.size())) ? &fn->params[idx] : nullptr;
    parseArgument(p0, idx);
    idx++;
    while (getSymb().lexeme == ",") {
        parseToken(",", "punct");
        const FuncParam* pk = (fn && idx < static_cast<int>(fn->params.size())) ? &fn->params[idx] : nullptr;
        parseArgument(pk, idx);
        idx++;
    }
    if (trace) predIndt();

    return idx;
}

// Argument = [ '&' ] Expression
void Parser::parseArgument(const FuncParam* expectedParam, int argIdx) {
    if (trace) std::cout << nextIndt() << "parseArgument():" << std::endl;
    if (getSymb().lexeme == "&") {
        SymbolRow amp = getSymb();
        parseToken("&", "ref_op");

        SymbolRow next = getSymb();
        if (next.token != "identifier") {
            std::cerr << "[Semantic Error]\nIn line: " << amp.line 
                      << ": InvalidRefArgument - expected LValue variable for ref parameter, got " << next.token << "\n" << std::endl;
            exit(1);
        }
        genUnsupported("pass-by-reference argument '&'", amp.line); // КП4
        if (expectedParam && !expectedParam->isRef) {
            std::cerr << "[Semantic Error]\nIn line: " << amp.line
                      << ": UnexpectedRefArgument - parameter #" << (argIdx + 1)
                      << " ('" << expectedParam->name << "') is not declared as 'ref'\n" << std::endl;
            exit(1);
        }

        parseToken("", "identifier");
        VarSymb* v = sem.findVar(next.lexeme);
        std::string argType = parseLValueAddress(next, v, true, false, "");
        if (v) v->isAssigned = true;

        if (expectedParam && argType != expectedParam->type) {
            std::cerr << "[Semantic Error]\nIn line: " << amp.line
                      << ": RefTypeMismatch - ref parameter '" << expectedParam->name
                      << "' expects exact type " << expectedParam->type << ", got " << argType << "\n" << std::endl;
            exit(1);
        }
    } else {
        SymbolRow argTok = getSymb();
        if (expectedParam && expectedParam->isRef) {
            std::cerr << "[Semantic Error]\nIn line: " << argTok.line
                      << ": MissingRefArgument - parameter '" << expectedParam->name
                      << "' requires '&' pass-by-reference argument\n" << std::endl;
            exit(1);
        }
        std::string argType = parseExpression();
        if (expectedParam) {
            if (expectedParam->type == "Double" && argType == "Int") {
                postfixCodeGen("i2f", "conv");
                emitCilConvR8();
            } else if (expectedParam->type != argType) {
                std::cerr << "[Semantic Error]\nIn line: " << argTok.line
                          << ": ArgumentTypeMismatch - parameter '" << expectedParam->name
                          << "' expects " << expectedParam->type << ", got " << argType << "\n" << std::endl;
                exit(1);
            }
        }
    }
    if (trace) predIndt();
}

std::string Parser::checkBinaryOp(const std::string& lType, const std::string& op, const std::string& rType, int line) {
    bool lNum = (lType == "Int" || lType == "Double");
    bool rNum = (rType == "Int" || rType == "Double");

    // 1. Додавання '+'
    if (op == "+") {
        if (lNum && rNum) {
            return (lType == "Double" || rType == "Double") ? "Double" : "Int";
        }
        if (lType == "String" && rType == "String") {
            return "String";
        }
    }
    // 2. Віднімання '-', множення '*', ділення '/', степінь '**'
    else if (op == "-" || op == "*" || op == "/" || op == "**") {
        if (lNum && rNum) {
            return (lType == "Double" || rType == "Double") ? "Double" : "Int";
        }
    }
    // 3. Остача від ділення '%'
    else if (op == "%") {
        if (lType == "Int" && rType == "Int") {
            return "Int";
        }
    }
    // 4. Порівняння '<', '<=', '>', '>='
    else if (op == "<" || op == "<=" || op == ">" || op == ">=") {
        if ((lNum && rNum) || (lType == "String" && rType == "String")) {
            return "Bool";
        }
    }
    // 5. Рівність '==', '!='
    else if (op == "==" || op == "!=") {
        if ((lNum && rNum) || (lType == rType)) {
            return "Bool";
        }
    }
    // 6. Логічні '&&', '||'
    else if (op == "&&" || op == "||") {
        if (lType == "Bool" && rType == "Bool") {
            return "Bool";
        }
    }

    std::cerr << "[Semantic Error]\nIn line: " << line 
              << ": TypeMismatch - cannot apply operator '" << op 
              << "' to types: " << lType << " and " << rType << "\n" << std::endl;
    exit(1);
}

// 1. Додати інструкцію до ПОЛІЗу активного модуля
void Parser::postfixCodeGen(const std::string& lex, const std::string& tok) {
    if (curMod) curMod->postfixCode.push_back({lex, tok});
}
// 2. Згенерувати унікальну мітку m1, m2, ...
std::string Parser::createLabel() {
    return "m" + std::to_string(++labelCounter);
}
// 3. Зафіксувати адресу (індекс) мітки у postfixCode
void Parser::setValLabel(const std::string& label) {
    if (curMod) curMod->tableOfLabels[label] = static_cast<int>(curMod->postfixCode.size());
}
// 4. Поставити мітку у код: m label : colon (PSM) та m: (CIL)
void Parser::placeLabel(const std::string& label) {
    if (!curMod) return;
    setValLabel(label);
    postfixCodeGen(label, "label");
    postfixCodeGen(":", "colon");
    cilCodeGen(label + ":");
}
// 5. Відповідність типів Nif -> PSM v0.3
std::string Parser::toPsmType(const std::string& nifType, int line) {
    if (nifType == "Int")    return "int";
    if (nifType == "Double") return "float";
    if (nifType == "Bool")   return "bool";
    if (nifType == "String") return "string";
    if (nifType == "Void")   return "void";
    genUnsupported("type " + nifType, line);
    return "";
}
// 6. Зареєструвати змінну для секції .vars; повертає унікальне psm-ім'я (x, x_1, ...)
std::string Parser::registerPsmVar(const std::string& name, const std::string& nifType, int line) {
    if (!curMod) return name;
    std::string type = toPsmType(nifType, line);
    if (type.empty()) return name;
    std::string candidate = name;
    int k = 0;
    while (curMod->psmVarTypes.count(candidate)) {
        candidate = name + "_" + std::to_string(++k);
    }
    curMod->psmVarTypes[candidate] = type;
    curMod->psmVars.push_back({candidate, type});
    return candidate;
}
// 7. Отримати psm-ім'я змінної з урахуванням поточної області видимості
std::string Parser::psmName(const std::string& name) {
    VarSymb* v = sem.findVar(name);
    if (v && !v->psmName.empty()) return v->psmName;
    return name;
}
// 8. Конструкція, не підтримувана PSM (позначає PSM як недоступний для цієї програми, але дозволяє КП5 CIL завершитись)
void Parser::genUnsupported(const std::string& what, int line) {
    if (psmSupported) {
        psmSupported = false;
        psmUnsupportedMsg = "[CodeGen Error]\nIn line: " + std::to_string(line) + ": " + what +
                            " is not supported by postfix translation (PSM v0.3)\n";
    }
}
// 9. Вставити i2f одразу після лівого операнда (позиція lEnd)
void Parser::genIntToDoubleAt(size_t pos) {
    if (!curMod) return;
    curMod->postfixCode.insert(curMod->postfixCode.begin() + pos, {"i2f", "conv"});
}
// 10. Семантична перевірка + генерація бінарного оператора (КП4 PSM v0.3 + КП5 CIL)
std::string Parser::genBinaryOp(const std::string& lType, const std::string& op,
                                const std::string& rType, size_t lEnd, size_t lEndCil, int line) {
    std::string resType = checkBinaryOp(lType, op, rType, line);
    if (!curMod) return resType;
    bool lNum = (lType == "Int" || lType == "Double");
    bool rNum = (rType == "Int" || rType == "Double");
    bool isRel = (op == "<" || op == "<=" || op == ">" || op == ">=" || op == "==" || op == "!=");

    // --- КП4: ПОЛІЗ для PSM v0.3 ---
    if (op == "&&") { postfixCodeGen("AND", "bool_op"); }
    else if (op == "||") { postfixCodeGen("OR",  "bool_op"); }
    else if (op == "+" && lType == "String") { postfixCodeGen("CAT", "cat_op"); }
    else if (isRel && (lType == "String" || rType == "String")) {
        genUnsupported("string comparison '" + op + "'", line);
    } else if (op == "**") {
        if (rType == "Int") postfixCodeGen("i2f", "conv");
        if (lType == "Int") genIntToDoubleAt(lEnd);
        postfixCodeGen("^", "pow_op");
        if (resType == "Int") postfixCodeGen("f2i", "conv");
    } else {
        if (lNum && rNum && lType != rType) {
            if (lType == "Int") genIntToDoubleAt(lEnd);
            else                postfixCodeGen("i2f", "conv");
        }
        if (isRel) {
            postfixCodeGen(op, "rel_op");
        } else {
            postfixCodeGen(op, "math_op");
            if (op == "/" && resType == "Int") postfixCodeGen("f2i", "conv");
        }
    }

    // --- КП5: CIL для .NET CLR (повна підтримка без обмежень PSM) ---
    if (op == "&&") {
        cilCodeGen("and");
    } else if (op == "||") {
        cilCodeGen("or");
    } else if (op == "+" && lType == "String") {
        cilCodeGen("call string [mscorlib]System.String::Concat(string, string)");
    } else if (isRel && lType == "String" && rType == "String") {
        if (op == "==") {
            cilCodeGen("call bool [mscorlib]System.String::op_Equality(string, string)");
        } else if (op == "!=") {
            cilCodeGen("call bool [mscorlib]System.String::op_Inequality(string, string)");
        } else {
            cilCodeGen("call int32 [mscorlib]System.String::CompareOrdinal(string, string)");
            cilCodeGen("ldc.i4.0");
            if (op == "<")       { cilCodeGen("clt"); }
            else if (op == ">")  { cilCodeGen("cgt"); }
            else if (op == "<=") { cilCodeGen("cgt"); cilCodeGen("ldc.i4.0"); cilCodeGen("ceq"); }
            else if (op == ">=") { cilCodeGen("clt"); cilCodeGen("ldc.i4.0"); cilCodeGen("ceq"); }
        }
    } else if (isRel && sem.hasRecord(lType) && lType == rType) {
        cilCodeGen("box " + toCilTypeToken(rType));
        cilInsertAt(lEndCil, "box " + toCilTypeToken(lType));
        cilCodeGen("call bool [mscorlib]System.Object::Equals(object, object)");
        if (op == "!=") {
            cilCodeGen("ldc.i4.0");
            cilCodeGen("ceq");
        }
    } else if (op == "**") {
        if (rType == "Int") emitCilConvR8();
        if (lType == "Int") emitCilConvR8At(lEndCil);
        cilCodeGen("call float64 [mscorlib]System.Math::Pow(float64, float64)");
        if (resType == "Int") cilCodeGen("conv.i4");
    } else {
        if (lNum && rNum && lType != rType) {
            if (lType == "Int") emitCilConvR8At(lEndCil);
            else                emitCilConvR8();
        }
        if (isRel) {
            if (op == "==")      { cilCodeGen("ceq"); }
            else if (op == "!=") { cilCodeGen("ceq"); cilCodeGen("ldc.i4.0"); cilCodeGen("ceq"); }
            else if (op == "<")  { cilCodeGen("clt"); }
            else if (op == ">")  { cilCodeGen("cgt"); }
            else if (op == "<=") { cilCodeGen("cgt"); cilCodeGen("ldc.i4.0"); cilCodeGen("ceq"); }
            else if (op == ">=") { cilCodeGen("clt"); cilCodeGen("ldc.i4.0"); cilCodeGen("ceq"); }
        } else {
            if (op == "+")      cilCodeGen("add");
            else if (op == "-") cilCodeGen("sub");
            else if (op == "*") cilCodeGen("mul");
            else if (op == "/") cilCodeGen("div");
            else if (op == "%") cilCodeGen("rem");
        }
    }
    return resType;
}
// 11. Вивести таблиці та ПОЛІЗ усіх модулів у консоль
void Parser::printPostfixCode() {
    if (!psmSupported) {
        std::cerr << "\n[PSM v0.3] Пропущено генерацію .postfix: " << psmUnsupportedMsg << std::endl;
        return;
    }
    std::cout << "\n========== КП4: Трансляція у ПОЛІЗ ==========\n";
    for (const auto& m : modules) {
        const CodeModule& mod = m.second;
        std::cout << "\n----------------------------------------\n";
        std::cout << "Модуль: " << mod.name << " (тип повернення: " << mod.returnType 
                  << ", параметрів: " << mod.arity << ")\n";
        std::cout << "----------------------------------------\n";
        std::cout << "Таблиця змінних (.vars):\n";
        for (const auto& v : mod.psmVars) {
            std::cout << "  " << std::left << std::setw(16) << v.first << v.second << "\n";
        }
        std::cout << "Таблиця міток (.labels):\n";
        for (const auto& l : mod.tableOfLabels) {
            std::cout << "  " << std::left << std::setw(8) << l.first << l.second << "\n";
        }
        std::cout << "Код у постфіксній формі (.code):\n";
        for (size_t i = 0; i < mod.postfixCode.size(); ++i) {
            std::cout << "  " << std::right << std::setw(4) << i << "  ('"
                      << mod.postfixCode[i].first << "', '" << mod.postfixCode[i].second << "')\n";
        }
    }
}
// 12. Зберегти один окремий модуль у файл формату PSM v0.3
void Parser::saveModule(const CodeModule& mod, const std::string& filePath, const std::string& baseName) {
    std::ofstream f(filePath);
    if (!f.is_open()) {
        std::cerr << "[CodeGen Error] cannot open file: " << filePath << std::endl;
        return;
    }
    f << ".target: Postfix Machine\n";
    f << ".version: 0.3\n\n";
    f << ".vars(\n";
    for (const auto& v : mod.psmVars) {
        f << "\t" << v.first << "\t" << v.second << "\n";
    }
    f << ")\n\n";
    // Якщо це допоміжна функція, і в main є змінні — передаємо їх у .globVarList
    if (mod.name != "main" && modules.count("main") && !modules.at("main").psmVars.empty()) {
        f << ".globVarList(\n";
        for (const auto& g : modules.at("main").psmVars) {
            f << "\t" << g.first << "\n";
        }
        f << ")\n\n";
    }
    // Секція .funcs: записуємо всі оголошені функції
    const auto& allFuncs = sem.getTableOfFuncs();
    if (!allFuncs.empty()) {
        f << ".funcs(\n";
        for (const auto& entry : allFuncs) {
            const FuncSymb& fn = entry.second;
            if (fn.name == "main") continue;
            std::string retType = toPsmType(fn.returnType, fn.line);
            f << "\t" << fn.name << "\t" << retType << "\t" << fn.params.size() << "\n";
        }
        f << ")\n\n";
    }
    f << ".labels(\n";
    for (const auto& l : mod.tableOfLabels) {
        f << "\t" << l.first << "\t" << l.second << "\n";
    }
    f << ")\n\n";
    f << ".code(\n";
    for (const auto& c : mod.postfixCode) {
        if (c.first == "RET") {
            f << "\tRET\n";
        } else {
            f << "\t" << c.first << "\t" << c.second << "\n";
        }
    }
    f << ")\n";
}
// 13. Зберегти всі модулі програми (main -> <base>.postfix, функції -> <base>$<func>.postfix)
bool Parser::savePostfixCode(const std::string& fileName) {
    if (!psmSupported) {
        return false;
    }
    std::string baseName = fileName;
    size_t dotPos = baseName.rfind(".postfix");
    if (dotPos != std::string::npos) {
        baseName = baseName.substr(0, dotPos);
    }
    // 1. Головний модуль програми: <baseName>.postfix
    if (modules.count("main")) {
        saveModule(modules.at("main"), fileName, baseName);
    }
    // 2. Допоміжні функції: <baseName>$<func>.postfix
    for (const auto& pair : modules) {
        if (pair.first == "main") continue;
        std::string fnFileName = baseName + "$" + pair.first + ".postfix";
        saveModule(pair.second, fnFileName, baseName);
        std::cout << "Module saved: " << fnFileName << "\n";
    }
    return true;
}

// =========================================================================
// КП5: Методи генерації та збереження CIL (.il) для .NET CLR
// =========================================================================

std::string Parser::cilId(const std::string& name) const {
    static const std::set<std::string> reserved = {
        "add", "sub", "mul", "div", "rem", "neg", "not", "and", "or", "xor",
        "shl", "shr", "ceq", "cgt", "clt", "pop", "dup", "nop", "ret", "br",
        "brfalse", "brtrue", "call", "callvirt", "newobj", "newarr", "box", "unbox",
        "ldc", "ldloc", "ldloca", "stloc", "ldarg", "ldarga", "starg",
        "ldfld", "ldflda", "stfld", "ldsfld", "ldsflda", "stsfld",
        "ldstr", "ldnull", "ldind", "stind", "ldelem", "ldelema", "stelem",
        "ldobj", "stobj", "initobj", "conv", "castclass", "isinst", "throw",
        "int", "int8", "int16", "int32", "int64", "uint8", "uint16", "uint32", "uint64",
        "float", "float32", "float64", "bool", "char", "string", "object", "void",
        "true", "false", "null", "class", "valuetype", "method", "field", "locals",
        "init", "static", "private", "public", "assembly", "family", "hidebysig",
        "cil", "managed", "entrypoint", "maxstack", "extends", "implements",
        "module", "extern", "ver", "hash", "algorithm", "auto", "ansi", "sealed",
        "sequential", "beforefieldinit", "instance", "specialname", "rtspecialname",
        "ref", "out", "in", "opt", "value", "error", "flag", "flags", "data",
        "size", "line", "file", "text", "type", "to", "at", "as", "is", "by",
        "filter", "handler", "try", "catch", "finally", "fault", "end", "default",
        "pinned", "volatile", "unaligned", "tail", "constrained", "readonly",
        "array", "final", "vector", "date", "decimal", "currency", "struct", "enum",
        "fixed", "stream", "storage", "variant", "native", "abstract", "virtual",
        "interface", "nested", "literal", "custom", "il", "runtime", "explicit",
        "unicode", "signed", "unsigned", "event", "property", "param", "marshal",
        "export", "import", "global", "local", "leave", "sizeof", "switch", "break",
        "beq", "bne", "blt", "bgt", "ble", "bge", "jmp", "calli", "arglist", "ldlen",
        "record", "uint", "blob", "clsid", "wstring", "bytearray", "typedref",
        "rethrow", "endfinally", "endfilter", "localloc", "cpobj", "cpblk", "initblk",
        "ckfinite", "ldtoken", "ldftn", "ldvirtftn", "refanyval", "refanytype", "mkrefany",
        "bstr", "tbstr", "lpstr", "lpwstr", "lptstr", "lpvoid", "lpstruct", "safearray",
        "hresult", "idispatch", "iunknown", "syschar", "sysstring", "filetime", "carray",
        "cf", "ole", "winapi", "lasterr", "nomangle", "bestfit", "charmaperror", "from",
        "with", "strict", "newslot", "serializable", "synchronized", "forwardref",
        "internalcall", "preservesig", "noinlining", "nooptimization", "optil", "vararg",
        "cdecl", "stdcall", "fastcall", "thiscall", "famandassem", "famorassem",
        "privatescope", "reqsecobj", "autochar", "notserialized", "initonly", "unmanaged",
        "corflags", "subsystem", "imagebase", "filealignment", "stackreserve", "alignment",
        "mresource", "publickey", "publickeytoken", "culture", "locale", "mscorlib",
        "stored_object", "streamed_object", "blob_object"
    };
    bool needsQuotes = reserved.count(name) > 0 || name.empty() || (name[0] >= '0' && name[0] <= '9');
    if (!needsQuotes) {
        for (char c : name) {
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) {
                needsQuotes = true;
                break;
            }
        }
    }
    if (needsQuotes) {
        return "'" + name + "'";
    }
    return name;
}

std::string Parser::toCilType(const std::string& nifType) const {
    if (nifType == "Int")    return "int32";
    if (nifType == "Double") return "float64";
    if (nifType == "Bool")   return "bool";
    if (nifType == "String") return "string";
    if (nifType == "Void")   return "void";
    if (nifType.size() > 2 && nifType.front() == '[' && nifType.back() == ']') {
        return toCilType(nifType.substr(1, nifType.size() - 2)) + "[]";
    }
    if (sem.hasRecord(nifType)) {
        return "valuetype " + cilId(nifType);
    }
    return "object";
}

std::string Parser::toCilTypeToken(const std::string& nifType) const {
    if (nifType == "Int")    return "[mscorlib]System.Int32";
    if (nifType == "Double") return "[mscorlib]System.Double";
    if (nifType == "Bool")   return "[mscorlib]System.Boolean";
    if (nifType == "String") return "[mscorlib]System.String";
    if (nifType.size() > 2 && nifType.front() == '[' && nifType.back() == ']') {
        return toCilType(nifType);
    }
    if (sem.hasRecord(nifType)) {
        return cilId(nifType);
    }
    return "[mscorlib]System.Object";
}

std::string Parser::toCilParamType(const FuncParam& p) const {
    std::string t = toCilType(p.type);
    if (p.isRef) t += "&";
    return t;
}

std::string Parser::registerCilLocal(const std::string& name, const std::string& nifType) {
    if (!curMod) return name;
    std::string candidate = name;
    int k = 0;
    while (curMod->cilUsedNames.count(candidate)) {
        candidate = name + "_" + std::to_string(++k);
    }
    curMod->cilUsedNames.insert(candidate);
    curMod->cilLocals.push_back({candidate, toCilType(nifType)});
    return candidate;
}

std::string Parser::registerCilGlobal(const std::string& name, const std::string& nifType) {
    std::string candidate = name;
    int k = 0;
    while (cilGlobalNames.count(candidate)) {
        candidate = name + "_" + std::to_string(++k);
    }
    cilGlobalNames.insert(candidate);
    cilGlobals.push_back({candidate, nifType, toCilType(nifType)});
    return candidate;
}

void Parser::cilCodeGen(const std::string& instr) {
    if (curMod) curMod->cilCode.push_back(instr);
}

void Parser::cilInsertAt(size_t pos, const std::string& instr) {
    if (!curMod) return;
    curMod->cilCode.insert(curMod->cilCode.begin() + pos, instr);
}

void Parser::emitCilConvR8() {
    if (curMod && !curMod->cilCode.empty() && curMod->cilCode.back() == "conv.i4") {
        curMod->cilCode.pop_back();
    } else {
        cilCodeGen("conv.r8");
    }
}

void Parser::emitCilConvR8At(size_t pos) {
    if (!curMod) return;
    if (pos > 0 && pos <= curMod->cilCode.size() && curMod->cilCode[pos - 1] == "conv.i4") {
        curMod->cilCode.erase(curMod->cilCode.begin() + (pos - 1));
    } else {
        cilInsertAt(pos, "conv.r8");
    }
}

void Parser::emitCilVarAddress(const VarSymb* v) {
    if (!v) return;
    if (v->storage == VarStorage::Global) {
        cilCodeGen("ldsflda " + toCilType(v->VarType) + " Program::" + cilId(v->cilName));
    } else if (v->storage == VarStorage::Local) {
        cilCodeGen("ldloca " + cilId(v->cilName));
    } else if (v->storage == VarStorage::Param) {
        cilCodeGen("ldarga " + cilId(v->cilName));
    } else {
        cilCodeGen("ldarg " + cilId(v->cilName));
    }
}

void Parser::emitCilVarLoad(const VarSymb* v) {
    if (!v) return;
    if (v->storage == VarStorage::Global) {
        cilCodeGen("ldsfld " + toCilType(v->VarType) + " Program::" + cilId(v->cilName));
    } else if (v->storage == VarStorage::Local) {
        cilCodeGen("ldloc " + cilId(v->cilName));
    } else if (v->storage == VarStorage::Param) {
        cilCodeGen("ldarg " + cilId(v->cilName));
    } else {
        cilCodeGen("ldarg " + cilId(v->cilName));
        emitCilLoadIndirect(v->VarType);
    }
}

void Parser::emitCilLoadIndirect(const std::string& nifType) {
    if (nifType == "Int")         cilCodeGen("ldind.i4");
    else if (nifType == "Double") cilCodeGen("ldind.r8");
    else if (nifType == "Bool")   cilCodeGen("ldind.u1");
    else if (nifType == "String" || (nifType.size() > 2 && nifType.front() == '['))
        cilCodeGen("ldind.ref");
    else if (sem.hasRecord(nifType))
        cilCodeGen("ldobj " + toCilTypeToken(nifType));
    else
        cilCodeGen("ldind.ref");
}

void Parser::emitCilStoreIndirect(const std::string& nifType) {
    if (nifType == "Int")         cilCodeGen("stind.i4");
    else if (nifType == "Double") cilCodeGen("stind.r8");
    else if (nifType == "Bool")   cilCodeGen("stind.i1");
    else if (nifType == "String" || (nifType.size() > 2 && nifType.front() == '['))
        cilCodeGen("stind.ref");
    else if (sem.hasRecord(nifType))
        cilCodeGen("stobj " + toCilTypeToken(nifType));
    else
        cilCodeGen("stind.ref");
}

void Parser::emitCilArrayLoad(const std::string& elemType) {
    if (elemType == "Int")         cilCodeGen("ldelem.i4");
    else if (elemType == "Double") cilCodeGen("ldelem.r8");
    else if (elemType == "Bool")   cilCodeGen("ldelem.u1");
    else if (elemType == "String" || (elemType.size() > 2 && elemType.front() == '['))
        cilCodeGen("ldelem.ref");
    else if (sem.hasRecord(elemType))
        cilCodeGen("ldelem " + toCilTypeToken(elemType));
    else
        cilCodeGen("ldelem.ref");
}

void Parser::emitCilDefaultArrayInit(const VarSymb* v) {
    if (!v) return;
    std::string elemType = v->VarType.substr(1, v->VarType.size() - 2);
    emitCilVarAddress(v);
    cilCodeGen("ldc.i4 1024");
    cilCodeGen("newarr " + toCilTypeToken(elemType));
    cilCodeGen("stind.ref");
}

void Parser::emitCilInitRecordArrays(const VarSymb* v, const std::string& recType,
                                     const std::vector<std::string>& prefixInstrs) {
    if (!v) return;
    for (const auto& rec : cilRecords) {
        if (rec.name != recType) continue;
        for (const auto& fld : rec.fields) {
            const std::string& fName = fld.first;
            const std::string& fType = fld.second;
            std::string step = "ldflda " + toCilType(fType) + " " + cilId(recType) + "::" + cilId(fName);
            if (fType.size() > 2 && fType.front() == '[' && fType.back() == ']') {
                std::string elemType = fType.substr(1, fType.size() - 2);
                emitCilVarAddress(v);
                for (const auto& instr : prefixInstrs) cilCodeGen(instr);
                cilCodeGen(step);
                cilCodeGen("ldc.i4 1024");
                cilCodeGen("newarr " + toCilTypeToken(elemType));
                cilCodeGen("stind.ref");
            } else if (sem.hasRecord(fType)) {
                auto nextPrefix = prefixInstrs;
                nextPrefix.push_back(step);
                emitCilInitRecordArrays(v, fType, nextPrefix);
            }
        }
        break;
    }
}

void Parser::emitCilDefaultReturn(const std::string& nifType) {
    if (nifType == "Void") {
        cilCodeGen("ret");
    } else if (nifType == "Int" || nifType == "Bool") {
        cilCodeGen("ldc.i4.0");
        cilCodeGen("ret");
    } else if (nifType == "Double") {
        cilCodeGen("ldc.r8 0.0");
        cilCodeGen("ret");
    } else if (nifType == "String" || (nifType.size() > 2 && nifType.front() == '[')) {
        cilCodeGen("ldnull");
        cilCodeGen("ret");
    } else if (sem.hasRecord(nifType)) {
        std::string tmp = registerCilLocal("__defRet", nifType);
        cilCodeGen("ldloca " + cilId(tmp));
        cilCodeGen("initobj " + toCilTypeToken(nifType));
        cilCodeGen("ldloc " + cilId(tmp));
        cilCodeGen("ret");
    } else {
        cilCodeGen("ldnull");
        cilCodeGen("ret");
    }
}

void Parser::emitCilCall(const FuncSymb* fn) {
    if (!fn) return;
    std::string sig = "call " + toCilType(fn->returnType) + " Program::'<Main>" + fn->name + "'(";
    for (size_t i = 0; i < fn->params.size(); ++i) {
        if (i > 0) sig += ", ";
        sig += toCilParamType(fn->params[i]);
    }
    sig += ")";
    cilCodeGen(sig);
}

void Parser::emitCilPrint(const std::string& exprType) {
    if (exprType == "Int") {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(int32)");
    } else if (exprType == "Double") {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(float64)");
    } else if (exprType == "Bool") {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(bool)");
    } else if (exprType == "String") {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(string)");
    } else if (sem.hasRecord(exprType)) {
        cilCodeGen("box " + toCilTypeToken(exprType));
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(object)");
    } else {
        cilCodeGen("call void [mscorlib]System.Console::WriteLine(object)");
    }
}

void Parser::emitCilReadConvert(const std::string& targetType) {
    if (targetType == "Int") {
        cilCodeGen("call int32 [mscorlib]System.Convert::ToInt32(string)");
    } else if (targetType == "Double") {
        cilCodeGen("call class [mscorlib]System.Globalization.CultureInfo [mscorlib]System.Globalization.CultureInfo::get_InvariantCulture()");
        cilCodeGen("call float64 [mscorlib]System.Convert::ToDouble(string, class [mscorlib]System.IFormatProvider)");
    } else if (targetType == "Bool") {
        cilCodeGen("call bool [mscorlib]System.Convert::ToBoolean(string)");
    }
}

void Parser::printCilCode() {
    std::cout << "\n========== КП5: Трансляція у CIL (.NET CLR) ==========\n";
    if (!cilRecords.empty()) {
        std::cout << "\nОголошені записи (valuetype structs):\n";
        for (const auto& rec : cilRecords) {
            std::cout << "  record " << rec.name << " { ";
            for (size_t i = 0; i < rec.fields.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << rec.fields[i].first << ": " << toCilType(rec.fields[i].second);
            }
            std::cout << " }\n";
        }
    }
    if (!cilGlobals.empty()) {
        std::cout << "\nГлобальні статичні поля Program (.field static):\n";
        for (const auto& g : cilGlobals) {
            std::cout << "  " << std::left << std::setw(18) << g.cilName << g.cilType << "\n";
        }
    }
    for (const auto& modName : moduleOrder) {
        const CodeModule& mod = modules.at(modName);
        std::cout << "\n----------------------------------------\n";
        if (mod.name == "main") {
            std::cout << "Метод: Program::Main() : void\n";
        } else {
            std::cout << "Метод: Program::'<Main>" << mod.name << "'(";
            for (size_t i = 0; i < mod.params.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << toCilParamType(mod.params[i]) << " " << mod.params[i].name;
            }
            std::cout << ") : " << toCilType(mod.nifReturnType) << "\n";
        }
        std::cout << "----------------------------------------\n";
        if (!mod.cilLocals.empty()) {
            std::cout << "Локальні змінні (.locals init):\n";
            for (size_t i = 0; i < mod.cilLocals.size(); ++i) {
                std::cout << "  [" << i << "] " << std::left << std::setw(18)
                          << mod.cilLocals[i].second << mod.cilLocals[i].first << "\n";
            }
        }
        std::cout << "Інструкції CIL:\n";
        for (const auto& line : mod.cilCode) {
            if (!line.empty() && line.back() == ':') {
                std::cout << "  " << line << "\n";
            } else {
                std::cout << "    " << line << "\n";
            }
        }
    }
}

bool Parser::saveCilCode(const std::string& fileName) {
    std::ofstream f(fileName);
    if (!f.is_open()) {
        std::cerr << "[CodeGen Error] cannot open CIL output file: " << fileName << std::endl;
        return false;
    }

    std::string asmName = fileName;
    size_t slashPos = asmName.find_last_of("/\\");
    if (slashPos != std::string::npos) {
        asmName = asmName.substr(slashPos + 1);
    }
    size_t dotPos = asmName.rfind(".il");
    if (dotPos != std::string::npos) {
        asmName = asmName.substr(0, dotPos);
    }
    if (asmName.empty()) asmName = "program";

    f << "// Referenced Assemblies\n";
    f << ".assembly extern mscorlib\n";
    f << "{\n";
    f << "  .publickeytoken = (B7 7A 5C 56 19 34 E0 89 )\n";
    f << "  .ver 4:0:0:0\n";
    f << "}\n\n";

    f << "// Our assembly\n";
    f << ".assembly " << cilId(asmName) << "\n";
    f << "{\n";
    f << "  .hash algorithm 0x00008004\n";
    f << "  .ver 0:0:0:0\n";
    f << "}\n\n";

    std::string modFile = asmName + ".exe";
    bool quoteMod = modFile.empty() || (modFile[0] >= '0' && modFile[0] <= '9') || cilId(asmName) != asmName;
    if (!quoteMod) {
        for (char c : modFile) {
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.')) {
                quoteMod = true;
                break;
            }
        }
    }
    f << ".module " << (quoteMod ? ("'" + modFile + "'") : modFile) << "\n\n";

    for (const auto& rec : cilRecords) {
        f << ".class public sequential ansi sealed beforefieldinit " << cilId(rec.name) << "\n";
        f << "       extends [mscorlib]System.ValueType\n";
        f << "{\n";
        for (const auto& fld : rec.fields) {
            f << "  .field public " << toCilType(fld.second) << " " << cilId(fld.first) << "\n";
        }
        f << "} // end of struct " << rec.name << "\n\n";
    }

    f << ".class private auto ansi beforefieldinit Program\n";
    f << "       extends [mscorlib]System.Object\n";
    f << "{\n";

    if (!cilGlobals.empty()) {
        for (const auto& g : cilGlobals) {
            f << "  .field private static " << g.cilType << " " << cilId(g.cilName) << "\n";
        }
        f << "\n";
    }

    if (modules.count("main")) {
        const CodeModule& mainMod = modules.at("main");
        f << "  .method private hidebysig static void Main() cil managed\n";
        f << "  {\n";
        f << "    .entrypoint\n";
        f << "    .maxstack 64\n";
        if (!mainMod.cilLocals.empty()) {
            f << "    .locals init (\n";
            for (size_t i = 0; i < mainMod.cilLocals.size(); ++i) {
                f << "      [" << i << "] " << mainMod.cilLocals[i].second << " " << cilId(mainMod.cilLocals[i].first);
                if (i + 1 < mainMod.cilLocals.size()) f << ",";
                f << "\n";
            }
            f << "    )\n";
        }
        f << "    call class [mscorlib]System.Threading.Thread [mscorlib]System.Threading.Thread::get_CurrentThread()\n";
        f << "    call class [mscorlib]System.Globalization.CultureInfo [mscorlib]System.Globalization.CultureInfo::get_InvariantCulture()\n";
        f << "    callvirt instance void [mscorlib]System.Threading.Thread::set_CurrentCulture(class [mscorlib]System.Globalization.CultureInfo)\n";

        for (const auto& line : mainMod.cilCode) {
            if (!line.empty() && line.back() == ':') {
                f << "  " << line << "\n";
            } else {
                f << "    " << line << "\n";
            }
        }
        f << "  } // end of method Program::Main\n\n";
    }

    for (const auto& modName : moduleOrder) {
        if (modName == "main") continue;
        const CodeModule& fnMod = modules.at(modName);
        f << "  .method assembly hidebysig static " << toCilType(fnMod.nifReturnType) << "\n";
        f << "          '<Main>" << fnMod.name << "'(";
        for (size_t i = 0; i < fnMod.params.size(); ++i) {
            if (i > 0) f << ", ";
            f << toCilParamType(fnMod.params[i]) << " " << cilId(fnMod.params[i].name);
        }
        f << ") cil managed\n";
        f << "  {\n";
        f << "    .maxstack 64\n";
        if (!fnMod.cilLocals.empty()) {
            f << "    .locals init (\n";
            for (size_t i = 0; i < fnMod.cilLocals.size(); ++i) {
                f << "      [" << i << "] " << fnMod.cilLocals[i].second << " " << cilId(fnMod.cilLocals[i].first);
                if (i + 1 < fnMod.cilLocals.size()) f << ",";
                f << "\n";
            }
            f << "    )\n";
        }
        for (const auto& line : fnMod.cilCode) {
            if (!line.empty() && line.back() == ':') {
                f << "  " << line << "\n";
            } else {
                f << "    " << line << "\n";
            }
        }
        f << "  } // end of method Program::'<Main>" << fnMod.name << "'\n\n";
    }

    f << "} // end of class Program\n";
    f.close();
    return true;
}