
// Generated from CAsyntax.g4 by ANTLR 4.13.1


#include "CAsyntaxListener.h"

#include "CAsyntaxParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct CAsyntaxParserStaticData final {
  CAsyntaxParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  CAsyntaxParserStaticData(const CAsyntaxParserStaticData&) = delete;
  CAsyntaxParserStaticData(CAsyntaxParserStaticData&&) = delete;
  CAsyntaxParserStaticData& operator=(const CAsyntaxParserStaticData&) = delete;
  CAsyntaxParserStaticData& operator=(CAsyntaxParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag casyntaxParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
CAsyntaxParserStaticData *casyntaxParserStaticData = nullptr;

void casyntaxParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (casyntaxParserStaticData != nullptr) {
    return;
  }
#else
  assert(casyntaxParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<CAsyntaxParserStaticData>(
    std::vector<std::string>{
      "prog", "definition", "stateflag", "law", "transition", "cond", "val", 
      "neighborhood", "state", "color", "rgb", "number"
    },
    std::vector<std::string>{
      "", "';'", "'let'", "','", "':'", "'->'", "'if'", "'else'", "'('", 
      "')'", "'not'", "'rand'", "'.'", "'nm'", "'nv'", "'rgb('"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "OP", 
      "COMPARISON", "BOOLFLAG", "HEX", "NAME", "INTEGER", "REAL", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,23,132,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,1,0,1,0,1,0,1,0,1,0,1,1,1,1,
  	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3,1,43,8,1,1,1,1,1,1,1,5,
  	1,48,8,1,10,1,12,1,51,9,1,1,2,1,2,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,5,3,
  	63,8,3,10,3,12,3,66,9,3,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,
  	4,1,4,1,4,1,4,3,4,83,8,4,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,
  	3,5,96,8,5,1,5,1,5,1,5,5,5,101,8,5,10,5,12,5,104,9,5,1,6,1,6,1,6,1,6,
  	1,6,1,6,3,6,112,8,6,1,7,1,7,1,8,1,8,1,9,1,9,3,9,120,8,9,1,10,1,10,1,10,
  	1,10,1,10,1,10,1,10,1,10,1,11,1,11,1,11,0,3,2,6,10,12,0,2,4,6,8,10,12,
  	14,16,18,20,22,0,2,1,0,13,14,1,0,21,22,131,0,24,1,0,0,0,2,42,1,0,0,0,
  	4,52,1,0,0,0,6,54,1,0,0,0,8,82,1,0,0,0,10,95,1,0,0,0,12,111,1,0,0,0,14,
  	113,1,0,0,0,16,115,1,0,0,0,18,119,1,0,0,0,20,121,1,0,0,0,22,129,1,0,0,
  	0,24,25,3,2,1,0,25,26,5,1,0,0,26,27,3,6,3,0,27,28,5,1,0,0,28,1,1,0,0,
  	0,29,30,6,1,-1,0,30,31,5,2,0,0,31,32,3,4,2,0,32,33,5,3,0,0,33,34,3,18,
  	9,0,34,43,1,0,0,0,35,36,5,2,0,0,36,37,3,4,2,0,37,38,5,4,0,0,38,39,5,21,
  	0,0,39,40,5,3,0,0,40,41,3,18,9,0,41,43,1,0,0,0,42,29,1,0,0,0,42,35,1,
  	0,0,0,43,49,1,0,0,0,44,45,10,1,0,0,45,46,5,1,0,0,46,48,3,2,1,2,47,44,
  	1,0,0,0,48,51,1,0,0,0,49,47,1,0,0,0,49,50,1,0,0,0,50,3,1,0,0,0,51,49,
  	1,0,0,0,52,53,5,20,0,0,53,5,1,0,0,0,54,55,6,3,-1,0,55,56,3,4,2,0,56,57,
  	5,5,0,0,57,58,3,8,4,0,58,64,1,0,0,0,59,60,10,2,0,0,60,61,5,1,0,0,61,63,
  	3,6,3,3,62,59,1,0,0,0,63,66,1,0,0,0,64,62,1,0,0,0,64,65,1,0,0,0,65,7,
  	1,0,0,0,66,64,1,0,0,0,67,68,3,16,8,0,68,69,5,6,0,0,69,70,3,10,5,0,70,
  	83,1,0,0,0,71,72,3,16,8,0,72,73,5,6,0,0,73,74,3,10,5,0,74,75,5,7,0,0,
  	75,76,3,8,4,0,76,83,1,0,0,0,77,78,5,8,0,0,78,79,3,8,4,0,79,80,5,9,0,0,
  	80,83,1,0,0,0,81,83,3,16,8,0,82,67,1,0,0,0,82,71,1,0,0,0,82,77,1,0,0,
  	0,82,81,1,0,0,0,83,9,1,0,0,0,84,85,6,5,-1,0,85,86,3,12,6,0,86,87,5,17,
  	0,0,87,88,3,12,6,0,88,96,1,0,0,0,89,90,5,10,0,0,90,96,3,10,5,2,91,92,
  	5,8,0,0,92,93,3,10,5,0,93,94,5,9,0,0,94,96,1,0,0,0,95,84,1,0,0,0,95,89,
  	1,0,0,0,95,91,1,0,0,0,96,102,1,0,0,0,97,98,10,3,0,0,98,99,5,16,0,0,99,
  	101,3,10,5,4,100,97,1,0,0,0,101,104,1,0,0,0,102,100,1,0,0,0,102,103,1,
  	0,0,0,103,11,1,0,0,0,104,102,1,0,0,0,105,112,5,11,0,0,106,112,3,22,11,
  	0,107,108,3,14,7,0,108,109,5,12,0,0,109,110,3,16,8,0,110,112,1,0,0,0,
  	111,105,1,0,0,0,111,106,1,0,0,0,111,107,1,0,0,0,112,13,1,0,0,0,113,114,
  	7,0,0,0,114,15,1,0,0,0,115,116,3,4,2,0,116,17,1,0,0,0,117,120,5,19,0,
  	0,118,120,3,20,10,0,119,117,1,0,0,0,119,118,1,0,0,0,120,19,1,0,0,0,121,
  	122,5,15,0,0,122,123,3,22,11,0,123,124,5,3,0,0,124,125,3,22,11,0,125,
  	126,5,3,0,0,126,127,3,22,11,0,127,128,5,9,0,0,128,21,1,0,0,0,129,130,
  	7,1,0,0,130,23,1,0,0,0,8,42,49,64,82,95,102,111,119
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  casyntaxParserStaticData = staticData.release();
}

}

CAsyntaxParser::CAsyntaxParser(TokenStream *input) : CAsyntaxParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

CAsyntaxParser::CAsyntaxParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  CAsyntaxParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *casyntaxParserStaticData->atn, casyntaxParserStaticData->decisionToDFA, casyntaxParserStaticData->sharedContextCache, options);
}

