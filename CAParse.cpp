#include "CAParse.h"
#include "globals.h"
#include "shader.h"

std::unordered_map<std::string,std::string> CAListener::states;
std::set<int> CAListener::used_nums;

int CAListener::minUnusedNum(){
	int num=0;
	for(auto i : used_nums){
		if(i==num){
			num++;
		}else if(i>num){
			return num;
		}
	}
	return num;
}

void CAListener::grabStateInts(CAsyntaxParser::DefinitionContext *ctx){
	if(ctx->INTEGER()){
		int i = std::stoi(ctx->INTEGER()->getText());
	    auto it = used_nums.find(i);
		if(it!=used_nums.end()){
			throw std::invalid_argument("used same integer for multiple states");
		}else{
			used_nums.insert(i);
			states[ctx->stateflag()->getText()]=ctx->INTEGER()->getText();
		}
	}else if(!(ctx->color())){
		grabStateInts(ctx->definition(0));
		grabStateInts(ctx->definition(1));
	}
}

void CAListener::exitDefinition(CAsyntaxParser::DefinitionContext *ctx){
	if(ctx->color()){
		std::string col;
		if(ctx->color()->HEX()){
			col = ctx->color()->HEX()->getText();
			auto rgb = hexToRGB(col);
			std::stringstream vecbuilder;
			vecbuilder << "vec4(" << std::get<0>(rgb) << "," <<std::get<1>(rgb) << "," <<std::get<2>(rgb) <<",1)";
			col = vecbuilder.str();
		}else{
			CAsyntaxParser::RgbContext* rctx = ctx->color()->rgb();
			std::stringstream vecbuilder;
			vecbuilder << "vec4(" << rctx->number(0)->getText() << "," << rctx->number(1)->getText() << "," << rctx->number(2)->getText() << ",1)";
			col=vecbuilder.str();
		}

		std::string flag = stateToStr(ctx->stateflag());
		fragmentShader << "\t\tcase "<<flag<<": FragColor = "<<col<<";break;\n";
	}
}

std::string CAListener::genComputeShader(){
	return mix(ShaderSet::computeCode(deterministic),computeShader.str());
}

std::tuple<float, float, float> CAListener::hexToRGB(const std::string& hexCode) {
	// Convert hex code to an integer
	std::istringstream iss(hexCode.substr(1));  // Exclude the '#' prefix
	unsigned int intValue;
	iss >> std::hex >> intValue;

	// Extract RGB components
	float red = static_cast<float>((intValue >> 16) & 0xFF) / 255.0f;
	float green = static_cast<float>((intValue >> 8) & 0xFF) / 255.0f;
	float blue = static_cast<float>(intValue & 0xFF) / 255.0f;

	return std::make_tuple(red, green, blue);
}

std::string CAListener::genFragmentShader(){
	return mix(ShaderSet::fragCode(),fragmentShader.str());
}


std::string CAListener::valToStr(CAsyntaxParser::ValContext* ctx,bool *randseen){
	if(ctx->number()){
		return ctx->number()->getText();
	}else if(ctx->neighborhood()){
		std::stringstream nbuilder;
		if(ctx->neighborhood()->getText()=="nm"){
			nbuilder << "moore";
		} if(ctx->neighborhood()->getText()=="nv"){
			nbuilder << "neumann";
		}
		nbuilder << "(" << stateToStr(ctx->state()->stateflag()) << ",pixel_coords)";
		return nbuilder.str();
	} else {
		if(!*randseen){
			*randseen=true;
			return "randy";
		}else{
			return "rand(pixel_coords)";
		}
	}
}

std::string CAListener::NumToString(CAsyntaxParser::NumberContext* ctx){
	if(ctx->INTEGER()){
		return ctx->getText();
	}else{
		return ctx->getText()+"f";
	}
}

std::string CAListener::stateToStr(CAsyntaxParser::StateflagContext* ctx){
	auto found = states.find(ctx->getText());
	if(found == states.end()){
		int n = minUnusedNum();
		used_nums.insert(n);
		states[ctx->getText()] = std::to_string(n);
		return states[ctx->getText()];
	}else{
		return found->second;
	}
}

std::string CAListener::CompToStr(antlr4::tree::TerminalNode* comp){
	if(comp->getText()=="="){
		return "==";
	}else{
		return comp->getText();
	}
}

