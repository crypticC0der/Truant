#ifndef CAPARSE_H_
#define CAPARSE_H_

#include <algorithm>
#include <queue>
#include <stack>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <tuple>
#include <unordered_map>
#include <vector>
#include <set>
#include "grammar/CAsyntaxLexer.h"
#include "grammar/CAsyntaxParser.h"
#include "grammar/CAsyntaxBaseListener.h"

class CAErrorListener : public antlr4::BaseErrorListener {
public:
virtual void syntaxError(
	antlr4::Recognizer* recognizer, antlr4::Token* offendingSymbol,
	size_t line, size_t charPositionInLine, const std::string& msg
	, std::exception_ptr e) override;
};

class CAListener : public CAsyntaxBaseListener{
private:
	std::stringstream fragmentShader;
	std::stringstream computeShader;
	bool deterministic=true;
	static std::unordered_map<std::string,std::string> states;
	std::tuple<float, float, float> hexToRGB(const std::string& hexCode);

	static int minUnusedNum();
	static std::string stateToStr(CAsyntaxParser::StateflagContext* ctx);
	static std::string valToStr(CAsyntaxParser::ValContext* ctx,bool* randseen);
	static std::string NumToString(CAsyntaxParser::NumberContext* ctx);
	static std::string CompToStr(antlr4::tree::TerminalNode* comp);
	static std::string CondToBool(CAsyntaxParser::CondContext* ctx,bool* randseen);
	static std::string TransToStr(CAsyntaxParser::TransitionContext* ctx,bool* randseen);
	static int stateflagToInt(CAsyntaxParser::StateflagContext* ctx);
	void TopLawToShader(CAsyntaxParser::LawContext* ctx);

public:
	static std::set<int> used_nums;

	void grabStateInts(CAsyntaxParser::DefinitionContext *ctx);
	virtual void exitDefinition(CAsyntaxParser::DefinitionContext *ctx) override;
	virtual void exitProg(CAsyntaxParser::ProgContext *ctx) override;
	virtual void enterProg(CAsyntaxParser::ProgContext *ctx) override;

	std::string genBadComputeShader();
	std::string genComputeShader();
	std::string genFragmentShader();

	struct LawComp{
		bool operator()(CAsyntaxParser::LawContext* a,CAsyntaxParser::LawContext* b){
			return stateflagToInt(a->stateflag()) > stateflagToInt(b->stateflag());
		}
	};


};

std::tuple<std::string,std::string> navigateTree(std::string caDefinition);
std::tuple<std::string,std::string> readCAFromFile(std::string fname);

#endif // CAPARSE_H_
