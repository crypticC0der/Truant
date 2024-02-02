
// Generated from CAsyntax.g4 by ANTLR 4.13.1


#include "CAsyntaxLexer.h"


using namespace antlr4;



using namespace antlr4;

namespace {

struct CAsyntaxLexerStaticData final {
  CAsyntaxLexerStaticData(std::vector<std::string> ruleNames,
                          std::vector<std::string> channelNames,
                          std::vector<std::string> modeNames,
                          std::vector<std::string> literalNames,
                          std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), channelNames(std::move(channelNames)),
        modeNames(std::move(modeNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  CAsyntaxLexerStaticData(const CAsyntaxLexerStaticData&) = delete;
  CAsyntaxLexerStaticData(CAsyntaxLexerStaticData&&) = delete;
  CAsyntaxLexerStaticData& operator=(const CAsyntaxLexerStaticData&) = delete;
  CAsyntaxLexerStaticData& operator=(CAsyntaxLexerStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> channelNames;
  const std::vector<std::string> modeNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag casyntaxlexerLexerOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
CAsyntaxLexerStaticData *casyntaxlexerLexerStaticData = nullptr;

void casyntaxlexerLexerInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (casyntaxlexerLexerStaticData != nullptr) {
    return;
  }
#else
  assert(casyntaxlexerLexerStaticData == nullptr);
#endif
  auto staticData = std::make_unique<CAsyntaxLexerStaticData>(
    std::vector<std::string>{
      "T__0", "T__1", "T__2", "T__3", "T__4", "T__5", "T__6", "T__7", "T__8", 
      "T__9", "T__10", "T__11", "T__12", "T__13", "OP", "COMPARISON", "BOOLFLAG", 
      "COLOR", "NAME", "INTEGER", "REAL", "WS"
    },
    std::vector<std::string>{
      "DEFAULT_TOKEN_CHANNEL", "HIDDEN"
    },
    std::vector<std::string>{
      "DEFAULT_MODE"
    },
    std::vector<std::string>{
      "", "';'", "'let'", "':'", "','", "'->'", "'if'", "'else'", "'('", 
      "')'", "'not'", "'rand'", "'.'", "'nm'", "'nv'"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "OP", 
      "COMPARISON", "BOOLFLAG", "COLOR", "NAME", "INTEGER", "REAL", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,0,22,132,6,-1,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,
  	6,2,7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,
  	7,14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,
  	7,21,1,0,1,0,1,1,1,1,1,1,1,1,1,2,1,2,1,3,1,3,1,4,1,4,1,4,1,5,1,5,1,5,
  	1,6,1,6,1,6,1,6,1,6,1,7,1,7,1,8,1,8,1,9,1,9,1,9,1,9,1,10,1,10,1,10,1,
  	10,1,10,1,11,1,11,1,12,1,12,1,12,1,13,1,13,1,13,1,14,1,14,1,15,1,15,1,
  	15,1,15,3,15,94,8,15,1,16,1,16,1,16,1,17,1,17,1,17,1,17,1,17,1,17,1,17,
  	1,17,1,18,4,18,108,8,18,11,18,12,18,109,1,19,1,19,1,19,5,19,115,8,19,
  	10,19,12,19,118,9,19,3,19,120,8,19,1,20,1,20,1,20,4,20,125,8,20,11,20,
  	12,20,126,1,21,1,21,1,21,1,21,0,0,22,1,1,3,2,5,3,7,4,9,5,11,6,13,7,15,
  	8,17,9,19,10,21,11,23,12,25,13,27,14,29,15,31,16,33,17,35,18,37,19,39,
  	20,41,21,43,22,1,0,6,3,0,38,38,94,94,124,124,2,0,48,57,97,102,2,0,65,
  	90,97,122,1,0,49,57,1,0,48,57,3,0,9,10,13,13,32,32,136,0,1,1,0,0,0,0,
  	3,1,0,0,0,0,5,1,0,0,0,0,7,1,0,0,0,0,9,1,0,0,0,0,11,1,0,0,0,0,13,1,0,0,
  	0,0,15,1,0,0,0,0,17,1,0,0,0,0,19,1,0,0,0,0,21,1,0,0,0,0,23,1,0,0,0,0,
  	25,1,0,0,0,0,27,1,0,0,0,0,29,1,0,0,0,0,31,1,0,0,0,0,33,1,0,0,0,0,35,1,
  	0,0,0,0,37,1,0,0,0,0,39,1,0,0,0,0,41,1,0,0,0,0,43,1,0,0,0,1,45,1,0,0,
  	0,3,47,1,0,0,0,5,51,1,0,0,0,7,53,1,0,0,0,9,55,1,0,0,0,11,58,1,0,0,0,13,
  	61,1,0,0,0,15,66,1,0,0,0,17,68,1,0,0,0,19,70,1,0,0,0,21,74,1,0,0,0,23,
  	79,1,0,0,0,25,81,1,0,0,0,27,84,1,0,0,0,29,87,1,0,0,0,31,93,1,0,0,0,33,
  	95,1,0,0,0,35,98,1,0,0,0,37,107,1,0,0,0,39,119,1,0,0,0,41,121,1,0,0,0,
  	43,128,1,0,0,0,45,46,5,59,0,0,46,2,1,0,0,0,47,48,5,108,0,0,48,49,5,101,
  	0,0,49,50,5,116,0,0,50,4,1,0,0,0,51,52,5,58,0,0,52,6,1,0,0,0,53,54,5,
  	44,0,0,54,8,1,0,0,0,55,56,5,45,0,0,56,57,5,62,0,0,57,10,1,0,0,0,58,59,
  	5,105,0,0,59,60,5,102,0,0,60,12,1,0,0,0,61,62,5,101,0,0,62,63,5,108,0,
  	0,63,64,5,115,0,0,64,65,5,101,0,0,65,14,1,0,0,0,66,67,5,40,0,0,67,16,
  	1,0,0,0,68,69,5,41,0,0,69,18,1,0,0,0,70,71,5,110,0,0,71,72,5,111,0,0,
  	72,73,5,116,0,0,73,20,1,0,0,0,74,75,5,114,0,0,75,76,5,97,0,0,76,77,5,
  	110,0,0,77,78,5,100,0,0,78,22,1,0,0,0,79,80,5,46,0,0,80,24,1,0,0,0,81,
  	82,5,110,0,0,82,83,5,109,0,0,83,26,1,0,0,0,84,85,5,110,0,0,85,86,5,118,
  	0,0,86,28,1,0,0,0,87,88,7,0,0,0,88,30,1,0,0,0,89,94,2,60,62,0,90,91,5,
  	109,0,0,91,92,5,111,0,0,92,94,5,100,0,0,93,89,1,0,0,0,93,90,1,0,0,0,94,
  	32,1,0,0,0,95,96,5,115,0,0,96,97,3,39,19,0,97,34,1,0,0,0,98,99,5,35,0,
  	0,99,100,7,1,0,0,100,101,7,1,0,0,101,102,7,1,0,0,102,103,7,1,0,0,103,
  	104,7,1,0,0,104,105,7,1,0,0,105,36,1,0,0,0,106,108,7,2,0,0,107,106,1,
  	0,0,0,108,109,1,0,0,0,109,107,1,0,0,0,109,110,1,0,0,0,110,38,1,0,0,0,
  	111,120,5,48,0,0,112,116,7,3,0,0,113,115,7,4,0,0,114,113,1,0,0,0,115,
  	118,1,0,0,0,116,114,1,0,0,0,116,117,1,0,0,0,117,120,1,0,0,0,118,116,1,
  	0,0,0,119,111,1,0,0,0,119,112,1,0,0,0,120,40,1,0,0,0,121,122,3,39,19,
  	0,122,124,5,46,0,0,123,125,7,4,0,0,124,123,1,0,0,0,125,126,1,0,0,0,126,
  	124,1,0,0,0,126,127,1,0,0,0,127,42,1,0,0,0,128,129,7,5,0,0,129,130,1,
  	0,0,0,130,131,6,21,0,0,131,44,1,0,0,0,6,0,93,109,116,119,126,1,6,0,0
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  casyntaxlexerLexerStaticData = staticData.release();
}

}

CAsyntaxLexer::CAsyntaxLexer(CharStream *input) : Lexer(input) {
  CAsyntaxLexer::initialize();
  _interpreter = new atn::LexerATNSimulator(this, *casyntaxlexerLexerStaticData->atn, casyntaxlexerLexerStaticData->decisionToDFA, casyntaxlexerLexerStaticData->sharedContextCache);
}

CAsyntaxLexer::~CAsyntaxLexer() {
  delete _interpreter;
}

std::string CAsyntaxLexer::getGrammarFileName() const {
  return "CAsyntax.g4";
}

const std::vector<std::string>& CAsyntaxLexer::getRuleNames() const {
  return casyntaxlexerLexerStaticData->ruleNames;
}

const std::vector<std::string>& CAsyntaxLexer::getChannelNames() const {
  return casyntaxlexerLexerStaticData->channelNames;
}

const std::vector<std::string>& CAsyntaxLexer::getModeNames() const {
  return casyntaxlexerLexerStaticData->modeNames;
}

const dfa::Vocabulary& CAsyntaxLexer::getVocabulary() const {
  return casyntaxlexerLexerStaticData->vocabulary;
}

antlr4::atn::SerializedATNView CAsyntaxLexer::getSerializedATN() const {
  return casyntaxlexerLexerStaticData->serializedATN;
}

const atn::ATN& CAsyntaxLexer::getATN() const {
  return *casyntaxlexerLexerStaticData->atn;
}




void CAsyntaxLexer::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  casyntaxlexerLexerInitialize();
#else
  ::antlr4::internal::call_once(casyntaxlexerLexerOnceFlag, casyntaxlexerLexerInitialize);
#endif
}
