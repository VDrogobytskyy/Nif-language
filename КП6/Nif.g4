grammar Nif;

// ==================== PARSER RULES ====================

program
    : moduleItem* EOF
    ;

moduleItem
    : importDecl
    | declaration
    | functionDecl
    | statement
    ;

importDecl
    : 'import' ID
    ;

declaration
    : typeAliasDecl
    | recordDecl
    | varDecl
    | constDecl
    ;

typeAliasDecl
    : 'typealias' ID '=' typeSpec
    ;

recordDecl
    : 'record' ID '{' fieldDecl+ '}'
    ;

fieldDecl
    : 'var' ID ':' typeSpec
    ;

varDecl
    : 'var' ID ':' typeSpec ('=' expr)?
    ;

constDecl
    : 'let' ID ':' typeSpec '=' expr
    ;

functionDecl
    : 'fun' ID '(' parameters? ')' ':' returnType block
    ;

parameters
    : parameter (',' parameter)*
    ;

parameter
    : 'ref'? ID ':' typeSpec
    ;

returnType
    : 'Void'
    | typeSpec
    ;

typeSpec
    : scalarType        # ScalarTypeRef
    | '[' typeSpec ']'  # ArrayTypeRef
    | ID                # UserTypeRef
    ;

scalarType
    : 'Int'
    | 'Double'
    | 'Bool'
    | 'String'
    ;

block
    : '{' blockItem* '}'
    ;

blockItem
    : declaration
    | statement
    ;

statement
    : assignStmt
    | funcCallStmt
    | inputStmt
    | outputStmt
    | ifStmt
    | whileStmt
    | forStmt
    | breakStmt
    | continueStmt
    | returnStmt
    | block
    ;

assignStmt
    : lvalue '=' expr
    ;

lvalue
    : ID ( '[' expr ']' | '.' ID )*
    ;

funcCallStmt
    : ID '(' arguments? ')'
    ;

arguments
    : argument (',' argument)*
    ;

argument
    : '&'? expr
    ;

inputStmt
    : 'read' '(' '&' lvalue ')'
    ;

outputStmt
    : 'print' '(' arguments? ')'
    ;

ifStmt
    : 'if' expr block ('else' (block | ifStmt))?
    ;

whileStmt
    : 'while' expr block
    ;

forStmt
    : 'for' ID 'in' expr '..' expr block
    ;

breakStmt
    : 'break'
    ;

continueStmt
    : 'continue'
    ;

returnStmt
    : 'return' expr?
    ;

expr
    : expr '.' ID                               # FieldAccessExpr
    | expr '[' expr ']'                         # ArrayAccessExpr
    | op=('+' | '-' | '!') expr                 # UnaryExpr
    | <assoc=right> expr '**' expr              # PowerExpr
    | expr op=('*' | '/' | '%') expr            # MulDivModExpr
    | expr op=('+' | '-') expr                  # AddSubExpr
    | expr op=('<' | '<=' | '>' | '>=') expr    # RelExpr
    | expr op=('==' | '!=') expr                # EqExpr
    | expr '&&' expr                            # AndExpr
    | expr '||' expr                            # OrExpr
    | ID '(' arguments? ')'                     # FuncCallExpr
    | '(' expr ')'                              # ParenExpr
    | literal                                   # LiteralExpr
    | ID                                        # IdExpr
    ;

literal
    : INT       # IntLiteral
    | DOUBLE    # DoubleLiteral
    | BOOL      # BoolLiteral
    | STRING    # StringLiteral
    ;

// ==================== LEXER RULES ====================

RANGE        : '..' ;
DOUBLE       : [0-9] [0-9_]* '.' [0-9] [0-9_]* ;
INT          : [0-9] [0-9_]* ;
BOOL         : 'true' | 'false' ;
STRING       : '"' ( '\\' . | ~["\\\r\n] )* '"' ;

ID           : [a-zA-Z_] [a-zA-Z0-9_]* ;

LINE_COMMENT : '//' ~[\r\n]* -> skip ;
WS           : [ \t\r\n\f]+ -> skip ;