CAsyntaxParser::~CAsyntaxParser() {
  delete _interpreter;
}

const atn::ATN& CAsyntaxParser::getATN() const {
  return *casyntaxParserStaticData->atn;
}

std::string CAsyntaxParser::getGrammarFileName() const {
  return "CAsyntax.g4";
}

const std::vector<std::string>& CAsyntaxParser::getRuleNames() const {
  return casyntaxParserStaticData->ruleNames;
}

const dfa::Vocabulary& CAsyntaxParser::getVocabulary() const {
  return casyntaxParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView CAsyntaxParser::getSerializedATN() const {
  return casyntaxParserStaticData->serializedATN;
}


//----------------- ProgContext ------------------------------------------------------------------

CAsyntaxParser::ProgContext::ProgContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::DefinitionContext* CAsyntaxParser::ProgContext::definition() {
  return getRuleContext<CAsyntaxParser::DefinitionContext>(0);
}

CAsyntaxParser::LawContext* CAsyntaxParser::ProgContext::law() {
  return getRuleContext<CAsyntaxParser::LawContext>(0);
}


size_t CAsyntaxParser::ProgContext::getRuleIndex() const {
  return CAsyntaxParser::RuleProg;
}

void CAsyntaxParser::ProgContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProg(this);
}

void CAsyntaxParser::ProgContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProg(this);
}

