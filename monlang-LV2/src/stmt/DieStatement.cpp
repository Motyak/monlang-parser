#include <monlang-LV2/stmt/DieStatement.h>

/* impl only */
#include <monlang-LV1/ast/Atom.h>

#include <utils/assert-utils.h>
#include <utils/mem-utils.h>
#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#define unless(x) if(!(x))

const my::string DieStatement::KEYWORD = "die";

bool peekDieStatement(const ProgramSentence& sentence) {
    unless (sentence.programWords.size() >= 1) {
        return false;
    }

    auto pw = sentence.programWords[0];
    unless (std::holds_alternative<Atom*>(pw)) {
        return false;
    }

    auto atom = *std::get<Atom*>(pw);
    return atom.value == DieStatement::KEYWORD;
}

static ProgramSentence consumeSentence(LV1::Program&);

DieStatement* consumeDieStatement(LV1::Program& prog) {
    auto sentence = consumeSentence(prog);
    auto dieStmt = DieStatement{};
    dieStmt._tokenLeadingNewlines = sentence._tokenLeadingNewlines;
    dieStmt._tokenIndentSpaces = sentence._tokenIndentSpaces;
    dieStmt._tokenLen = sentence._tokenLen;
    dieStmt._tokenTrailingNewlines = sentence._tokenTrailingNewlines;
    return move_to_heap(dieStmt);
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
