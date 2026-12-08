# Generated from Nif.g4 by ANTLR 4.13.2
from antlr4 import *
if "." in __name__:
    from .NifParser import NifParser
else:
    from NifParser import NifParser

# This class defines a complete listener for a parse tree produced by NifParser.
class NifListener(ParseTreeListener):

    # Enter a parse tree produced by NifParser#program.
    def enterProgram(self, ctx:NifParser.ProgramContext):
        pass

    # Exit a parse tree produced by NifParser#program.
    def exitProgram(self, ctx:NifParser.ProgramContext):
        pass


    # Enter a parse tree produced by NifParser#moduleItem.
    def enterModuleItem(self, ctx:NifParser.ModuleItemContext):
        pass

    # Exit a parse tree produced by NifParser#moduleItem.
    def exitModuleItem(self, ctx:NifParser.ModuleItemContext):
        pass


    # Enter a parse tree produced by NifParser#importDecl.
    def enterImportDecl(self, ctx:NifParser.ImportDeclContext):
        pass

    # Exit a parse tree produced by NifParser#importDecl.
    def exitImportDecl(self, ctx:NifParser.ImportDeclContext):
        pass


    # Enter a parse tree produced by NifParser#declaration.
    def enterDeclaration(self, ctx:NifParser.DeclarationContext):
        pass

    # Exit a parse tree produced by NifParser#declaration.
    def exitDeclaration(self, ctx:NifParser.DeclarationContext):
        pass


    # Enter a parse tree produced by NifParser#typeAliasDecl.
    def enterTypeAliasDecl(self, ctx:NifParser.TypeAliasDeclContext):
        pass

    # Exit a parse tree produced by NifParser#typeAliasDecl.
    def exitTypeAliasDecl(self, ctx:NifParser.TypeAliasDeclContext):
        pass


    # Enter a parse tree produced by NifParser#recordDecl.
    def enterRecordDecl(self, ctx:NifParser.RecordDeclContext):
        pass

    # Exit a parse tree produced by NifParser#recordDecl.
    def exitRecordDecl(self, ctx:NifParser.RecordDeclContext):
        pass


    # Enter a parse tree produced by NifParser#fieldDecl.
    def enterFieldDecl(self, ctx:NifParser.FieldDeclContext):
        pass

    # Exit a parse tree produced by NifParser#fieldDecl.
    def exitFieldDecl(self, ctx:NifParser.FieldDeclContext):
        pass


    # Enter a parse tree produced by NifParser#varDecl.
    def enterVarDecl(self, ctx:NifParser.VarDeclContext):
        pass

    # Exit a parse tree produced by NifParser#varDecl.
    def exitVarDecl(self, ctx:NifParser.VarDeclContext):
        pass


    # Enter a parse tree produced by NifParser#constDecl.
    def enterConstDecl(self, ctx:NifParser.ConstDeclContext):
        pass

    # Exit a parse tree produced by NifParser#constDecl.
    def exitConstDecl(self, ctx:NifParser.ConstDeclContext):
        pass


    # Enter a parse tree produced by NifParser#functionDecl.
    def enterFunctionDecl(self, ctx:NifParser.FunctionDeclContext):
        pass

    # Exit a parse tree produced by NifParser#functionDecl.
    def exitFunctionDecl(self, ctx:NifParser.FunctionDeclContext):
        pass


    # Enter a parse tree produced by NifParser#parameters.
    def enterParameters(self, ctx:NifParser.ParametersContext):
        pass

    # Exit a parse tree produced by NifParser#parameters.
    def exitParameters(self, ctx:NifParser.ParametersContext):
        pass


    # Enter a parse tree produced by NifParser#parameter.
    def enterParameter(self, ctx:NifParser.ParameterContext):
        pass

    # Exit a parse tree produced by NifParser#parameter.
    def exitParameter(self, ctx:NifParser.ParameterContext):
        pass


    # Enter a parse tree produced by NifParser#returnType.
    def enterReturnType(self, ctx:NifParser.ReturnTypeContext):
        pass

    # Exit a parse tree produced by NifParser#returnType.
    def exitReturnType(self, ctx:NifParser.ReturnTypeContext):
        pass


    # Enter a parse tree produced by NifParser#ScalarTypeRef.
    def enterScalarTypeRef(self, ctx:NifParser.ScalarTypeRefContext):
        pass

    # Exit a parse tree produced by NifParser#ScalarTypeRef.
    def exitScalarTypeRef(self, ctx:NifParser.ScalarTypeRefContext):
        pass


    # Enter a parse tree produced by NifParser#ArrayTypeRef.
    def enterArrayTypeRef(self, ctx:NifParser.ArrayTypeRefContext):
        pass

    # Exit a parse tree produced by NifParser#ArrayTypeRef.
    def exitArrayTypeRef(self, ctx:NifParser.ArrayTypeRefContext):
        pass


    # Enter a parse tree produced by NifParser#UserTypeRef.
    def enterUserTypeRef(self, ctx:NifParser.UserTypeRefContext):
        pass

    # Exit a parse tree produced by NifParser#UserTypeRef.
    def exitUserTypeRef(self, ctx:NifParser.UserTypeRefContext):
        pass


    # Enter a parse tree produced by NifParser#scalarType.
    def enterScalarType(self, ctx:NifParser.ScalarTypeContext):
        pass

    # Exit a parse tree produced by NifParser#scalarType.
    def exitScalarType(self, ctx:NifParser.ScalarTypeContext):
        pass


    # Enter a parse tree produced by NifParser#block.
    def enterBlock(self, ctx:NifParser.BlockContext):
        pass

    # Exit a parse tree produced by NifParser#block.
    def exitBlock(self, ctx:NifParser.BlockContext):
        pass


    # Enter a parse tree produced by NifParser#blockItem.
    def enterBlockItem(self, ctx:NifParser.BlockItemContext):
        pass

    # Exit a parse tree produced by NifParser#blockItem.
    def exitBlockItem(self, ctx:NifParser.BlockItemContext):
        pass


    # Enter a parse tree produced by NifParser#statement.
    def enterStatement(self, ctx:NifParser.StatementContext):
        pass

    # Exit a parse tree produced by NifParser#statement.
    def exitStatement(self, ctx:NifParser.StatementContext):
        pass


    # Enter a parse tree produced by NifParser#assignStmt.
    def enterAssignStmt(self, ctx:NifParser.AssignStmtContext):
        pass

    # Exit a parse tree produced by NifParser#assignStmt.
    def exitAssignStmt(self, ctx:NifParser.AssignStmtContext):
        pass


    # Enter a parse tree produced by NifParser#lvalue.
    def enterLvalue(self, ctx:NifParser.LvalueContext):
        pass

    # Exit a parse tree produced by NifParser#lvalue.
    def exitLvalue(self, ctx:NifParser.LvalueContext):
        pass


    # Enter a parse tree produced by NifParser#funcCallStmt.
    def enterFuncCallStmt(self, ctx:NifParser.FuncCallStmtContext):
        pass

    # Exit a parse tree produced by NifParser#funcCallStmt.
    def exitFuncCallStmt(self, ctx:NifParser.FuncCallStmtContext):
        pass


    # Enter a parse tree produced by NifParser#arguments.
    def enterArguments(self, ctx:NifParser.ArgumentsContext):
        pass

    # Exit a parse tree produced by NifParser#arguments.
    def exitArguments(self, ctx:NifParser.ArgumentsContext):
        pass


    # Enter a parse tree produced by NifParser#argument.
    def enterArgument(self, ctx:NifParser.ArgumentContext):
        pass

    # Exit a parse tree produced by NifParser#argument.
    def exitArgument(self, ctx:NifParser.ArgumentContext):
        pass


    # Enter a parse tree produced by NifParser#inputStmt.
    def enterInputStmt(self, ctx:NifParser.InputStmtContext):
        pass

    # Exit a parse tree produced by NifParser#inputStmt.
    def exitInputStmt(self, ctx:NifParser.InputStmtContext):
        pass


    # Enter a parse tree produced by NifParser#outputStmt.
    def enterOutputStmt(self, ctx:NifParser.OutputStmtContext):
        pass

    # Exit a parse tree produced by NifParser#outputStmt.
    def exitOutputStmt(self, ctx:NifParser.OutputStmtContext):
        pass


    # Enter a parse tree produced by NifParser#ifStmt.
    def enterIfStmt(self, ctx:NifParser.IfStmtContext):
        pass

    # Exit a parse tree produced by NifParser#ifStmt.
    def exitIfStmt(self, ctx:NifParser.IfStmtContext):
        pass


    # Enter a parse tree produced by NifParser#whileStmt.
    def enterWhileStmt(self, ctx:NifParser.WhileStmtContext):
        pass

    # Exit a parse tree produced by NifParser#whileStmt.
    def exitWhileStmt(self, ctx:NifParser.WhileStmtContext):
        pass


    # Enter a parse tree produced by NifParser#forStmt.
    def enterForStmt(self, ctx:NifParser.ForStmtContext):
        pass

    # Exit a parse tree produced by NifParser#forStmt.
    def exitForStmt(self, ctx:NifParser.ForStmtContext):
        pass


    # Enter a parse tree produced by NifParser#breakStmt.
    def enterBreakStmt(self, ctx:NifParser.BreakStmtContext):
        pass

    # Exit a parse tree produced by NifParser#breakStmt.
    def exitBreakStmt(self, ctx:NifParser.BreakStmtContext):
        pass


    # Enter a parse tree produced by NifParser#continueStmt.
    def enterContinueStmt(self, ctx:NifParser.ContinueStmtContext):
        pass

    # Exit a parse tree produced by NifParser#continueStmt.
    def exitContinueStmt(self, ctx:NifParser.ContinueStmtContext):
        pass


    # Enter a parse tree produced by NifParser#returnStmt.
    def enterReturnStmt(self, ctx:NifParser.ReturnStmtContext):
        pass

    # Exit a parse tree produced by NifParser#returnStmt.
    def exitReturnStmt(self, ctx:NifParser.ReturnStmtContext):
        pass


    # Enter a parse tree produced by NifParser#AndExpr.
    def enterAndExpr(self, ctx:NifParser.AndExprContext):
        pass

    # Exit a parse tree produced by NifParser#AndExpr.
    def exitAndExpr(self, ctx:NifParser.AndExprContext):
        pass


    # Enter a parse tree produced by NifParser#IdExpr.
    def enterIdExpr(self, ctx:NifParser.IdExprContext):
        pass

    # Exit a parse tree produced by NifParser#IdExpr.
    def exitIdExpr(self, ctx:NifParser.IdExprContext):
        pass


    # Enter a parse tree produced by NifParser#RelExpr.
    def enterRelExpr(self, ctx:NifParser.RelExprContext):
        pass

    # Exit a parse tree produced by NifParser#RelExpr.
    def exitRelExpr(self, ctx:NifParser.RelExprContext):
        pass


    # Enter a parse tree produced by NifParser#ArrayAccessExpr.
    def enterArrayAccessExpr(self, ctx:NifParser.ArrayAccessExprContext):
        pass

    # Exit a parse tree produced by NifParser#ArrayAccessExpr.
    def exitArrayAccessExpr(self, ctx:NifParser.ArrayAccessExprContext):
        pass


    # Enter a parse tree produced by NifParser#UnaryExpr.
    def enterUnaryExpr(self, ctx:NifParser.UnaryExprContext):
        pass

    # Exit a parse tree produced by NifParser#UnaryExpr.
    def exitUnaryExpr(self, ctx:NifParser.UnaryExprContext):
        pass


    # Enter a parse tree produced by NifParser#OrExpr.
    def enterOrExpr(self, ctx:NifParser.OrExprContext):
        pass

    # Exit a parse tree produced by NifParser#OrExpr.
    def exitOrExpr(self, ctx:NifParser.OrExprContext):
        pass


    # Enter a parse tree produced by NifParser#PowerExpr.
    def enterPowerExpr(self, ctx:NifParser.PowerExprContext):
        pass

    # Exit a parse tree produced by NifParser#PowerExpr.
    def exitPowerExpr(self, ctx:NifParser.PowerExprContext):
        pass


    # Enter a parse tree produced by NifParser#MulDivModExpr.
    def enterMulDivModExpr(self, ctx:NifParser.MulDivModExprContext):
        pass

    # Exit a parse tree produced by NifParser#MulDivModExpr.
    def exitMulDivModExpr(self, ctx:NifParser.MulDivModExprContext):
        pass


    # Enter a parse tree produced by NifParser#EqExpr.
    def enterEqExpr(self, ctx:NifParser.EqExprContext):
        pass

    # Exit a parse tree produced by NifParser#EqExpr.
    def exitEqExpr(self, ctx:NifParser.EqExprContext):
        pass


    # Enter a parse tree produced by NifParser#LiteralExpr.
    def enterLiteralExpr(self, ctx:NifParser.LiteralExprContext):
        pass

    # Exit a parse tree produced by NifParser#LiteralExpr.
    def exitLiteralExpr(self, ctx:NifParser.LiteralExprContext):
        pass


    # Enter a parse tree produced by NifParser#FieldAccessExpr.
    def enterFieldAccessExpr(self, ctx:NifParser.FieldAccessExprContext):
        pass

    # Exit a parse tree produced by NifParser#FieldAccessExpr.
    def exitFieldAccessExpr(self, ctx:NifParser.FieldAccessExprContext):
        pass


    # Enter a parse tree produced by NifParser#ParenExpr.
    def enterParenExpr(self, ctx:NifParser.ParenExprContext):
        pass

    # Exit a parse tree produced by NifParser#ParenExpr.
    def exitParenExpr(self, ctx:NifParser.ParenExprContext):
        pass


    # Enter a parse tree produced by NifParser#AddSubExpr.
    def enterAddSubExpr(self, ctx:NifParser.AddSubExprContext):
        pass

    # Exit a parse tree produced by NifParser#AddSubExpr.
    def exitAddSubExpr(self, ctx:NifParser.AddSubExprContext):
        pass


    # Enter a parse tree produced by NifParser#FuncCallExpr.
    def enterFuncCallExpr(self, ctx:NifParser.FuncCallExprContext):
        pass

    # Exit a parse tree produced by NifParser#FuncCallExpr.
    def exitFuncCallExpr(self, ctx:NifParser.FuncCallExprContext):
        pass


    # Enter a parse tree produced by NifParser#IntLiteral.
    def enterIntLiteral(self, ctx:NifParser.IntLiteralContext):
        pass

    # Exit a parse tree produced by NifParser#IntLiteral.
    def exitIntLiteral(self, ctx:NifParser.IntLiteralContext):
        pass


    # Enter a parse tree produced by NifParser#DoubleLiteral.
    def enterDoubleLiteral(self, ctx:NifParser.DoubleLiteralContext):
        pass

    # Exit a parse tree produced by NifParser#DoubleLiteral.
    def exitDoubleLiteral(self, ctx:NifParser.DoubleLiteralContext):
        pass


    # Enter a parse tree produced by NifParser#BoolLiteral.
    def enterBoolLiteral(self, ctx:NifParser.BoolLiteralContext):
        pass

    # Exit a parse tree produced by NifParser#BoolLiteral.
    def exitBoolLiteral(self, ctx:NifParser.BoolLiteralContext):
        pass


    # Enter a parse tree produced by NifParser#StringLiteral.
    def enterStringLiteral(self, ctx:NifParser.StringLiteralContext):
        pass

    # Exit a parse tree produced by NifParser#StringLiteral.
    def exitStringLiteral(self, ctx:NifParser.StringLiteralContext):
        pass



del NifParser