CAsyntaxParser::ProgContext* CAsyntaxParser::prog() {
  ProgContext *_localctx = _tracker.createInstance<ProgContext>(_ctx, getState());
  enterRule(_localctx, 0, CAsyntaxParser::RuleProg);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(24);
    definition(0);
    setState(25);
    match(CAsyntaxParser::T__0);
    setState(26);
    law(0);
    setState(27);
    match(CAsyntaxParser::T__0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DefinitionContext ------------------------------------------------------------------

CAsyntaxParser::DefinitionContext::DefinitionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::StateflagContext* CAsyntaxParser::DefinitionContext::stateflag() {
  return getRuleContext<CAsyntaxParser::StateflagContext>(0);
}

CAsyntaxParser::ColorContext* CAsyntaxParser::DefinitionContext::color() {
  return getRuleContext<CAsyntaxParser::ColorContext>(0);
}

tree::TerminalNode* CAsyntaxParser::DefinitionContext::INTEGER() {
  return getToken(CAsyntaxParser::INTEGER, 0);
}

std::vector<CAsyntaxParser::DefinitionContext *> CAsyntaxParser::DefinitionContext::definition() {
  return getRuleContexts<CAsyntaxParser::DefinitionContext>();
}

CAsyntaxParser::DefinitionContext* CAsyntaxParser::DefinitionContext::definition(size_t i) {
  return getRuleContext<CAsyntaxParser::DefinitionContext>(i);
}


size_t CAsyntaxParser::DefinitionContext::getRuleIndex() const {
  return CAsyntaxParser::RuleDefinition;
}

void CAsyntaxParser::DefinitionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDefinition(this);
}

void CAsyntaxParser::DefinitionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDefinition(this);
}


CAsyntaxParser::DefinitionContext* CAsyntaxParser::definition() {
   return definition(0);
}

CAsyntaxParser::DefinitionContext* CAsyntaxParser::definition(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  CAsyntaxParser::DefinitionContext *_localctx = _tracker.createInstance<DefinitionContext>(_ctx, parentState);
  CAsyntaxParser::DefinitionContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 2;
  enterRecursionRule(_localctx, 2, CAsyntaxParser::RuleDefinition, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(42);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx)) {
    case 1: {
      setState(30);
      match(CAsyntaxParser::T__1);
      setState(31);
      stateflag();
      setState(32);
      match(CAsyntaxParser::T__2);
      setState(33);
      color();
      break;
    }

    case 2: {
      setState(35);
      match(CAsyntaxParser::T__1);
      setState(36);
      stateflag();
      setState(37);
      match(CAsyntaxParser::T__3);
      setState(38);
      match(CAsyntaxParser::INTEGER);
      setState(39);
      match(CAsyntaxParser::T__2);
      setState(40);
      color();
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(49);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<DefinitionContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleDefinition);
        setState(44);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(45);
        match(CAsyntaxParser::T__0);
        setState(46);
        definition(2); 
      }
      setState(51);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- StateflagContext ------------------------------------------------------------------

CAsyntaxParser::StateflagContext::StateflagContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* CAsyntaxParser::StateflagContext::NAME() {
  return getToken(CAsyntaxParser::NAME, 0);
}


size_t CAsyntaxParser::StateflagContext::getRuleIndex() const {
  return CAsyntaxParser::RuleStateflag;
}

void CAsyntaxParser::StateflagContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStateflag(this);
}

void CAsyntaxParser::StateflagContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStateflag(this);
}

CAsyntaxParser::StateflagContext* CAsyntaxParser::stateflag() {
  StateflagContext *_localctx = _tracker.createInstance<StateflagContext>(_ctx, getState());
  enterRule(_localctx, 4, CAsyntaxParser::RuleStateflag);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(52);
    match(CAsyntaxParser::NAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LawContext ------------------------------------------------------------------

CAsyntaxParser::LawContext::LawContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::StateflagContext* CAsyntaxParser::LawContext::stateflag() {
  return getRuleContext<CAsyntaxParser::StateflagContext>(0);
}

CAsyntaxParser::TransitionContext* CAsyntaxParser::LawContext::transition() {
  return getRuleContext<CAsyntaxParser::TransitionContext>(0);
}

std::vector<CAsyntaxParser::LawContext *> CAsyntaxParser::LawContext::law() {
  return getRuleContexts<CAsyntaxParser::LawContext>();
}

CAsyntaxParser::LawContext* CAsyntaxParser::LawContext::law(size_t i) {
  return getRuleContext<CAsyntaxParser::LawContext>(i);
}


size_t CAsyntaxParser::LawContext::getRuleIndex() const {
  return CAsyntaxParser::RuleLaw;
}

void CAsyntaxParser::LawContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLaw(this);
}

void CAsyntaxParser::LawContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLaw(this);
}


