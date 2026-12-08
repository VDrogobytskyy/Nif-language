import sys
import copy
import math
import argparse
from dataclasses import dataclass
from typing import Any, Callable, Dict, List, Optional, Tuple

from antlr4 import FileStream, CommonTokenStream, Token
from antlr4.error.ErrorListener import ErrorListener
from antlr4.tree.Tree import TerminalNodeImpl

from NifLexer import NifLexer
from NifParser import NifParser
from NifVisitor import NifVisitor


# =====================================================================
# 1. ОБРОБНИК ЛЕКСИЧНИХ І СИНТАКСИЧНИХ ПОМИЛОК ANTLR4
# =====================================================================

class NifSyntaxException(Exception):
    pass


class NifSemanticException(Exception):
    pass


class NifRuntimeException(Exception):
    pass


class NifErrorListener(ErrorListener):
    def __init__(self, stage: str, source_lines: List[str]):
        super().__init__()
        self.stage = stage
        self.source_lines = source_lines

    def syntaxError(self, recognizer, offendingSymbol, line, column, msg, e):
        src_line = self.source_lines[line - 1] if 1 <= line <= len(self.source_lines) else ""
        pointer = " " * max(0, column) + "^"
        detail = (
            f"[{self.stage} Error] У рядку {line}, позиція {column + 1}: {msg}\n"
            f"  {src_line}\n"
            f"  {pointer}"
        )
        raise NifSyntaxException(detail)


# =====================================================================
# 2. СТРУКТУРИ ТАБЛИЦЬ СИМВОЛІВ ДЛЯ СЕМАНТИЧНОГО АНАЛІЗУ
# =====================================================================

@dataclass
class VarInfo:
    name: str
    var_type: str
    is_const: bool
    is_assigned: bool
    line: int


@dataclass
class ParamInfo:
    name: str
    param_type: str
    is_ref: bool


@dataclass
class FuncInfo:
    name: str
    return_type: str
    params: List[ParamInfo]
    line: int
    ctx: Any = None


# =====================================================================
# 3. СТАТИЧНИЙ СЕМАНТИЧНИЙ АНАЛІЗАТОР (NifSemanticVisitor)
# =====================================================================

