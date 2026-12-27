#include <monlang-LV2/stmt/BreakStatement.h>

/* impl only */
#include <monlang-LV1/ast/Atom.h>

#include <utils/assert-utils.h>
#include <utils/mem-utils.h>
#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#define unless(x) if(!(x))

const my::string BreakStatement::KEYWORD = "break";

bool peekBreakStatement(const ProgramSentence& sentence) {
    unless (sentence.programWords.size() >= 1) {
        return false;
    }

    auto pw = sentence.programWords[0];
    unless (std::holds_alternative<Atom*>(pw)) {
        return false;
    }

    auto atom = *std::get<Atom*>(pw);
    return atom.value == BreakStatement::KEYWORD;
}

static ProgramSentence consumeSentence(LV1::Program&);

BreakStatement* consumeBreakStatement(LV1::Program& prog) {
    auto sentence = consumeSentence(prog);
    auto breakStmt = BreakStatement{};
    breakStmt._tokenLeadingNewlines = sentence._tokenLeadingNewlines;
    breakStmt._tokenIndentSpaces = sentence._tokenIndentSpaces;
    breakStmt._tokenLen = sentence._tokenLen;
    breakStmt._tokenTrailingNewlines = sentence._tokenTrailingNewlines;
    return move_to_heap(breakStmt);
}

static ProgramSentence consumeSentence(LV1::Program& prog) {
    ASSERT (prog.sentences.size() > 0);
    auto res = prog.sentences[0];
    prog.sentences = my::vector<ProgramSentence>(
        prog.sentences.begin() + 1,
        prog.sentences.end()
    );
    return res;
}