CAsyntaxParser::LawContext* CAsyntaxParser::law() {
   return law(0);
}

CAsyntaxParser::LawContext* CAsyntaxParser::law(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  CAsyntaxParser::LawContext *_localctx = _tracker.createInstance<LawContext>(_ctx, parentState);
  CAsyntaxParser::LawContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 6;
  enterRecursionRule(_localctx, 6, CAsyntaxParser::RuleLaw, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(55);
    stateflag();
    setState(56);
    match(CAsyntaxParser::T__4);
    setState(57);
    transition();
    _ctx->stop = _input->LT(-1);
    setState(64);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 2, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<LawContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleLaw);
        setState(59);

        if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
        setState(60);
        match(CAsyntaxParser::T__0);
        setState(61);
        law(3); 
      }
      setState(66);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 2, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- TransitionContext ------------------------------------------------------------------

CAsyntaxParser::TransitionContext::TransitionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::StateContext* CAsyntaxParser::TransitionContext::state() {
  return getRuleContext<CAsyntaxParser::StateContext>(0);
}

CAsyntaxParser::CondContext* CAsyntaxParser::TransitionContext::cond() {
  return getRuleContext<CAsyntaxParser::CondContext>(0);
}

CAsyntaxParser::TransitionContext* CAsyntaxParser::TransitionContext::transition() {
  return getRuleContext<CAsyntaxParser::TransitionContext>(0);
}


size_t CAsyntaxParser::TransitionContext::getRuleIndex() const {
  return CAsyntaxParser::RuleTransition;
}

void CAsyntaxParser::TransitionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTransition(this);
}

void CAsyntaxParser::TransitionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTransition(this);
}

CAsyntaxParser::TransitionContext* CAsyntaxParser::transition() {
  TransitionContext *_localctx = _tracker.createInstance<TransitionContext>(_ctx, getState());
  enterRule(_localctx, 8, CAsyntaxParser::RuleTransition);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(82);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(67);
      state();
      setState(68);
      match(CAsyntaxParser::T__5);
      setState(69);
      cond(0);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(71);
      state();
      setState(72);
      match(CAsyntaxParser::T__5);
      setState(73);
      cond(0);
      setState(74);
      match(CAsyntaxParser::T__6);
      setState(75);
      transition();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(77);
      match(CAsyntaxParser::T__7);
      setState(78);
      transition();
      setState(79);
      match(CAsyntaxParser::T__8);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(81);
      state();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CondContext ------------------------------------------------------------------

CAsyntaxParser::CondContext::CondContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<CAsyntaxParser::ValContext *> CAsyntaxParser::CondContext::val() {
  return getRuleContexts<CAsyntaxParser::ValContext>();
}

CAsyntaxParser::ValContext* CAsyntaxParser::CondContext::val(size_t i) {
  return getRuleContext<CAsyntaxParser::ValContext>(i);
}

tree::TerminalNode* CAsyntaxParser::CondContext::COMPARISON() {
  return getToken(CAsyntaxParser::COMPARISON, 0);
}

std::vector<CAsyntaxParser::CondContext *> CAsyntaxParser::CondContext::cond() {
  return getRuleContexts<CAsyntaxParser::CondContext>();
}

CAsyntaxParser::CondContext* CAsyntaxParser::CondContext::cond(size_t i) {
  return getRuleContext<CAsyntaxParser::CondContext>(i);
}

tree::TerminalNode* CAsyntaxParser::CondContext::OP() {
  return getToken(CAsyntaxParser::OP, 0);
}


size_t CAsyntaxParser::CondContext::getRuleIndex() const {
  return CAsyntaxParser::RuleCond;
}

void CAsyntaxParser::CondContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCond(this);
}

void CAsyntaxParser::CondContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCond(this);
}


CAsyntaxParser::CondContext* CAsyntaxParser::cond() {
   return cond(0);
}