class NifSemanticVisitor(NifVisitor):
    def __init__(self):
        self.typealiases: Dict[str, str] = {}
        self.records: Dict[str, Dict[str, str]] = {}
        self.record_field_order: Dict[str, List[Tuple[str, str]]] = {}
        self.functions: Dict[str, FuncInfo] = {}
        self.scopes: List[Dict[str, VarInfo]] = [{}]
        self.loop_depth: int = 0
        self.current_func: Optional[FuncInfo] = None
        self.has_return: bool = False
        self.pending_params: List[Tuple[str, str, bool]] = []  # (name, type, is_const)

    def error(self, line: int, code: str, msg: str):
        raise NifSemanticException(f"[Semantic Error] У рядку {line}: {code} - {msg}")

    def enter_scope(self):
        self.scopes.append({})

    def exit_scope(self):
        if len(self.scopes) > 1:
            self.scopes.pop()

    def find_var(self, name: str) -> Optional[VarInfo]:
        for scope in reversed(self.scopes):
            if name in scope:
                return scope[name]
        return None

    def is_array_type(self, t: str) -> bool:
        return len(t) > 2 and t.startswith("[") and t.endswith("]")

    def elem_type(self, t: str) -> str:
        return t[1:-1]

    def is_valid_type(self, t: str) -> bool:
        if t in ("Int", "Double", "Bool", "String"):
            return True
        if self.is_array_type(t):
            return self.is_valid_type(self.elem_type(t))
        return t in self.records

    def declare_var(self, name: str, var_type: str, is_const: bool, line: int) -> VarInfo:
        cur = self.scopes[-1]
        if name in cur:
            self.error(line, "DuplicateDeclaration", f"ідентифікатор '{name}' вже оголошено в цій області видимості")
        if not self.is_valid_type(var_type):
            self.error(line, "UnknownType", f"невідомий тип даних '{var_type}'")
        is_composite = self.is_array_type(var_type) or (var_type in self.records)
        info = VarInfo(
            name=name,
            var_type=var_type,
            is_const=is_const,
            is_assigned=(not is_const and is_composite),
            line=line,
        )
        cur[name] = info
        return info

    def compatible_assign(self, target_type: str, expr_type: str) -> bool:
        return target_type == expr_type or (target_type == "Double" and expr_type == "Int")

    # --- Типи ---
    def visitScalarTypeRef(self, ctx: NifParser.ScalarTypeRefContext) -> str:
        return ctx.scalarType().getText()

    def visitArrayTypeRef(self, ctx: NifParser.ArrayTypeRefContext) -> str:
        return f"[{self.visit(ctx.typeSpec())}]"

    def visitUserTypeRef(self, ctx: NifParser.UserTypeRefContext) -> str:
        name = ctx.ID().getText()
        if name in self.typealiases:
            return self.typealiases[name]
        if name in self.records:
            return name
        self.error(ctx.start.line, "UnknownType", f"невідомий користувацький тип '{name}'")

    def visitReturnType(self, ctx: NifParser.ReturnTypeContext) -> str:
        if ctx.typeSpec() is None:
            return "Void"
        return self.visit(ctx.typeSpec())

    # --- Оголошення ---
    def visitImportDecl(self, ctx: NifParser.ImportDeclContext):
        return None

    def visitTypeAliasDecl(self, ctx: NifParser.TypeAliasDeclContext):
        alias = ctx.ID().getText()
        real_type = self.visit(ctx.typeSpec())
        self.typealiases[alias] = real_type

    def visitRecordDecl(self, ctx: NifParser.RecordDeclContext):
        rec_name = ctx.ID().getText()
        line = ctx.start.line
        if rec_name in self.records:
            self.error(line, "DuplicateDeclaration", f"запис '{rec_name}' вже оголошено")
        fields: Dict[str, str] = {}
        order: List[Tuple[str, str]] = []
        for fctx in ctx.fieldDecl():
            fname = fctx.ID().getText()
            ftype = self.visit(fctx.typeSpec())
            if fname in fields:
                self.error(fctx.start.line, "DuplicateField", f"запис '{rec_name}' вже містить поле '{fname}'")
            fields[fname] = ftype
            order.append((fname, ftype))
        self.records[rec_name] = fields
        self.record_field_order[rec_name] = order

    def visitVarDecl(self, ctx: NifParser.VarDeclContext):
        name = ctx.ID().getText()
        line = ctx.start.line
        vtype = self.visit(ctx.typeSpec())
        vinfo = self.declare_var(name, vtype, is_const=False, line=line)
        if ctx.expr() is not None:
            etype = self.visit(ctx.expr())
            if not self.compatible_assign(vtype, etype):
                self.error(line, "TypeMismatch", f"неможливо присвоїти '{etype}' змінній '{name}' типу '{vtype}'")
            vinfo.is_assigned = True

    def visitConstDecl(self, ctx: NifParser.ConstDeclContext):
        name = ctx.ID().getText()
        line = ctx.start.line
        vtype = self.visit(ctx.typeSpec())
        vinfo = self.declare_var(name, vtype, is_const=True, line=line)
        etype = self.visit(ctx.expr())
        if not self.compatible_assign(vtype, etype):
            self.error(line, "TypeMismatch", f"неможливо присвоїти '{etype}' константі '{name}' типу '{vtype}'")
        vinfo.is_assigned = True

    def visitFunctionDecl(self, ctx: NifParser.FunctionDeclContext):
        fname = ctx.ID().getText()
        line = ctx.start.line
        if fname in self.functions:
            self.error(line, "DuplicateDeclaration", f"функцію '{fname}' вже оголошено")
        params: List[ParamInfo] = []
        seen_params = set()
        if ctx.parameters() is not None:
            for pctx in ctx.parameters().parameter():
                is_ref = pctx.getChild(0).getText() == "ref"
                pname = pctx.ID().getText()
                ptype = self.visit(pctx.typeSpec())
                if pname in seen_params:
                    self.error(pctx.start.line, "DuplicateDeclaration", f"дублікат параметра '{pname}'")
                seen_params.add(pname)
                params.append(ParamInfo(pname, ptype, is_ref))
        ret_type = self.visit(ctx.returnType())
        finfo = FuncInfo(fname, ret_type, params, line, ctx)
        self.functions[fname] = finfo

        prev_func = self.current_func
        prev_ret = self.has_return
        self.current_func = finfo
        self.has_return = False
        self.pending_params = [(p.name, p.param_type, False) for p in params]
        self.visit(ctx.block())
        if ret_type != "Void" and not self.has_return:
            self.error(line, "MissingReturnStatement", f"функція '{fname}' з типом '{ret_type}' повинна містити return")
        self.current_func = prev_func
        self.has_return = prev_ret

    def visitBlock(self, ctx: NifParser.BlockContext):
        self.enter_scope()
        for pname, ptype, is_const in self.pending_params:
            v = self.declare_var(pname, ptype, is_const=is_const, line=ctx.start.line)
            v.is_assigned = True
        self.pending_params = []
        for item in ctx.blockItem():
            self.visit(item)
        self.exit_scope()

    # --- LValue та інструкції ---
    def check_lvalue(self, ctx: NifParser.LvalueContext, check_const: bool = True) -> Tuple[VarInfo, str]:
        base_name = ctx.ID(0).getText()
        line = ctx.start.line
        vinfo = self.find_var(base_name)
        if vinfo is None:
            self.error(line, "UndeclaredIdentifier", f"змінну '{base_name}' не оголошено")
        if check_const and vinfo.is_const and vinfo.is_assigned:
            self.error(line, "ConstantModification", f"заборонено змінювати константу '{base_name}'")

        cur_type = vinfo.var_type
        children = ctx.children[1:]
        i = 0
        while i < len(children):
            tok_text = children[i].getText()
            if tok_text == "[":
                if not self.is_array_type(cur_type):
                    self.error(line, "NotAnArray", f"неможливо індексувати тип '{cur_type}'")
                idx_type = self.visit(children[i + 1])
                if idx_type != "Int":
                    self.error(line, "InvalidIndexType", f"індекс масиву має бути Int, отримано '{idx_type}'")
                cur_type = self.elem_type(cur_type)
                i += 3
            elif tok_text == ".":
                field_name = children[i + 1].getText()
                if cur_type not in self.records:
                    self.error(line, "NotARecord", f"тип '{cur_type}' не є записом record")
                if field_name not in self.records[cur_type]:
                    self.error(line, "NoSuchField", f"запис '{cur_type}' не містить поля '{field_name}'")
                cur_type = self.records[cur_type][field_name]
                i += 2
            else:
                i += 1
        return vinfo, cur_type

    def visitAssignStmt(self, ctx: NifParser.AssignStmtContext):
        vinfo, target_type = self.check_lvalue(ctx.lvalue(), check_const=True)
        etype = self.visit(ctx.expr())
        if not self.compatible_assign(target_type, etype):
            self.error(ctx.start.line, "TypeMismatch", f"неможливо присвоїти '{etype}' у ціль типу '{target_type}'")
        vinfo.is_assigned = True

    def check_call(self, fname: str, args_ctx: Optional[NifParser.ArgumentsContext], line: int) -> str:
        if fname not in self.functions:
            self.error(line, "UndeclaredFunction", f"функцію '{fname}' не оголошено")
        finfo = self.functions[fname]
        arg_list = args_ctx.argument() if args_ctx is not None else []
        if len(arg_list) != len(finfo.params):
            self.error(
                line,
                "ArgumentCountMismatch",
                f"функція '{fname}' очікує {len(finfo.params)} арг., передано {len(arg_list)}",
            )
        for idx, (actx, pinfo) in enumerate(zip(arg_list, finfo.params)):
            has_amp = actx.getChild(0).getText() == "&"
            if has_amp and not pinfo.is_ref:
                self.error(actx.start.line, "UnexpectedRefArgument", f"параметр '{pinfo.name}' не оголошений як 'ref'")
            if not has_amp and pinfo.is_ref:
                self.error(actx.start.line, "MissingRefArgument", f"параметр '{pinfo.name}' вимагає передачі за посиланням '&'")
            if has_amp:
                lval_type, base_var = self.check_ref_expr_as_lvalue(actx.expr(), actx.start.line)
                base_var.is_assigned = True
                if lval_type != pinfo.param_type:
                    self.error(
                        actx.start.line,
                        "RefTypeMismatch",
                        f"ref-параметр '{pinfo.name}' вимагає точний тип '{pinfo.param_type}', отримано '{lval_type}'",
                    )
            else:
                atype = self.visit(actx.expr())
                if not self.compatible_assign(pinfo.param_type, atype):
                    self.error(
                        actx.start.line,
                        "ArgumentTypeMismatch",
                        f"параметр #{idx + 1} ('{pinfo.name}') очікує '{pinfo.param_type}', отримано '{atype}'",
                    )
        return finfo.return_type

    def check_ref_expr_as_lvalue(self, expr_ctx: NifParser.ExprContext, line: int) -> Tuple[str, VarInfo]:
        if isinstance(expr_ctx, NifParser.IdExprContext):
            vname = expr_ctx.ID().getText()
            vinfo = self.find_var(vname)
            if vinfo is None:
                self.error(line, "UndeclaredIdentifier", f"змінну '{vname}' не оголошено")
            if vinfo.is_const and vinfo.is_assigned:
                self.error(line, "ConstantModification", f"заборонено передавати константу '{vname}' як ref-аргумент")
            return vinfo.var_type, vinfo
        if isinstance(expr_ctx, NifParser.ArrayAccessExprContext):
            base_type, base_var = self.check_ref_expr_as_lvalue(expr_ctx.expr(0), line)
            if not self.is_array_type(base_type):
                self.error(line, "NotAnArray", f"неможливо індексувати тип '{base_type}'")
            idx_type = self.visit(expr_ctx.expr(1))
            if idx_type != "Int":
                self.error(line, "InvalidIndexType", f"індекс масиву має бути Int, отримано '{idx_type}'")
            return self.elem_type(base_type), base_var
        if isinstance(expr_ctx, NifParser.FieldAccessExprContext):
            base_type, base_var = self.check_ref_expr_as_lvalue(expr_ctx.expr(), line)
            fname = expr_ctx.ID().getText()
            if base_type not in self.records:
                self.error(line, "NotARecord", f"тип '{base_type}' не є записом record")
            if fname not in self.records[base_type]:
                self.error(line, "NoSuchField", f"запис '{base_type}' не містить поля '{fname}'")
            return self.records[base_type][fname], base_var
        self.error(line, "InvalidRefArgument", "аргументом з '&' може бути лише змінна, поле запису або елемент масиву")

    def visitFuncCallStmt(self, ctx: NifParser.FuncCallStmtContext):
        self.check_call(ctx.ID().getText(), ctx.arguments(), ctx.start.line)

    def visitInputStmt(self, ctx: NifParser.InputStmtContext):
        vinfo, target_type = self.check_lvalue(ctx.lvalue(), check_const=True)
        if target_type not in ("Int", "Double", "Bool", "String"):
            self.error(ctx.start.line, "UnsupportedReadType", f"read() підтримує лише скалярні типи, отримано '{target_type}'")
        vinfo.is_assigned = True

    def visitOutputStmt(self, ctx: NifParser.OutputStmtContext):
        if ctx.arguments() is not None:
            for actx in ctx.arguments().argument():
                if actx.getChild(0).getText() == "&":
                    self.error(actx.start.line, "InvalidPrintArgument", "print() не приймає аргументи з '&'")
                etype = self.visit(actx.expr())
                if etype == "Void":
                    self.error(actx.start.line, "InvalidPrintArgument", "неможливо вивести вираз типу Void")

    def visitIfStmt(self, ctx: NifParser.IfStmtContext):
        cond_type = self.visit(ctx.expr())
        if cond_type != "Bool":
            self.error(ctx.start.line, "NonBooleanCondition", f"умова if повинна мати тип Bool, отримано '{cond_type}'")
        self.visit(ctx.block(0))
        if ctx.ifStmt() is not None:
            self.visit(ctx.ifStmt())
        elif ctx.block(1) is not None:
            self.visit(ctx.block(1))

    def visitWhileStmt(self, ctx: NifParser.WhileStmtContext):
        cond_type = self.visit(ctx.expr())
        if cond_type != "Bool":
            self.error(ctx.start.line, "NonBooleanCondition", f"умова while повинна мати тип Bool, отримано '{cond_type}'")
        self.loop_depth += 1
        self.visit(ctx.block())
        self.loop_depth -= 1

    def visitForStmt(self, ctx: NifParser.ForStmtContext):
        iter_name = ctx.ID().getText()
        start_type = self.visit(ctx.expr(0))
        end_type = self.visit(ctx.expr(1))
        if start_type != "Int" or end_type != "Int":
            self.error(
                ctx.start.line,
                "NonIntegerRange",
                f"межі діапазону for повинні мати тип Int, отримано '{start_type}..{end_type}'",
            )
        self.loop_depth += 1
        self.pending_params = [(iter_name, "Int", True)]
        self.visit(ctx.block())
        self.loop_depth -= 1

    def visitBreakStmt(self, ctx: NifParser.BreakStmtContext):
        if self.loop_depth == 0:
            self.error(ctx.start.line, "IllegalLoopControl", "оператор 'break' дозволено лише всередині циклу")

    def visitContinueStmt(self, ctx: NifParser.ContinueStmtContext):
        if self.loop_depth == 0:
            self.error(ctx.start.line, "IllegalLoopControl", "оператор 'continue' дозволено лише всередині циклу")

    def visitReturnStmt(self, ctx: NifParser.ReturnStmtContext):
        self.has_return = True
        line = ctx.start.line
        expected = self.current_func.return_type if self.current_func is not None else "Void"
        fname = self.current_func.name if self.current_func is not None else "main"
        if ctx.expr() is not None:
            etype = self.visit(ctx.expr())
            if expected == "Void":
                self.error(line, "ReturnTypeMismatch", f"функція '{fname}' має тип Void і не може повертати значення")
            if not self.compatible_assign(expected, etype):
                self.error(line, "ReturnTypeMismatch", f"функція '{fname}' очікує '{expected}', повернуто '{etype}'")
        else:
            if expected != "Void":
                self.error(line, "MissingReturnValue", f"функція '{fname}' повинна повертати значення типу '{expected}'")

    # --- Вирази ---
    def visitParenExpr(self, ctx: NifParser.ParenExprContext) -> str:
        return self.visit(ctx.expr())

    def visitLiteralExpr(self, ctx: NifParser.LiteralExprContext) -> str:
        return self.visit(ctx.literal())

    def visitIntLiteral(self, ctx: NifParser.IntLiteralContext) -> str:
        return "Int"

    def visitDoubleLiteral(self, ctx: NifParser.DoubleLiteralContext) -> str:
        return "Double"

    def visitBoolLiteral(self, ctx: NifParser.BoolLiteralContext) -> str:
        return "Bool"

    def visitStringLiteral(self, ctx: NifParser.StringLiteralContext) -> str:
        return "String"

    def visitIdExpr(self, ctx: NifParser.IdExprContext) -> str:
        name = ctx.ID().getText()
        vinfo = self.find_var(name)
        if vinfo is None:
            self.error(ctx.start.line, "UndeclaredIdentifier", f"змінну '{name}' не оголошено")
        if not vinfo.is_assigned:
            self.error(ctx.start.line, "UnassignedVariable", f"використання неініціалізованої змінної '{name}'")
        return vinfo.var_type

    def visitFuncCallExpr(self, ctx: NifParser.FuncCallExprContext) -> str:
        return self.check_call(ctx.ID().getText(), ctx.arguments(), ctx.start.line)

    def visitArrayAccessExpr(self, ctx: NifParser.ArrayAccessExprContext) -> str:
        arr_type = self.visit(ctx.expr(0))
        if not self.is_array_type(arr_type):
            self.error(ctx.start.line, "NotAnArray", f"неможливо індексувати тип '{arr_type}'")
        idx_type = self.visit(ctx.expr(1))
        if idx_type != "Int":
            self.error(ctx.start.line, "InvalidIndexType", f"індекс масиву має бути Int, отримано '{idx_type}'")
        return self.elem_type(arr_type)

    def visitFieldAccessExpr(self, ctx: NifParser.FieldAccessExprContext) -> str:
        base_type = self.visit(ctx.expr())
        fname = ctx.ID().getText()
        if base_type not in self.records:
            self.error(ctx.start.line, "NotARecord", f"тип '{base_type}' не є записом record")
        if fname not in self.records[base_type]:
            self.error(ctx.start.line, "NoSuchField", f"запис '{base_type}' не містить поля '{fname}'")
        return self.records[base_type][fname]

    def visitUnaryExpr(self, ctx: NifParser.UnaryExprContext) -> str:
        op = ctx.op.text
        etype = self.visit(ctx.expr())
        if op in ("+", "-"):
            if etype not in ("Int", "Double"):
                self.error(ctx.start.line, "TypeMismatch", f"унарний '{op}' вимагає Int або Double, отримано '{etype}'")
            return etype
        if op == "!":
            if etype != "Bool":
                self.error(ctx.start.line, "TypeMismatch", f"унарний '!' вимагає Bool, отримано '{etype}'")
            return "Bool"
        return etype

    def check_binary(self, ltype: str, op: str, rtype: str, line: int) -> str:
        lnum = ltype in ("Int", "Double")
        rnum = rtype in ("Int", "Double")
        if op == "+":
            if lnum and rnum:
                return "Double" if ("Double" in (ltype, rtype)) else "Int"
            if ltype == "String" and rtype == "String":
                return "String"
        elif op in ("-", "*", "/", "**"):
            if lnum and rnum:
                return "Double" if ("Double" in (ltype, rtype)) else "Int"
        elif op == "%":
            if ltype == "Int" and rtype == "Int":
                return "Int"
        elif op in ("<", "<=", ">", ">="):
            if (lnum and rnum) or (ltype == "String" and rtype == "String"):
                return "Bool"
        elif op in ("==", "!="):
            if (lnum and rnum) or (ltype == rtype):
                return "Bool"
        elif op in ("&&", "||"):
            if ltype == "Bool" and rtype == "Bool":
                return "Bool"
        self.error(line, "TypeMismatch", f"оператор '{op}' не визначений для типів '{ltype}' та '{rtype}'")

    def visitPowerExpr(self, ctx: NifParser.PowerExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), "**", self.visit(ctx.expr(1)), ctx.start.line)

    def visitMulDivModExpr(self, ctx: NifParser.MulDivModExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), ctx.op.text, self.visit(ctx.expr(1)), ctx.start.line)

    def visitAddSubExpr(self, ctx: NifParser.AddSubExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), ctx.op.text, self.visit(ctx.expr(1)), ctx.start.line)

    def visitRelExpr(self, ctx: NifParser.RelExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), ctx.op.text, self.visit(ctx.expr(1)), ctx.start.line)

    def visitEqExpr(self, ctx: NifParser.EqExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), ctx.op.text, self.visit(ctx.expr(1)), ctx.start.line)

    def visitAndExpr(self, ctx: NifParser.AndExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), "&&", self.visit(ctx.expr(1)), ctx.start.line)

    def visitOrExpr(self, ctx: NifParser.OrExprContext) -> str:
        return self.check_binary(self.visit(ctx.expr(0)), "||", self.visit(ctx.expr(1)), ctx.start.line)


