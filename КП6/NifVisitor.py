# Generated from Nif.g4 by ANTLR 4.13.2
from antlr4 import *
if "." in __name__:
    from .NifParser import NifParser
else:
    from NifParser import NifParser

# This class defines a complete generic visitor for a parse tree produced by NifParser.

class NifVisitor(ParseTreeVisitor):

    # Visit a parse tree produced by NifParser#program.
    def visitProgram(self, ctx:NifParser.ProgramContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#moduleItem.
    def visitModuleItem(self, ctx:NifParser.ModuleItemContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#importDecl.
    def visitImportDecl(self, ctx:NifParser.ImportDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#declaration.
    def visitDeclaration(self, ctx:NifParser.DeclarationContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#typeAliasDecl.
    def visitTypeAliasDecl(self, ctx:NifParser.TypeAliasDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#recordDecl.
    def visitRecordDecl(self, ctx:NifParser.RecordDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#fieldDecl.
    def visitFieldDecl(self, ctx:NifParser.FieldDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#varDecl.
    def visitVarDecl(self, ctx:NifParser.VarDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#constDecl.
    def visitConstDecl(self, ctx:NifParser.ConstDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#functionDecl.
    def visitFunctionDecl(self, ctx:NifParser.FunctionDeclContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#parameters.
    def visitParameters(self, ctx:NifParser.ParametersContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#parameter.
    def visitParameter(self, ctx:NifParser.ParameterContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#returnType.
    def visitReturnType(self, ctx:NifParser.ReturnTypeContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#ScalarTypeRef.
    def visitScalarTypeRef(self, ctx:NifParser.ScalarTypeRefContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#ArrayTypeRef.
    def visitArrayTypeRef(self, ctx:NifParser.ArrayTypeRefContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#UserTypeRef.
    def visitUserTypeRef(self, ctx:NifParser.UserTypeRefContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#scalarType.
    def visitScalarType(self, ctx:NifParser.ScalarTypeContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#block.
    def visitBlock(self, ctx:NifParser.BlockContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#blockItem.
    def visitBlockItem(self, ctx:NifParser.BlockItemContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#statement.
    def visitStatement(self, ctx:NifParser.StatementContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#assignStmt.
    def visitAssignStmt(self, ctx:NifParser.AssignStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#lvalue.
    def visitLvalue(self, ctx:NifParser.LvalueContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#funcCallStmt.
    def visitFuncCallStmt(self, ctx:NifParser.FuncCallStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#arguments.
    def visitArguments(self, ctx:NifParser.ArgumentsContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#argument.
    def visitArgument(self, ctx:NifParser.ArgumentContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#inputStmt.
    def visitInputStmt(self, ctx:NifParser.InputStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#outputStmt.
    def visitOutputStmt(self, ctx:NifParser.OutputStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#ifStmt.
    def visitIfStmt(self, ctx:NifParser.IfStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#whileStmt.
    def visitWhileStmt(self, ctx:NifParser.WhileStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#forStmt.
    def visitForStmt(self, ctx:NifParser.ForStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#breakStmt.
    def visitBreakStmt(self, ctx:NifParser.BreakStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#continueStmt.
    def visitContinueStmt(self, ctx:NifParser.ContinueStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#returnStmt.
    def visitReturnStmt(self, ctx:NifParser.ReturnStmtContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#AndExpr.
    def visitAndExpr(self, ctx:NifParser.AndExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#IdExpr.
    def visitIdExpr(self, ctx:NifParser.IdExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#RelExpr.
    def visitRelExpr(self, ctx:NifParser.RelExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#ArrayAccessExpr.
    def visitArrayAccessExpr(self, ctx:NifParser.ArrayAccessExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#UnaryExpr.
    def visitUnaryExpr(self, ctx:NifParser.UnaryExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#OrExpr.
    def visitOrExpr(self, ctx:NifParser.OrExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#PowerExpr.
    def visitPowerExpr(self, ctx:NifParser.PowerExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#MulDivModExpr.
    def visitMulDivModExpr(self, ctx:NifParser.MulDivModExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#EqExpr.
    def visitEqExpr(self, ctx:NifParser.EqExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#LiteralExpr.
    def visitLiteralExpr(self, ctx:NifParser.LiteralExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#FieldAccessExpr.
    def visitFieldAccessExpr(self, ctx:NifParser.FieldAccessExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#ParenExpr.
    def visitParenExpr(self, ctx:NifParser.ParenExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#AddSubExpr.
    def visitAddSubExpr(self, ctx:NifParser.AddSubExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#FuncCallExpr.
    def visitFuncCallExpr(self, ctx:NifParser.FuncCallExprContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#IntLiteral.
    def visitIntLiteral(self, ctx:NifParser.IntLiteralContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#DoubleLiteral.
    def visitDoubleLiteral(self, ctx:NifParser.DoubleLiteralContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#BoolLiteral.
    def visitBoolLiteral(self, ctx:NifParser.BoolLiteralContext):
        return self.visitChildren(ctx)


    # Visit a parse tree produced by NifParser#StringLiteral.
    def visitStringLiteral(self, ctx:NifParser.StringLiteralContext):
        return self.visitChildren(ctx)



del NifParser