CAsyntaxParser::CondContext* CAsyntaxParser::cond(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  CAsyntaxParser::CondContext *_localctx = _tracker.createInstance<CondContext>(_ctx, parentState);
  CAsyntaxParser::CondContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 10;
  enterRecursionRule(_localctx, 10, CAsyntaxParser::RuleCond, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(95);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case CAsyntaxParser::T__10:
      case CAsyntaxParser::T__12:
      case CAsyntaxParser::T__13:
      case CAsyntaxParser::INTEGER:
      case CAsyntaxParser::REAL: {
        setState(85);
        val();
        setState(86);
        match(CAsyntaxParser::COMPARISON);
        setState(87);
        val();
        break;
      }

      case CAsyntaxParser::T__9: {
        setState(89);
        match(CAsyntaxParser::T__9);
        setState(90);
        cond(2);
        break;
      }

      case CAsyntaxParser::T__7: {
        setState(91);
        match(CAsyntaxParser::T__7);
        setState(92);
        cond(0);
        setState(93);
        match(CAsyntaxParser::T__8);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    _ctx->stop = _input->LT(-1);
    setState(102);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<CondContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleCond);
        setState(97);

        if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
        setState(98);
        match(CAsyntaxParser::OP);
        setState(99);
        cond(4); 
      }
      setState(104);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- ValContext ------------------------------------------------------------------

CAsyntaxParser::ValContext::ValContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::NumberContext* CAsyntaxParser::ValContext::number() {
  return getRuleContext<CAsyntaxParser::NumberContext>(0);
}

CAsyntaxParser::NeighborhoodContext* CAsyntaxParser::ValContext::neighborhood() {
  return getRuleContext<CAsyntaxParser::NeighborhoodContext>(0);
}

CAsyntaxParser::StateContext* CAsyntaxParser::ValContext::state() {
  return getRuleContext<CAsyntaxParser::StateContext>(0);
}


size_t CAsyntaxParser::ValContext::getRuleIndex() const {
  return CAsyntaxParser::RuleVal;
}

void CAsyntaxParser::ValContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVal(this);
}

void CAsyntaxParser::ValContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVal(this);
}

CAsyntaxParser::ValContext* CAsyntaxParser::val() {
  ValContext *_localctx = _tracker.createInstance<ValContext>(_ctx, getState());
  enterRule(_localctx, 12, CAsyntaxParser::RuleVal);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(111);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case CAsyntaxParser::T__10: {
        enterOuterAlt(_localctx, 1);
        setState(105);
        match(CAsyntaxParser::T__10);
        break;
      }

      case CAsyntaxParser::INTEGER:
      case CAsyntaxParser::REAL: {
        enterOuterAlt(_localctx, 2);
        setState(106);
        number();
        break;
      }

      case CAsyntaxParser::T__12:
      case CAsyntaxParser::T__13: {
        enterOuterAlt(_localctx, 3);
        setState(107);
        neighborhood();
        setState(108);
        match(CAsyntaxParser::T__11);
        setState(109);
        state();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NeighborhoodContext ------------------------------------------------------------------

CAsyntaxParser::NeighborhoodContext::NeighborhoodContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t CAsyntaxParser::NeighborhoodContext::getRuleIndex() const {
  return CAsyntaxParser::RuleNeighborhood;
}

void CAsyntaxParser::NeighborhoodContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNeighborhood(this);
}

void CAsyntaxParser::NeighborhoodContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNeighborhood(this);
}

CAsyntaxParser::NeighborhoodContext* CAsyntaxParser::neighborhood() {
  NeighborhoodContext *_localctx = _tracker.createInstance<NeighborhoodContext>(_ctx, getState());
  enterRule(_localctx, 14, CAsyntaxParser::RuleNeighborhood);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(113);
    _la = _input->LA(1);
    if (!(_la == CAsyntaxParser::T__12

    || _la == CAsyntaxParser::T__13)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StateContext ------------------------------------------------------------------

CAsyntaxParser::StateContext::StateContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

CAsyntaxParser::StateflagContext* CAsyntaxParser::StateContext::stateflag() {
  return getRuleContext<CAsyntaxParser::StateflagContext>(0);
}


size_t CAsyntaxParser::StateContext::getRuleIndex() const {
  return CAsyntaxParser::RuleState;
}

void CAsyntaxParser::StateContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterState(this);
}

void CAsyntaxParser::StateContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitState(this);
}

CAsyntaxParser::StateContext* CAsyntaxParser::state() {
  StateContext *_localctx = _tracker.createInstance<StateContext>(_ctx, getState());
  enterRule(_localctx, 16, CAsyntaxParser::RuleState);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(115);
    stateflag();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ColorContext ------------------------------------------------------------------

CAsyntaxParser::ColorContext::ColorContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* CAsyntaxParser::ColorContext::HEX() {
  return getToken(CAsyntaxParser::HEX, 0);
}

CAsyntaxParser::RgbContext* CAsyntaxParser::ColorContext::rgb() {
  return getRuleContext<CAsyntaxParser::RgbContext>(0);
}


size_t CAsyntaxParser::ColorContext::getRuleIndex() const {
  return CAsyntaxParser::RuleColor;
}

void CAsyntaxParser::ColorContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterColor(this);
}