# =====================================================================
# 4. TREE-WALK ІНТЕРПРЕТАТОР МОВИ NIF (NifInterpreterVisitor)
# =====================================================================

class _BreakSignal(Exception):
    pass


class _ContinueSignal(Exception):
    pass


class _ReturnSignal(Exception):
    def __init__(self, value: Any):
        self.value = value


@dataclass
class RefCell:
    """Кероване посилання на комірку пам'яті (для передачі параметрів ref / &)."""
    container: Any
    key: Any

    def get(self) -> Any:
        return self.container[self.key]

    def set(self, val: Any):
        self.container[self.key] = val


class NifArray:
    """Одновимірний динамічний масив Nif (1024 елементи, лінива ініціалізація слотів)."""
    def __init__(self, elem_factory: Callable[[], Any], size: int = 1024):
        self.size = size
        self._factory = elem_factory
        self._slots: Dict[int, Any] = {}

    def __len__(self) -> int:
        return self.size

    def _check_idx(self, idx: int):
        if type(idx) is not int or idx < 0 or idx >= self.size:
            raise IndexError(idx)

    def __getitem__(self, idx: int) -> Any:
        self._check_idx(idx)
        if idx not in self._slots:
            self._slots[idx] = self._factory()
        return self._slots[idx]

    def __setitem__(self, idx: int, val: Any):
        self._check_idx(idx)
        self._slots[idx] = val


