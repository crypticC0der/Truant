
// Generated from CAsyntax.g4 by ANTLR 4.13.1

#pragma once


#include "antlr4-runtime.h"
#include "CAsyntaxListener.h"


/**
 * This class provides an empty implementation of CAsyntaxListener,
 * which can be extended to create a listener which only needs to handle a subset
 * of the available methods.
 */
class  CAsyntaxBaseListener : public CAsyntaxListener {
public:

  virtual void enterProg(CAsyntaxParser::ProgContext * /*ctx*/) override { }
  virtual void exitProg(CAsyntaxParser::ProgContext * /*ctx*/) override { }

  virtual void enterDefinition(CAsyntaxParser::DefinitionContext * /*ctx*/) override { }
  virtual void exitDefinition(CAsyntaxParser::DefinitionContext * /*ctx*/) override { }

  virtual void enterStateflag(CAsyntaxParser::StateflagContext * /*ctx*/) override { }
  virtual void exitStateflag(CAsyntaxParser::StateflagContext * /*ctx*/) override { }

  virtual void enterLaw(CAsyntaxParser::LawContext * /*ctx*/) override { }
  virtual void exitLaw(CAsyntaxParser::LawContext * /*ctx*/) override { }

  virtual void enterTransition(CAsyntaxParser::TransitionContext * /*ctx*/) override { }
  virtual void exitTransition(CAsyntaxParser::TransitionContext * /*ctx*/) override { }

  virtual void enterCond(CAsyntaxParser::CondContext * /*ctx*/) override { }
  virtual void exitCond(CAsyntaxParser::CondContext * /*ctx*/) override { }

  virtual void enterVal(CAsyntaxParser::ValContext * /*ctx*/) override { }
  virtual void exitVal(CAsyntaxParser::ValContext * /*ctx*/) override { }

  virtual void enterNeighborhood(CAsyntaxParser::NeighborhoodContext * /*ctx*/) override { }
  virtual void exitNeighborhood(CAsyntaxParser::NeighborhoodContext * /*ctx*/) override { }

  virtual void enterState(CAsyntaxParser::StateContext * /*ctx*/) override { }
  virtual void exitState(CAsyntaxParser::StateContext * /*ctx*/) override { }

  virtual void enterColor(CAsyntaxParser::ColorContext * /*ctx*/) override { }
  virtual void exitColor(CAsyntaxParser::ColorContext * /*ctx*/) override { }

  virtual void enterRgb(CAsyntaxParser::RgbContext * /*ctx*/) override { }
  virtual void exitRgb(CAsyntaxParser::RgbContext * /*ctx*/) override { }

  virtual void enterNumber(CAsyntaxParser::NumberContext * /*ctx*/) override { }
  virtual void exitNumber(CAsyntaxParser::NumberContext * /*ctx*/) override { }


  virtual void enterEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void exitEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void visitTerminal(antlr4::tree::TerminalNode * /*node*/) override { }
  virtual void visitErrorNode(antlr4::tree::ErrorNode * /*node*/) override { }

};