void CAsyntaxParser::ColorContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitColor(this);
}

CAsyntaxParser::ColorContext* CAsyntaxParser::color() {
  ColorContext *_localctx = _tracker.createInstance<ColorContext>(_ctx, getState());
  enterRule(_localctx, 18, CAsyntaxParser::RuleColor);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(119);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case CAsyntaxParser::HEX: {
        enterOuterAlt(_localctx, 1);
        setState(117);
        match(CAsyntaxParser::HEX);
        break;
      }

      case CAsyntaxParser::T__14: {
        enterOuterAlt(_localctx, 2);
        setState(118);
        rgb();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- RgbContext ------------------------------------------------------------------

CAsyntaxParser::RgbContext::RgbContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<CAsyntaxParser::NumberContext *> CAsyntaxParser::RgbContext::number() {
  return getRuleContexts<CAsyntaxParser::NumberContext>();
}

CAsyntaxParser::NumberContext* CAsyntaxParser::RgbContext::number(size_t i) {
  return getRuleContext<CAsyntaxParser::NumberContext>(i);
}


size_t CAsyntaxParser::RgbContext::getRuleIndex() const {
  return CAsyntaxParser::RuleRgb;
}

void CAsyntaxParser::RgbContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRgb(this);
}

void CAsyntaxParser::RgbContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRgb(this);
}

CAsyntaxParser::RgbContext* CAsyntaxParser::rgb() {
  RgbContext *_localctx = _tracker.createInstance<RgbContext>(_ctx, getState());
  enterRule(_localctx, 20, CAsyntaxParser::RuleRgb);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(121);
    match(CAsyntaxParser::T__14);
    setState(122);
    number();
    setState(123);
    match(CAsyntaxParser::T__2);
    setState(124);
    number();
    setState(125);
    match(CAsyntaxParser::T__2);
    setState(126);
    number();
    setState(127);
    match(CAsyntaxParser::T__8);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NumberContext ------------------------------------------------------------------

CAsyntaxParser::NumberContext::NumberContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* CAsyntaxParser::NumberContext::INTEGER() {
  return getToken(CAsyntaxParser::INTEGER, 0);
}

tree::TerminalNode* CAsyntaxParser::NumberContext::REAL() {
  return getToken(CAsyntaxParser::REAL, 0);
}


size_t CAsyntaxParser::NumberContext::getRuleIndex() const {
  return CAsyntaxParser::RuleNumber;
}

void CAsyntaxParser::NumberContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNumber(this);
}

void CAsyntaxParser::NumberContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<CAsyntaxListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNumber(this);
}

CAsyntaxParser::NumberContext* CAsyntaxParser::number() {
  NumberContext *_localctx = _tracker.createInstance<NumberContext>(_ctx, getState());
  enterRule(_localctx, 22, CAsyntaxParser::RuleNumber);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(129);
    _la = _input->LA(1);
    if (!(_la == CAsyntaxParser::INTEGER

    || _la == CAsyntaxParser::REAL)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

bool CAsyntaxParser::sempred(RuleContext *context, size_t ruleIndex, size_t predicateIndex) {
  switch (ruleIndex) {
    case 1: return definitionSempred(antlrcpp::downCast<DefinitionContext *>(context), predicateIndex);
    case 3: return lawSempred(antlrcpp::downCast<LawContext *>(context), predicateIndex);
    case 5: return condSempred(antlrcpp::downCast<CondContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool CAsyntaxParser::definitionSempred(DefinitionContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

bool CAsyntaxParser::lawSempred(LawContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 1: return precpred(_ctx, 2);

  default:
    break;
  }
  return true;
}

bool CAsyntaxParser::condSempred(CondContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 2: return precpred(_ctx, 3);

  default:
    break;
  }
  return true;
}

void CAsyntaxParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  casyntaxParserInitialize();
#else
  ::antlr4::internal::call_once(casyntaxParserOnceFlag, casyntaxParserInitialize);
#endif
}
