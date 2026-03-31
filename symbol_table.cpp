#include "symbol_table.h"
#include <sstream>

std::string symbolKindToString(SymbolKind k) {
    switch (k) {
        case SymbolKind::VAR: return "VAR";
        case SymbolKind::FUNC: return "FUNC";
        case SymbolKind::PARAM: return "PARAM";
        default: return "UNKNOWN";
    }
}

std::string SymbolEntry::toString() const {
    std::ostringstream ss;
    ss << "[Scope " << scopeLevel << "] " << name << "\t"
       << symbolKindToString(kind) << "\t"
       << dataTypeToString(type);
    if (isPointer) ss << "*";
    ss << "\toffset=" << memOffset
       << "\tinit=" << (isInit ? "true" : "false");
    return ss.str();
}

SymbolTable::SymbolTable() : offsetCounter(0) {
    // Start with global scope
    scopes.push_back({});
}

void SymbolTable::enterScope() {
    scopes.push_back({});
    offsetCounter = 0;
}

void SymbolTable::exitScope() {
    if (scopes.size() > 1) {
        scopes.pop_back();
    }
}

bool SymbolTable::declare(const SymbolEntry& entry) {
    auto& currentScope = scopes.back();
    if (currentScope.find(entry.name) != currentScope.end()) {
        return false; // duplicate in same scope
    }
    SymbolEntry e = entry;
    e.scopeLevel = (int)scopes.size() - 1;
    e.memOffset = offsetCounter++;
    currentScope[entry.name] = e;
    return true;
}

SymbolEntry* SymbolTable::lookup(const std::string& name) {
    for (int i = (int)scopes.size() - 1; i >= 0; i--) {
        auto it = scopes[i].find(name);
        if (it != scopes[i].end()) {
            return &it->second;
        }
    }
    return nullptr;
}

SymbolEntry* SymbolTable::lookupCurrent(const std::string& name) {
    auto& currentScope = scopes.back();
    auto it = currentScope.find(name);
    if (it != currentScope.end()) {
        return &it->second;
    }
    return nullptr;
}

int SymbolTable::currentScopeLevel() const {
    return (int)scopes.size() - 1;
}

std::vector<SymbolEntry> SymbolTable::getAllEntries() const {
    std::vector<SymbolEntry> all;
    for (auto& scope : scopes) {
        for (auto& pair : scope) {
            all.push_back(pair.second);
        }
    }
    return all;
}

void SymbolTable::printTable() const {
    for (int i = 0; i < (int)scopes.size(); i++) {
        for (auto& pair : scopes[i]) {
            std::cout << pair.second.toString() << std::endl;
        }
    }
}