class NifRecordInstance(dict):
    """Екземпляр користувацького запису record (семантика значимого типу valuetype)."""
    def __init__(self, rec_name: str, fields: Dict[str, Any]):
        super().__init__(fields)
        self.rec_name = rec_name

    def __deepcopy__(self, memo):
        return NifRecordInstance(self.rec_name, {k: copy.deepcopy(v, memo) for k, v in self.items()})


class NifInterpreterVisitor(NifVisitor):
    def __init__(self, sem: NifSemanticVisitor):
        self.typealiases = dict(sem.typealiases)
        self.records = sem.record_field_order
        self.functions = sem.functions
        self.global_env: Dict[str, Any] = {}
        self.frames: List[List[Dict[str, Any]]] = [[self.global_env]]
        self.pending_bindings: List[Tuple[str, Any]] = []

    @property
    def cur_scopes(self) -> List[Dict[str, Any]]:
        return self.frames[-1]

    def resolve_type(self, ctx) -> str:
        if isinstance(ctx, NifParser.ScalarTypeRefContext):
            return ctx.scalarType().getText()
        if isinstance(ctx, NifParser.ArrayTypeRefContext):
            return f"[{self.resolve_type(ctx.typeSpec())}]"
        if isinstance(ctx, NifParser.UserTypeRefContext):
            name = ctx.ID().getText()
            return self.typealiases.get(name, name)
        return "Void"

    def default_value(self, nif_type: str) -> Any:
        if nif_type == "Int":
            return 0
        if nif_type == "Double":
            return 0.0
        if nif_type == "Bool":
            return False
        if nif_type == "String":
            return ""
        if len(nif_type) > 2 and nif_type.startswith("[") and nif_type.endswith("]"):
            inner = nif_type[1:-1]
            return NifArray(lambda: self.default_value(inner), 1024)
        if nif_type in self.records:
            fields = {fname: self.default_value(ftype) for fname, ftype in self.records[nif_type]}
            return NifRecordInstance(nif_type, fields)
        return None

    def coerce_value(self, target_type: str, val: Any) -> Any:
        if target_type == "Double" and type(val) is int:
            return float(val)
        if isinstance(val, NifRecordInstance):
            return copy.deepcopy(val)
        return val

    def find_binding_dict(self, name: str) -> Dict[str, Any]:
        for scope in reversed(self.cur_scopes):
            if name in scope:
                return scope
        if name in self.global_env:
            return self.global_env
        raise NifRuntimeException(f"[Runtime Error] Змінну '{name}' не знайдено")

    def read_var(self, name: str) -> Any:
        d = self.find_binding_dict(name)
        slot = d[name]
        return slot.get() if isinstance(slot, RefCell) else slot

    def var_ref_cell(self, name: str) -> RefCell:
        d = self.find_binding_dict(name)
        slot = d[name]
        if isinstance(slot, RefCell):
            return slot
        return RefCell(d, name)

    # --- Запуск програми ---
    def visitProgram(self, ctx: NifParser.ProgramContext):
        try:
            for item in ctx.moduleItem():
                if item.functionDecl() is not None:
                    continue
                self.visit(item)
        except _ReturnSignal:
            return
        if "main" in self.functions:
            self.invoke_function(self.functions["main"], [])

    def visitImportDecl(self, ctx: NifParser.ImportDeclContext):
        return None

    def visitTypeAliasDecl(self, ctx: NifParser.TypeAliasDeclContext):
        return None

    def visitRecordDecl(self, ctx: NifParser.RecordDeclContext):
        return None

    def visitVarDecl(self, ctx: NifParser.VarDeclContext):
        name = ctx.ID().getText()
        vtype = self.resolve_type(ctx.typeSpec())
        if ctx.expr() is not None:
            val = self.coerce_value(vtype, self.visit(ctx.expr()))
        else:
            val = self.default_value(vtype)
        self.cur_scopes[-1][name] = val

    def visitConstDecl(self, ctx: NifParser.ConstDeclContext):
        name = ctx.ID().getText()
        vtype = self.resolve_type(ctx.typeSpec())
        val = self.coerce_value(vtype, self.visit(ctx.expr()))
        self.cur_scopes[-1][name] = val

    def visitBlock(self, ctx: NifParser.BlockContext):
        new_scope: Dict[str, Any] = {}
        for bname, bval in self.pending_bindings:
            new_scope[bname] = bval
        self.pending_bindings = []
        self.cur_scopes.append(new_scope)
        try:
            for item in ctx.blockItem():
                self.visit(item)
        finally:
            self.cur_scopes.pop()

    # --- Робота з LValue ---
    def resolve_lvalue_cell(self, ctx: NifParser.LvalueContext) -> RefCell:
        base_name = ctx.ID(0).getText()
        cell = self.var_ref_cell(base_name)
        children = ctx.children[1:]
        i = 0
        while i < len(children):
            tok = children[i].getText()
            cur_obj = cell.get()
            if tok == "[":
                idx = self.visit(children[i + 1])
                if not isinstance(cur_obj, NifArray) or idx < 0 or idx >= len(cur_obj):
                    raise NifRuntimeException(
                        f"[Runtime Error] У рядку {ctx.start.line}: IndexOutOfBounds (індекс {idx})"
                    )
                cell = RefCell(cur_obj, idx)
                i += 3
            elif tok == ".":
                fname = children[i + 1].getText()
                cell = RefCell(cur_obj, fname)
                i += 2
            else:
                i += 1
        return cell

    def resolve_expr_ref_cell(self, expr_ctx: NifParser.ExprContext) -> RefCell:
        if isinstance(expr_ctx, NifParser.IdExprContext):
            return self.var_ref_cell(expr_ctx.ID().getText())
        if isinstance(expr_ctx, NifParser.ArrayAccessExprContext):
            parent = self.resolve_expr_ref_cell(expr_ctx.expr(0)).get()
            idx = self.visit(expr_ctx.expr(1))
            if not isinstance(parent, NifArray) or idx < 0 or idx >= len(parent):
                raise NifRuntimeException(
                    f"[Runtime Error] У рядку {expr_ctx.start.line}: IndexOutOfBounds (індекс {idx})"
                )
            return RefCell(parent, idx)
        if isinstance(expr_ctx, NifParser.FieldAccessExprContext):
            parent = self.resolve_expr_ref_cell(expr_ctx.expr()).get()
            return RefCell(parent, expr_ctx.ID().getText())
        raise NifRuntimeException("[Runtime Error] Некоректний ref-аргумент")

    def visitAssignStmt(self, ctx: NifParser.AssignStmtContext):
        cell = self.resolve_lvalue_cell(ctx.lvalue())
        val = self.visit(ctx.expr())
        old = cell.get()
        if type(old) is float and type(val) is int:
            val = float(val)
        elif isinstance(val, NifRecordInstance):
            val = copy.deepcopy(val)
        cell.set(val)

    def invoke_function(self, finfo: FuncInfo, arg_ctxs: List[NifParser.ArgumentContext]) -> Any:
        bindings: List[Tuple[str, Any]] = []
        for pinfo, actx in zip(finfo.params, arg_ctxs):
            if pinfo.is_ref:
                bindings.append((pinfo.name, self.resolve_expr_ref_cell(actx.expr())))
            else:
                raw_val = self.visit(actx.expr())
                bindings.append((pinfo.name, self.coerce_value(pinfo.param_type, raw_val)))

        self.frames.append([])
        saved_pending = self.pending_bindings
        self.pending_bindings = bindings
        try:
            self.visit(finfo.ctx.block())
        except _ReturnSignal as ret:
            return self.coerce_value(finfo.return_type, ret.value)
        finally:
            self.pending_bindings = saved_pending
            self.frames.pop()
        return self.default_value(finfo.return_type) if finfo.return_type != "Void" else None

    def visitFuncCallStmt(self, ctx: NifParser.FuncCallStmtContext):
        finfo = self.functions[ctx.ID().getText()]
        args = ctx.arguments().argument() if ctx.arguments() is not None else []
        self.invoke_function(finfo, args)

    def visitInputStmt(self, ctx: NifParser.InputStmtContext):
        cell = self.resolve_lvalue_cell(ctx.lvalue())
        cur = cell.get()
        line_str = sys.stdin.readline()
        if line_str == "":
            raise NifRuntimeException(f"[Runtime Error] У рядку {ctx.start.line}: неочікуваний EOF при read()")
        raw = line_str.rstrip("\r\n")
        try:
            if type(cur) is bool:
                low = raw.strip().lower()
                if low == "true":
                    cell.set(True)
                elif low == "false":
                    cell.set(False)
                else:
                    raise ValueError(raw)
            elif type(cur) is int:
                cell.set(int(raw.strip()))
            elif type(cur) is float:
                cell.set(float(raw.strip()))
            else:
                cell.set(raw)
        except ValueError:
            raise NifRuntimeException(
                f"[Runtime Error] У рядку {ctx.start.line}: InputFormatError — некоректне значення '{raw}'"
            )

    def format_output(self, val: Any) -> str:
        if type(val) is bool:
            return "True" if val else "False"
        if type(val) is float:
            if val.is_integer() and abs(val) < 1e15:
                return str(int(val))
            return f"{val:.15g}"
        if isinstance(val, NifRecordInstance):
            return val.rec_name
        return str(val)

    def visitOutputStmt(self, ctx: NifParser.OutputStmtContext):
        if ctx.arguments() is None:
            print()
            return
        for actx in ctx.arguments().argument():
            val = self.visit(actx.expr())
            print(self.format_output(val))

    def visitIfStmt(self, ctx: NifParser.IfStmtContext):
        if self.visit(ctx.expr()):
            self.visit(ctx.block(0))
        elif ctx.ifStmt() is not None:
            self.visit(ctx.ifStmt())
        elif ctx.block(1) is not None:
            self.visit(ctx.block(1))

    def visitWhileStmt(self, ctx: NifParser.WhileStmtContext):
        while self.visit(ctx.expr()):
            try:
                self.visit(ctx.block())
            except _ContinueSignal:
                continue
            except _BreakSignal:
                break

    def visitForStmt(self, ctx: NifParser.ForStmtContext):
        iter_name = ctx.ID().getText()
        start_val = self.visit(ctx.expr(0))
        end_val = self.visit(ctx.expr(1))
        i = start_val
        while i <= end_val:
            self.pending_bindings = [(iter_name, i)]
            try:
                self.visit(ctx.block())
            except _ContinueSignal:
                pass
            except _BreakSignal:
                break
            i += 1

    def visitBreakStmt(self, ctx: NifParser.BreakStmtContext):
        raise _BreakSignal()

    def visitContinueStmt(self, ctx: NifParser.ContinueStmtContext):
        raise _ContinueSignal()

    def visitReturnStmt(self, ctx: NifParser.ReturnStmtContext):
        val = self.visit(ctx.expr()) if ctx.expr() is not None else None
        raise _ReturnSignal(val)

    # --- Обчислення виразів ---
    def visitParenExpr(self, ctx: NifParser.ParenExprContext) -> Any:
        return self.visit(ctx.expr())

    def visitLiteralExpr(self, ctx: NifParser.LiteralExprContext) -> Any:
        return self.visit(ctx.literal())

    def visitIntLiteral(self, ctx: NifParser.IntLiteralContext) -> int:
        return int(ctx.INT().getText().replace("_", ""))

    def visitDoubleLiteral(self, ctx: NifParser.DoubleLiteralContext) -> float:
        return float(ctx.DOUBLE().getText().replace("_", ""))

    def visitBoolLiteral(self, ctx: NifParser.BoolLiteralContext) -> bool:
        return ctx.BOOL().getText() == "true"

    def visitStringLiteral(self, ctx: NifParser.StringLiteralContext) -> str:
        raw = ctx.STRING().getText()[1:-1]
        out = []
        i = 0
        while i < len(raw):
            if raw[i] == "\\" and i + 1 < len(raw):
                nxt = raw[i + 1]
                if nxt == "n":
                    out.append("\n")
                elif nxt == "t":
                    out.append("\t")
                elif nxt == "r":
                    out.append("\r")
                elif nxt == '"':
                    out.append('"')
                elif nxt == "\\":
                    out.append("\\")
                else:
                    out.append(nxt)
                i += 2
            else:
                out.append(raw[i])
                i += 1
        return "".join(out)

    def visitIdExpr(self, ctx: NifParser.IdExprContext) -> Any:
        val = self.read_var(ctx.ID().getText())
        return copy.deepcopy(val) if isinstance(val, NifRecordInstance) else val

    def visitFuncCallExpr(self, ctx: NifParser.FuncCallExprContext) -> Any:
        finfo = self.functions[ctx.ID().getText()]
        args = ctx.arguments().argument() if ctx.arguments() is not None else []
        return self.invoke_function(finfo, args)

    def visitArrayAccessExpr(self, ctx: NifParser.ArrayAccessExprContext) -> Any:
        arr = self.visit(ctx.expr(0))
        idx = self.visit(ctx.expr(1))
        if not isinstance(arr, NifArray) or idx < 0 or idx >= len(arr):
            raise NifRuntimeException(
                f"[Runtime Error] У рядку {ctx.start.line}: IndexOutOfBounds (індекс {idx})"
            )
        val = arr[idx]
        return copy.deepcopy(val) if isinstance(val, NifRecordInstance) else val

    def visitFieldAccessExpr(self, ctx: NifParser.FieldAccessExprContext) -> Any:
        rec = self.visit(ctx.expr())
        val = rec[ctx.ID().getText()]
        return copy.deepcopy(val) if isinstance(val, NifRecordInstance) else val

    def visitUnaryExpr(self, ctx: NifParser.UnaryExprContext) -> Any:
        op = ctx.op.text
        val = self.visit(ctx.expr())
        if op == "+":
            return val
        if op == "-":
            return -val
        if op == "!":
            return not val
        return val

    def visitPowerExpr(self, ctx: NifParser.PowerExprContext) -> Any:
        left = self.visit(ctx.expr(0))
        right = self.visit(ctx.expr(1))
        res = math.pow(float(left), float(right))
        if type(left) is int and type(right) is int:
            return int(res)
        return res

    def visitMulDivModExpr(self, ctx: NifParser.MulDivModExprContext) -> Any:
        left = self.visit(ctx.expr(0))
        right = self.visit(ctx.expr(1))
        op = ctx.op.text
        if op == "*":
            return left * right
        if op in ("/", "%") and right == 0:
            raise NifRuntimeException(f"[Runtime Error] У рядку {ctx.start.line}: DivisionByZero")
        if op == "/":
            if type(left) is int and type(right) is int:
                return int(left / right)
            return float(left) / float(right)
        if op == "%":
            q = int(left / right)
            return left - q * right
        return 0

    def visitAddSubExpr(self, ctx: NifParser.AddSubExprContext) -> Any:
        left = self.visit(ctx.expr(0))
        right = self.visit(ctx.expr(1))
        return left + right if ctx.op.text == "+" else left - right

    def visitRelExpr(self, ctx: NifParser.RelExprContext) -> bool:
        left = self.visit(ctx.expr(0))
        right = self.visit(ctx.expr(1))
        op = ctx.op.text
        if op == "<":
            return left < right
        if op == "<=":
            return left <= right
        if op == ">":
            return left > right
        return left >= right

    def visitEqExpr(self, ctx: NifParser.EqExprContext) -> bool:
        left = self.visit(ctx.expr(0))
        right = self.visit(ctx.expr(1))
        return (left == right) if ctx.op.text == "==" else (left != right)

    def visitAndExpr(self, ctx: NifParser.AndExprContext) -> bool:
        return bool(self.visit(ctx.expr(0))) and bool(self.visit(ctx.expr(1)))

    def visitOrExpr(self, ctx: NifParser.OrExprContext) -> bool:
        return bool(self.visit(ctx.expr(0))) or bool(self.visit(ctx.expr(1)))


