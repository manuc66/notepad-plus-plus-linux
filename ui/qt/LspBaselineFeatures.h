#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace npp::ui {

struct BaselineDiagnostic {
    int line = 0;
    std::string severity;
    std::string code;
    std::string message;
};

struct BaselineDocumentSymbol {
    int line = 0;
    std::string kind;
    std::string name;
};

struct BaselineCodeAction {
    std::string id;
    int line = 0;
    std::string title;
};

struct BaselineSnippetTabStop {
    int index = 0;
    std::size_t start = 0;
    std::size_t end = 0;
};

struct BaselineSnippetExpansion {
    std::string expandedTextUtf8;
    std::vector<BaselineSnippetTabStop> tabStops;
    std::size_t finalCursor = std::string::npos;
};

struct BaselineCompletionItem {
    std::string label;
    std::string insertText;
    bool isSnippet = false;
};

std::string MapLexerToLspLanguageId(const std::string& lexerName);

std::string ExtractWordAt(const std::string& textUtf8, std::size_t caretByteOffset);

int FindBaselineDefinitionLine(const std::string& textUtf8, const std::string& symbol);

int RenameBaselineSymbol(
    std::string* textUtf8,
    const std::string& oldSymbol,
    const std::string& newSymbol,
    std::size_t maxReplacements = 10000);

std::vector<BaselineDiagnostic> CollectBaselineDiagnostics(
    const std::string& textUtf8,
    std::size_t maxIssues = 64);

std::vector<BaselineDocumentSymbol> CollectBaselineDocumentSymbols(
    const std::string& textUtf8,
    std::size_t maxSymbols = 256);

std::vector<BaselineCodeAction> CollectBaselineCodeActions(
    const std::vector<BaselineDiagnostic>& diagnostics,
    std::size_t maxActions = 64);

bool ApplyBaselineCodeAction(
    std::string* textUtf8,
    const std::string& actionId,
    int line,
    int tabWidth);

BaselineSnippetExpansion ExpandBaselineSnippet(
    const std::string& snippetTextUtf8,
    const std::string& filePathUtf8);

std::vector<BaselineCompletionItem> CollectBaselineCompletionItems(
    const std::string& lexerName,
    std::size_t maxItems = 32);

}  // namespace npp::ui
