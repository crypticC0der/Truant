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
#include <vector>
#include "grammar/CAsyntaxLexer.h"
#include "grammar/CAsyntaxParser.h"
#include "grammar/CAsyntaxBaseListener.h"

class CAListener : public CAsyntaxBaseListener{
private:
	std::stringstream fragmentShader;
	std::stringstream computeShader;
	std::tuple<float, float, float> hexToRGB(const std::string& hexCode);

public:
	virtual void enterDefinition(CAsyntaxParser::DefinitionContext *ctx) override;
	virtual void exitProg(CAsyntaxParser::ProgContext *ctx) override;

	std::string genBadComputeShader();
	std::string genComputeShader();
	std::string genFragmentShader();

	static std::string valToStr(CAsyntaxParser::ValContext* ctx,bool* randseen);
	static std::string NumToString(CAsyntaxParser::NumberContext* ctx);
	static std::string CompToStr(antlr4::tree::TerminalNode* comp);
	static std::string CondToBool(CAsyntaxParser::CondContext* ctx,bool* randseen);
	static std::string TransToStr(CAsyntaxParser::TransitionContext* ctx,bool* randseen);
	static int stateflagToInt(CAsyntaxParser::StateflagContext* ctx);

	struct LawComp{
		bool operator()(CAsyntaxParser::LawContext* a,CAsyntaxParser::LawContext* b){
			return stateflagToInt(a->stateflag()) > stateflagToInt(b->stateflag());
		}
	};

	void TopLawToShader(CAsyntaxParser::LawContext* ctx);

};

std::tuple<std::string,std::string> navigateTree(std::string caDefinition);
std::tuple<std::string,std::string> readCAFromFile(std::string fname);

#endif // CAPARSE_H_
