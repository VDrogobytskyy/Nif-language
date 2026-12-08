// Generated from Nif.g4 by ANTLR 4.13.2
import org.antlr.v4.runtime.tree.ParseTreeListener;

/**
 * This interface defines a complete listener for a parse tree produced by
 * {@link NifParser}.
 */
public interface NifListener extends ParseTreeListener {
	/**
	 * Enter a parse tree produced by {@link NifParser#program}.
	 * @param ctx the parse tree
	 */
	void enterProgram(NifParser.ProgramContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#program}.
	 * @param ctx the parse tree
	 */
	void exitProgram(NifParser.ProgramContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#moduleItem}.
	 * @param ctx the parse tree
	 */
	void enterModuleItem(NifParser.ModuleItemContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#moduleItem}.
	 * @param ctx the parse tree
	 */
	void exitModuleItem(NifParser.ModuleItemContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#importDecl}.
	 * @param ctx the parse tree
	 */
	void enterImportDecl(NifParser.ImportDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#importDecl}.
	 * @param ctx the parse tree
	 */
	void exitImportDecl(NifParser.ImportDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#declaration}.
	 * @param ctx the parse tree
	 */
	void enterDeclaration(NifParser.DeclarationContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#declaration}.
	 * @param ctx the parse tree
	 */
	void exitDeclaration(NifParser.DeclarationContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#typeAliasDecl}.
	 * @param ctx the parse tree
	 */
	void enterTypeAliasDecl(NifParser.TypeAliasDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#typeAliasDecl}.
	 * @param ctx the parse tree
	 */
	void exitTypeAliasDecl(NifParser.TypeAliasDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#recordDecl}.
	 * @param ctx the parse tree
	 */
	void enterRecordDecl(NifParser.RecordDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#recordDecl}.
	 * @param ctx the parse tree
	 */
	void exitRecordDecl(NifParser.RecordDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#fieldDecl}.
	 * @param ctx the parse tree
	 */
	void enterFieldDecl(NifParser.FieldDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#fieldDecl}.
	 * @param ctx the parse tree
	 */
	void exitFieldDecl(NifParser.FieldDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#varDecl}.
	 * @param ctx the parse tree
	 */
	void enterVarDecl(NifParser.VarDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#varDecl}.
	 * @param ctx the parse tree
	 */
	void exitVarDecl(NifParser.VarDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#constDecl}.
	 * @param ctx the parse tree
	 */
	void enterConstDecl(NifParser.ConstDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#constDecl}.
	 * @param ctx the parse tree
	 */
	void exitConstDecl(NifParser.ConstDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#functionDecl}.
	 * @param ctx the parse tree
	 */
	void enterFunctionDecl(NifParser.FunctionDeclContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#functionDecl}.
	 * @param ctx the parse tree
	 */
	void exitFunctionDecl(NifParser.FunctionDeclContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#parameters}.
	 * @param ctx the parse tree
	 */
	void enterParameters(NifParser.ParametersContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#parameters}.
	 * @param ctx the parse tree
	 */
	void exitParameters(NifParser.ParametersContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#parameter}.
	 * @param ctx the parse tree
	 */
	void enterParameter(NifParser.ParameterContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#parameter}.
	 * @param ctx the parse tree
	 */
	void exitParameter(NifParser.ParameterContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#returnType}.
	 * @param ctx the parse tree
	 */
	void enterReturnType(NifParser.ReturnTypeContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#returnType}.
	 * @param ctx the parse tree
	 */
	void exitReturnType(NifParser.ReturnTypeContext ctx);
	/**
	 * Enter a parse tree produced by the {@code ScalarTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void enterScalarTypeRef(NifParser.ScalarTypeRefContext ctx);
	/**
	 * Exit a parse tree produced by the {@code ScalarTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void exitScalarTypeRef(NifParser.ScalarTypeRefContext ctx);
	/**
	 * Enter a parse tree produced by the {@code ArrayTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void enterArrayTypeRef(NifParser.ArrayTypeRefContext ctx);
	/**
	 * Exit a parse tree produced by the {@code ArrayTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void exitArrayTypeRef(NifParser.ArrayTypeRefContext ctx);
	/**
	 * Enter a parse tree produced by the {@code UserTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void enterUserTypeRef(NifParser.UserTypeRefContext ctx);
	/**
	 * Exit a parse tree produced by the {@code UserTypeRef}
	 * labeled alternative in {@link NifParser#typeSpec}.
	 * @param ctx the parse tree
	 */
	void exitUserTypeRef(NifParser.UserTypeRefContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#scalarType}.
	 * @param ctx the parse tree
	 */
	void enterScalarType(NifParser.ScalarTypeContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#scalarType}.
	 * @param ctx the parse tree
	 */
	void exitScalarType(NifParser.ScalarTypeContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#block}.
	 * @param ctx the parse tree
	 */
	void enterBlock(NifParser.BlockContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#block}.
	 * @param ctx the parse tree
	 */
	void exitBlock(NifParser.BlockContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#blockItem}.
	 * @param ctx the parse tree
	 */
	void enterBlockItem(NifParser.BlockItemContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#blockItem}.
	 * @param ctx the parse tree
	 */
	void exitBlockItem(NifParser.BlockItemContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#statement}.
	 * @param ctx the parse tree
	 */
	void enterStatement(NifParser.StatementContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#statement}.
	 * @param ctx the parse tree
	 */
	void exitStatement(NifParser.StatementContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#assignStmt}.
	 * @param ctx the parse tree
	 */
	void enterAssignStmt(NifParser.AssignStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#assignStmt}.
	 * @param ctx the parse tree
	 */
	void exitAssignStmt(NifParser.AssignStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#lvalue}.
	 * @param ctx the parse tree
	 */
	void enterLvalue(NifParser.LvalueContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#lvalue}.
	 * @param ctx the parse tree
	 */
	void exitLvalue(NifParser.LvalueContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#funcCallStmt}.
	 * @param ctx the parse tree
	 */
	void enterFuncCallStmt(NifParser.FuncCallStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#funcCallStmt}.
	 * @param ctx the parse tree
	 */
	void exitFuncCallStmt(NifParser.FuncCallStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#arguments}.
	 * @param ctx the parse tree
	 */
	void enterArguments(NifParser.ArgumentsContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#arguments}.
	 * @param ctx the parse tree
	 */
	void exitArguments(NifParser.ArgumentsContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#argument}.
	 * @param ctx the parse tree
	 */
	void enterArgument(NifParser.ArgumentContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#argument}.
	 * @param ctx the parse tree
	 */
	void exitArgument(NifParser.ArgumentContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#inputStmt}.
	 * @param ctx the parse tree
	 */
	void enterInputStmt(NifParser.InputStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#inputStmt}.
	 * @param ctx the parse tree
	 */
	void exitInputStmt(NifParser.InputStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#outputStmt}.
	 * @param ctx the parse tree
	 */
	void enterOutputStmt(NifParser.OutputStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#outputStmt}.
	 * @param ctx the parse tree
	 */
	void exitOutputStmt(NifParser.OutputStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#ifStmt}.
	 * @param ctx the parse tree
	 */
	void enterIfStmt(NifParser.IfStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#ifStmt}.
	 * @param ctx the parse tree
	 */
	void exitIfStmt(NifParser.IfStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#whileStmt}.
	 * @param ctx the parse tree
	 */
	void enterWhileStmt(NifParser.WhileStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#whileStmt}.
	 * @param ctx the parse tree
	 */
	void exitWhileStmt(NifParser.WhileStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#forStmt}.
	 * @param ctx the parse tree
	 */
	void enterForStmt(NifParser.ForStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#forStmt}.
	 * @param ctx the parse tree
	 */
	void exitForStmt(NifParser.ForStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#breakStmt}.
	 * @param ctx the parse tree
	 */
	void enterBreakStmt(NifParser.BreakStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#breakStmt}.
	 * @param ctx the parse tree
	 */
	void exitBreakStmt(NifParser.BreakStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#continueStmt}.
	 * @param ctx the parse tree
	 */
	void enterContinueStmt(NifParser.ContinueStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#continueStmt}.
	 * @param ctx the parse tree
	 */
	void exitContinueStmt(NifParser.ContinueStmtContext ctx);
	/**
	 * Enter a parse tree produced by {@link NifParser#returnStmt}.
	 * @param ctx the parse tree
	 */
	void enterReturnStmt(NifParser.ReturnStmtContext ctx);
	/**
	 * Exit a parse tree produced by {@link NifParser#returnStmt}.
	 * @param ctx the parse tree
	 */
	void exitReturnStmt(NifParser.ReturnStmtContext ctx);
	/**
	 * Enter a parse tree produced by the {@code AndExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterAndExpr(NifParser.AndExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code AndExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitAndExpr(NifParser.AndExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code IdExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterIdExpr(NifParser.IdExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code IdExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitIdExpr(NifParser.IdExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code RelExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterRelExpr(NifParser.RelExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code RelExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitRelExpr(NifParser.RelExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code ArrayAccessExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterArrayAccessExpr(NifParser.ArrayAccessExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code ArrayAccessExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitArrayAccessExpr(NifParser.ArrayAccessExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code UnaryExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterUnaryExpr(NifParser.UnaryExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code UnaryExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitUnaryExpr(NifParser.UnaryExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code OrExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterOrExpr(NifParser.OrExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code OrExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitOrExpr(NifParser.OrExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code PowerExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterPowerExpr(NifParser.PowerExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code PowerExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitPowerExpr(NifParser.PowerExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code MulDivModExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterMulDivModExpr(NifParser.MulDivModExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code MulDivModExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitMulDivModExpr(NifParser.MulDivModExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code EqExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterEqExpr(NifParser.EqExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code EqExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitEqExpr(NifParser.EqExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code LiteralExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterLiteralExpr(NifParser.LiteralExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code LiteralExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitLiteralExpr(NifParser.LiteralExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code FieldAccessExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterFieldAccessExpr(NifParser.FieldAccessExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code FieldAccessExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitFieldAccessExpr(NifParser.FieldAccessExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code ParenExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterParenExpr(NifParser.ParenExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code ParenExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitParenExpr(NifParser.ParenExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code AddSubExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterAddSubExpr(NifParser.AddSubExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code AddSubExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitAddSubExpr(NifParser.AddSubExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code FuncCallExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void enterFuncCallExpr(NifParser.FuncCallExprContext ctx);
	/**
	 * Exit a parse tree produced by the {@code FuncCallExpr}
	 * labeled alternative in {@link NifParser#expr}.
	 * @param ctx the parse tree
	 */
	void exitFuncCallExpr(NifParser.FuncCallExprContext ctx);
	/**
	 * Enter a parse tree produced by the {@code IntLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void enterIntLiteral(NifParser.IntLiteralContext ctx);
	/**
	 * Exit a parse tree produced by the {@code IntLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void exitIntLiteral(NifParser.IntLiteralContext ctx);
	/**
	 * Enter a parse tree produced by the {@code DoubleLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void enterDoubleLiteral(NifParser.DoubleLiteralContext ctx);
	/**
	 * Exit a parse tree produced by the {@code DoubleLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void exitDoubleLiteral(NifParser.DoubleLiteralContext ctx);
	/**
	 * Enter a parse tree produced by the {@code BoolLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void enterBoolLiteral(NifParser.BoolLiteralContext ctx);
	/**
	 * Exit a parse tree produced by the {@code BoolLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void exitBoolLiteral(NifParser.BoolLiteralContext ctx);
	/**
	 * Enter a parse tree produced by the {@code StringLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void enterStringLiteral(NifParser.StringLiteralContext ctx);
	/**
	 * Exit a parse tree produced by the {@code StringLiteral}
	 * labeled alternative in {@link NifParser#literal}.
	 * @param ctx the parse tree
	 */
	void exitStringLiteral(NifParser.StringLiteralContext ctx);
}