# =====================================================================
# 5. ВІЗУАЛІЗАЦІЯ ТОКЕНІВ ТА ДЕРЕВА РОЗБОРУ ANTLR4 У ТЕРМІНАЛІ
# =====================================================================

TYPE_NAMES = {"Int", "Double", "Bool", "String", "Void"}


def format_parse_tree(node, rule_names: List[str], indent: int = 0) -> str:
    pad = "  " * indent
    if isinstance(node, TerminalNodeImpl):
        tok = node.symbol
        if tok.type == Token.EOF:
            return f"{pad}<EOF>"
        return f"{pad}'{tok.text}'"
    rule_name = rule_names[node.getRuleIndex()]
    children = [format_parse_tree(ch, rule_names, indent + 1) for ch in (node.children or [])]
    if len(children) == 1 and "\n" not in children[0]:
        return f"{pad}{rule_name}: {children[0].strip()}"
    return f"{pad}{rule_name}\n" + "\n".join(children)


def print_token_table(token_stream: CommonTokenStream):
    print("\n" + "=" * 72)
    print("         ТАБЛИЦЯ ТОКЕНІВ (ANTLR4 NifLexer)")
    print("=" * 72)
    print(f"{'№':<6}{'Рядок:Стовп':<14}{'Тип токена':<20}{'Лексема'}")
    print("-" * 72)
    symbolic = NifParser.symbolicNames
    idx = 1
    for tok in token_stream.tokens:
        if tok.type == Token.EOF:
            tname = "EOF"
        elif 0 <= tok.type < len(symbolic) and symbolic[tok.type] != "<INVALID>":
            tname = symbolic[tok.type]
        elif tok.text in TYPE_NAMES:
            tname = "TYPE_NAME"
        elif tok.text.isalpha():
            tname = "KEYWORD"
        else:
            tname = "OP_PUNCT"
        pos = f"{tok.line}:{tok.column + 1}"
        print(f"{idx:<6}{pos:<14}{tname:<20}{tok.text}")
        idx += 1
    print("=" * 72)


