#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "../ast/ast.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

enum class SymbolKind { VAR, FUNC, PARAM };

std::string symbolKindToString(SymbolKind k);

struct SymbolEntry {
    std::string name;
    DataType type;
    SymbolKind kind;
    int scopeLevel;
    int memOffset;
    bool isInit;
    bool isPointer = false;
    std::vector<DataType> paramTypes;  // for FUNC
    DataType returnType = DataType::VOID; // for FUNC

    std::string toString() const;
};

class SymbolTable {
public:
    SymbolTable();

    void enterScope();
    void exitScope();
    bool declare(const SymbolEntry& entry);
    SymbolEntry* lookup(const std::string& name);
    SymbolEntry* lookupCurrent(const std::string& name);
    void printTable() const;
    int currentScopeLevel() const;
    std::vector<SymbolEntry> getAllEntries() const;

private:
    std::vector<std::unordered_map<std::string, SymbolEntry>> scopes;
    int offsetCounter;
};

#endif // SYMBOL_TABLE_H
