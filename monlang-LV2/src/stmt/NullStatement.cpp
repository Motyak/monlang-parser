#include <monlang-LV2/stmt/NullStatement.h>

/* impl only */
#include <monlang-LV1/ast/Atom.h>

#include <utils/assert-utils.h>
#include <utils/mem-utils.h>
#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#define unless(x) if(!(x))

const my::string NullStatement::KEYWORD = ";";

bool peekNullStatement(const ProgramSentence& sentence) {
    unless (sentence.programWords.size() >= 1) {
        return false;
    }

    auto pw = sentence.programWords[0];
    unless (std::holds_alternative<Atom*>(pw)) {
        return false;
    }

    auto atom = *std::get<Atom*>(pw);
    return atom.value == NullStatement::KEYWORD;
}

static ProgramSentence consumeSentence(LV1::Program&);

NullStatement* consumeNullStatement(LV1::Program& prog) {
    auto sentence = consumeSentence(prog);
    auto nullStmt = NullStatement{};
    nullStmt._tokenLeadingNewlines = sentence._tokenLeadingNewlines;
    nullStmt._tokenIndentSpaces = sentence._tokenIndentSpaces;
    nullStmt._tokenLen = sentence._tokenLen;
    nullStmt._tokenTrailingNewlines = sentence._tokenTrailingNewlines;
    return move_to_heap(nullStmt);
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