def main():
    ap = argparse.ArgumentParser(description="КП6: Транслятор та інтерпретатор мови Nif на базі ANTLR4")
    ap.add_argument("file", help="Шлях до вхідного файлу .nif")
    ap.add_argument("--tokens", action="store_true", help="Вивести таблицю розпізнаних токенів NifLexer")
    ap.add_argument("--tree", action="store_true", help="Вивести дерево синтаксичного розбору NifParser")
    ap.add_argument("--check-only", action="store_true", help="Виконати лише аналіз без запуску програми")
    ap.add_argument("--all", action="store_true", help="Вивести всі фази (токени + дерево + семантика + виконання)")
    args = ap.parse_args()

    try:
        with open(args.file, "r", encoding="utf-8") as f:
            source_lines = f.read().splitlines()
    except OSError as exc:
        print(f"[File Error] Не вдалося відкрити '{args.file}': {exc}", file=sys.stderr)
        sys.exit(1)

    try:
        # 1. Лексичний аналіз (ANTLR4 NifLexer)
        input_stream = FileStream(args.file, encoding="utf-8")
        lexer = NifLexer(input_stream)
        lexer.removeErrorListeners()
        lexer.addErrorListener(NifErrorListener("Lexer", source_lines))

        token_stream = CommonTokenStream(lexer)
        token_stream.fill()

        if args.tokens or args.all:
            print_token_table(token_stream)

        # 2. Синтаксичний аналіз (ANTLR4 NifParser)
        parser = NifParser(token_stream)
        parser.removeErrorListeners()
        parser.addErrorListener(NifErrorListener("Parser", source_lines))
        tree = parser.program()

        if args.tree or args.all:
            print("\n" + "=" * 72)
            print("         ДЕРЕВО СИНТАКСИЧНОГО РОЗБОРУ (ANTLR4 ParseTree)")
            print("=" * 72)
            print("S-вираз ANTLR4:")
            print(" ", tree.toStringTree(recog=parser))
            print("\nІєрархічне дерево:")
            print(format_parse_tree(tree, parser.ruleNames))
            print("=" * 72)

        # 3. Статичний семантичний аналіз (NifSemanticVisitor)
        sem = NifSemanticVisitor()
        sem.visit(tree)

        visible_tokens = sum(1 for t in token_stream.tokens if t.type != Token.EOF)
        print(
            f"[ANTLR4 OK] Файл '{args.file}': лексичний ({visible_tokens} токенів), "
            f"синтаксичний та семантичний аналіз успішні "
            f"(записів: {len(sem.records)}, функцій: {len(sem.functions)}, псевдонімів: {len(sem.typealiases)})."
        )

        if args.check_only:
            return

        # 4. Інтерпретація програми по дереву ANTLR4 (NifInterpreterVisitor)
        print("--- Результат виконання програми (ANTLR4 Interpreter) ---")
        interp = NifInterpreterVisitor(sem)
        interp.visit(tree)

    except (NifSyntaxException, NifSemanticException, NifRuntimeException) as err:
        print(err, file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
