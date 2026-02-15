#include <iostream>
#include <string>

#include "LspBaselineFeatures.h"

int main() {
    using namespace npp::ui;

    if (MapLexerToLspLanguageId("cpp") != "cpp" ||
        MapLexerToLspLanguageId("python") != "python" ||
        MapLexerToLspLanguageId("xml") != "html" ||
        !MapLexerToLspLanguageId("null").empty()) {
        std::cerr << "lexer-to-language-id mapping regression\n";
        return 1;
    }

    const std::string source =
        "int helper(int value) {\n"
        "    return value + 1;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    return helper(41);\n"
        "}\n";

    const std::size_t helperCall = source.find("helper(41)");
    const std::string extracted = ExtractWordAt(source, helperCall);
    if (extracted != "helper") {
        std::cerr << "failed to extract symbol under caret\n";
        return 2;
    }

    const int definitionLine = FindBaselineDefinitionLine(source, "helper");
    if (definitionLine != 0) {
        std::cerr << "failed to find expected baseline definition line\n";
        return 3;
    }

    const std::string diagnosticSample =
        "line with trailing whitespace  \n"
        "\tline with tab\n"
        + std::string(145, 'x') + "\n";
    const auto diagnostics = CollectBaselineDiagnostics(diagnosticSample);
    if (diagnostics.size() < 3) {
        std::cerr << "expected baseline diagnostics were not produced\n";
        return 4;
    }

    {
        const auto expansion = ExpandBaselineSnippet(
            "def ${1:name}(${2:args}):\n\t$0\n# ${TM_FILENAME_BASE}\n",
            "/tmp/example_script.py");
        if (expansion.expandedTextUtf8.find("example_script") == std::string::npos) {
            std::cerr << "snippet variable expansion failed\n";
            return 5;
        }
        if (expansion.tabStops.size() < 2 || expansion.tabStops[0].index != 1 || expansion.tabStops[1].index != 2) {
            std::cerr << "snippet tab stop parsing failed\n";
            return 6;
        }
        if (expansion.finalCursor == std::string::npos) {
            std::cerr << "snippet final cursor parsing failed\n";
            return 7;
        }
    }

    {
        const auto completions = CollectBaselineCompletionItems("python");
        if (completions.empty() || !completions.front().isSnippet) {
            std::cerr << "baseline completion snippet collection failed\n";
            return 8;
        }
    }

    std::cout << "LSP baseline UX regression checks passed\n";
    return 0;
}