std::string CAListener::CondToBool(CAsyntaxParser::CondContext* ctx,bool *randseen){
	if(ctx->COMPARISON()){
		return valToStr(ctx->val(0),randseen) + CompToStr(ctx->COMPARISON()) + valToStr(ctx->val(1),randseen);
	}else if(ctx->OP()){
		return CondToBool(ctx->cond(0),randseen) + " " + ctx->OP()->getText() + ctx->OP()->getText() + " " + CondToBool(ctx->cond(1),randseen);
	}else if(ctx->getText().substr(0,1)=="("){
		return "(" + CondToBool(ctx->cond(0),randseen) + ")";
	}else{
		return "!(" + CondToBool(ctx->cond(0),randseen) + ")";
	}
}

std::tuple<std::string,std::string> navigateTree(std::string caDefinition){
	antlr4::ANTLRInputStream input(caDefinition);
	CAsyntaxLexer lexer(&input);
	antlr4::CommonTokenStream tokens(&lexer);

	tokens.fill();
	CAsyntaxParser parser(&tokens);

	CAErrorListener errorListener;

	lexer.removeErrorListeners();
	parser.removeErrorListeners();
	lexer.addErrorListener(&errorListener);
	parser.addErrorListener(&errorListener);

	CAsyntaxParser::ProgContext* tree = parser.prog();
	CAListener listener;
	antlr4::tree::ParseTreeWalker::DEFAULT.walk(&listener, tree);
	return std::make_tuple(listener.genFragmentShader(),listener.genComputeShader());
}

std::tuple<std::string,std::string> readCAFromFile(std::string fname){
	return navigateTree(readFile(fname));
}

std::string CAListener::TransToStr(CAsyntaxParser::TransitionContext* ctx,bool* randseen){
	if(ctx->state()){
		if(ctx->cond()){
			if(ctx->transition()){
				return CondToBool(ctx->cond(),randseen) + " ? " + stateToStr(ctx->state()->stateflag()) + " : " + TransToStr(ctx->transition(),randseen);
			}else{
				return CondToBool(ctx->cond(),randseen) + " ? " + stateToStr(ctx->state()->stateflag()) + " : v";
			}
		}else{
			return stateToStr(ctx->state()->stateflag());
		}
	}else{
		return "(" + TransToStr(ctx->transition(),randseen) + ")";
	}
}

int CAListener::stateflagToInt(CAsyntaxParser::StateflagContext* ctx){
	return std::stoi(stateToStr(ctx));
}

void CAListener::TopLawToShader(CAsyntaxParser::LawContext* ctx){

	std::stack<CAsyntaxParser::LawContext*> laws;
	std::priority_queue<
		CAsyntaxParser::LawContext*,
		std::vector<CAsyntaxParser::LawContext*>,
		LawComp> law_que;
	laws.push(ctx);
	while(!laws.empty()){
		CAsyntaxParser::LawContext* newLaw=laws.top();
		laws.pop();
		if(newLaw->stateflag()){
			law_que.push(newLaw);
		}else{
			laws.push(newLaw->law(0));
			laws.push(newLaw->law(1));
		}
	}

	std::string previousstate=stateToStr(law_que.top()->stateflag());
	computeShader<< "switch(r){\n"
		"\t\tcase " << previousstate <<":\n";
	bool randseen=false;
	bool overallRand=false;
	while(not law_que.empty()){
		CAsyntaxParser::LawContext* Lawleaf=law_que.top();
		law_que.pop();
		if(previousstate!=stateToStr(Lawleaf->stateflag())){
			overallRand|=randseen;
			randseen=false;
			previousstate =stateToStr(Lawleaf->stateflag());
			computeShader<< "\t\t\tbreak;\n\t\tcase " << previousstate << ":\n";
		}
		computeShader<< "\t\t\tv = " << TransToStr(Lawleaf->transition(),&randseen) << ";\n";
	}
	computeShader<< "\t\t\tbreak;\n\t}";
	if(overallRand | randseen){
		deterministic=false;
		computeShader.str("float randy = rand(pixel_coords);\n\t" + computeShader.str());
	}
}

void CAListener::enterProg(CAsyntaxParser::ProgContext *ctx){
	states.clear();
	used_nums.clear();
	fragmentShader.clear();
	computeShader.clear();
	grabStateInts(ctx->definition());
}
void CAListener::exitProg(CAsyntaxParser::ProgContext *ctx){
	TopLawToShader(ctx->law());
}

void CAErrorListener::syntaxError(
	antlr4::Recognizer* recognizer, antlr4::Token* offendingSymbol,
	size_t line, size_t charPositionInLine, const std::string& msg
	, std::exception_ptr e)
{
	std::cerr << "Syntax error at line " << line << ", position " <<
		charPositionInLine << ": " << msg << std::endl;
	throw std::runtime_error("Parsing stopped due to syntax error");
}
