
// Generated from CAsyntax.g4 by ANTLR 4.13.1

#pragma once


#include "antlr4-runtime.h"
#include "CAsyntaxParser.h"


/**
 * This interface defines an abstract listener for a parse tree produced by CAsyntaxParser.
 */
class  CAsyntaxListener : public antlr4::tree::ParseTreeListener {
public:

  virtual void enterProg(CAsyntaxParser::ProgContext *ctx) = 0;
  virtual void exitProg(CAsyntaxParser::ProgContext *ctx) = 0;

  virtual void enterDefinition(CAsyntaxParser::DefinitionContext *ctx) = 0;
  virtual void exitDefinition(CAsyntaxParser::DefinitionContext *ctx) = 0;

  virtual void enterStateflag(CAsyntaxParser::StateflagContext *ctx) = 0;
  virtual void exitStateflag(CAsyntaxParser::StateflagContext *ctx) = 0;

  virtual void enterLaw(CAsyntaxParser::LawContext *ctx) = 0;
  virtual void exitLaw(CAsyntaxParser::LawContext *ctx) = 0;

  virtual void enterTransition(CAsyntaxParser::TransitionContext *ctx) = 0;
  virtual void exitTransition(CAsyntaxParser::TransitionContext *ctx) = 0;

  virtual void enterCond(CAsyntaxParser::CondContext *ctx) = 0;
  virtual void exitCond(CAsyntaxParser::CondContext *ctx) = 0;

  virtual void enterVal(CAsyntaxParser::ValContext *ctx) = 0;
  virtual void exitVal(CAsyntaxParser::ValContext *ctx) = 0;

  virtual void enterNeighborhood(CAsyntaxParser::NeighborhoodContext *ctx) = 0;
  virtual void exitNeighborhood(CAsyntaxParser::NeighborhoodContext *ctx) = 0;

  virtual void enterState(CAsyntaxParser::StateContext *ctx) = 0;
  virtual void exitState(CAsyntaxParser::StateContext *ctx) = 0;

  virtual void enterColor(CAsyntaxParser::ColorContext *ctx) = 0;
  virtual void exitColor(CAsyntaxParser::ColorContext *ctx) = 0;

  virtual void enterRgb(CAsyntaxParser::RgbContext *ctx) = 0;
  virtual void exitRgb(CAsyntaxParser::RgbContext *ctx) = 0;

  virtual void enterNumber(CAsyntaxParser::NumberContext *ctx) = 0;
  virtual void exitNumber(CAsyntaxParser::NumberContext *ctx) = 0;


};

