#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <cstdlib>

enum class VarStorage {
    Global,
    Local,
    Param,
    RefParam
};

struct VarSymb{
    std::string VarName;
    std::string VarType;
    bool isConst;
    bool isAssigned;
    int lineNum;
    std::string psmName;
    std::string cilName;
    VarStorage storage = VarStorage::Local;
};

struct FuncParam {
    std::string name;
    std::string type;
    bool isRef;
    bool isConst = false;
};
struct FuncSymb {
    std::string name;
    std::string returnType;
    std::vector<FuncParam> params;
    int line;
};

class semantic{
    private:
        std::vector<std::unordered_map<std::string, VarSymb>> scope;
        int loop_depth = 0;

        std::unordered_map<std::string, FuncSymb> tableOfFuncs;

        std::unordered_map<std::string, std::unordered_map<std::string, std::string>> tableOfRecords;

        std::unordered_map<std::string, std::string> tableOfTypealiases;
    public:
        semantic(){
            scope.push_back({});
        }

        size_t scopeDepth() const {
            return scope.size();
        }

        VarSymb* findVar(const std::string& lexem);
        void enter_scope();
        void exit_scope();

        void enter_loop();
        void exit_loop();
        void loop_control(const std::string op, int line);

        void declareVar(std::string lexem, std::string type, bool ifconst, int line);
        void checkAssignType(std::string lexem, std::string exprType, int line);

        std::string useVar(std::string lexem, int line);

        void declareFunc(const std::string& name, const std::string& returnType, const std::vector<FuncParam>& params, int line);
        FuncSymb* findFunc(const std::string& name);

        void declareRecord(const std::string& recName, const std::unordered_map<std::string, std::string>& fields);
        bool hasRecord(const std::string& recName) const;
        bool hasRecordField(const std::string& recName, const std::string& fieldName) const;
        std::string getRecordFieldType(const std::string& recName, const std::string& fieldName) const;

        void declareTypealias(const std::string& alias, const std::string& realType) {
            tableOfTypealiases[alias] = realType;
        }
        bool hasTypealias(const std::string& alias) const {
            return tableOfTypealiases.find(alias) != tableOfTypealiases.end();
        }
        std::string getTypealias(const std::string& alias) const {
            auto it = tableOfTypealiases.find(alias);
            return (it != tableOfTypealiases.end()) ? it->second : "";
        }

        std::unordered_map<std::string, FuncSymb> getTableOfFuncs() const {
            return tableOfFuncs;
        }
};