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
	std::tuple<float, float, float> hexToRGB(const std::string& hexCode) {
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

public:
	virtual void enterDefinition(CAsyntaxParser::DefinitionContext *ctx) override{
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

			std::string flag = ctx->stateflag()->getText().substr(1);
			fragmentShader << "\t\tcase "<<flag<<": FragColor = "<<col<<";break;\n";
		}
	}

	std::string genComputeShader(){
		return
		"#version 460 core\n"
		"layout(local_size_x = 30, local_size_y = 30, local_size_z = 1) in;\n"
		"layout(rgba32f, binding = 1) uniform image2D new;\n"
		"layout(rgba32f, binding = 0) uniform image2D previous;\n"
		"uniform float time;\n"
		"uniform vec2 mouse;\n"
		"uniform vec2 resolution;\n"
		"const int SCREEN_WIDTH = 1920;\n"
		"const int SCREEN_HEIGHT = 1080;\n"
		"\n"
		"int calls=0;\n"
		"float rand(vec2 co){\n"
		"	calls+=1;\n"
		"    return fract(sin(float(dot(co + calls,\n"
		"						 dvec2(sqrt(time/10)+7.274,\n"
		"							  78.233) )))\n"
		"				 * (calls+64.236));\n"
		"}\n"
		"\n"
		"float moore(int state,ivec2 coords){\n"
		"    float s=0;\n"
		"    float v=0;\n"
		"    for(int i=-1;i<2;i++){\n"
		"		for(int j=-1;j<2;j++){\n"
		"			if(i!=0 || j !=0){\n"
		"				ivec2 get = ivec2(mod(coords + ivec2(i,j),ivec2(imageSize(previous))));\n"
		"                v=imageLoad(previous,get).r;\n"
		"                if (v==state) s+=1;\n"
		"			}\n"
		"		}\n"
		"    }\n"
		"	return s;\n"
		"}\n"
		"\n"
		"float neumann(int state,ivec2 coords){\n"
		"    float s=0;\n"
		"    float v=0;\n"
		"    for(int i=-1;i<2;i+=2){\n"
		"		ivec2 get = ivec2(mod(coords + ivec2(i,0),ivec2(imageSize(previous))));\n"
		"		v=imageLoad(previous,get).r;\n"
		"		if (v==state) s+=1;\n"
		"		get = ivec2(mod(coords + ivec2(0,i),ivec2(imageSize(previous))));\n"
		"		v=imageLoad(previous,get).r;\n"
		"		if (v==state) s+=1;\n"
		"    }\n"
		"	return s;\n"
		"}\n"
		"\n"
		"void main()\n"
		"{\n"
		"	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);\n"
		"	float r = imageLoad(previous, pixel_coords).r;\n"
		"	float v=r;\n"
			+ computeShader.str() + 
		"\n\timageStore(new, pixel_coords, vec4(v));\n"
		"}\n";
	}

	std::string genFragmentShader(){
		return
		"#version 460 core\n"
		"out vec4 FragColor;\n"
		"uniform sampler2D screen;\n"
		"in vec2 UVs;\n"
		"void main() {\n"
		"	float r = texture(screen, UVs).x;\n"
		"	switch(int(r)){\n"
			+ fragmentShader.str() +
		"		default: FragColor = vec4(0,0,0,1);break;\n"
		"	}\n"
		"}\n";
	}

	std::string valToStr(CAsyntaxParser::ValContext* ctx){
		if(ctx->number()){
			return ctx->number()->getText();
		}else if(ctx->neighborhood()){
			std::stringstream nbuilder;
			if(ctx->neighborhood()->getText()=="nm"){
				nbuilder << "moore";
			} if(ctx->neighborhood()->getText()=="nv"){
				nbuilder << "neumann";
			}
			nbuilder << "(" << (ctx->state()->getText()).substr(1) << ",pixel_coords)";
			return nbuilder.str();
		} else {
			return "rand(pixel_coords)";
		}
	}

	std::string NumToString(CAsyntaxParser::NumberContext* ctx){
		if(ctx->INTEGER()){
			return ctx->getText();
		}else{
			return ctx->getText()+"f";

		}
	}

	std::string CompToStr(antlr4::tree::TerminalNode* comp){
		if(comp->getText()=="="){
			return "==";
		}else{
			return comp->getText();
		}
	}


	std::string CondToBool(CAsyntaxParser::CondContext* ctx){
		if(ctx->COMPARISON()){
			return valToStr(ctx->val(0)) + CompToStr(ctx->COMPARISON()) + valToStr(ctx->val(1));
		}else if(ctx->OP()){
			return CondToBool(ctx->cond(0)) + " " + ctx->OP()->getText() + ctx->OP()->getText() + " " + CondToBool(ctx->cond(1));
		}else if(ctx->getText().substr(0,1)=="("){
			return "(" + CondToBool(ctx->cond(0)) + ")";
		}else{
			return "!(" + CondToBool(ctx->cond(0)) + ")";
		}
	}

	std::string TransToStr(CAsyntaxParser::TransitionContext* ctx){
		if(ctx->state()){
			if(ctx->cond()){
				if(ctx->transition()){
					return CondToBool(ctx->cond()) + " ? " + (ctx->state()->getText()).substr(1) + " : " + TransToStr(ctx->transition());
				}else{
					return CondToBool(ctx->cond()) + " ? " + (ctx->state()->getText()).substr(1) + " : v";
				}
			}else{
				return (ctx->state()->getText()).substr(1);
			}
		}else{
			return "(" + TransToStr(ctx->transition()) + ")";
		}
	}

	static int stateflagToInt(CAsyntaxParser::StateflagContext* ctx){
		return std::stoi(ctx->getText().substr(1));
	}

	struct LawComp{
		bool operator()(CAsyntaxParser::LawContext* a,CAsyntaxParser::LawContext* b){
			return stateflagToInt(a->stateflag()) > stateflagToInt(b->stateflag());
		}
	};

	void TopLawToShader(CAsyntaxParser::LawContext* ctx){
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

		std::string previousstate=law_que.top()->stateflag()->getText().substr(1);
		computeShader<< "\tswitch(int(r)){\n"
			"\t\tcase " << previousstate <<":\n";

		while(not law_que.empty()){
			CAsyntaxParser::LawContext* Lawleaf=law_que.top();
			law_que.pop();
			if(previousstate!=Lawleaf->stateflag()->getText().substr(1)){
				previousstate = Lawleaf->stateflag()->getText().substr(1);
				computeShader<< "\t\t\tbreak;\n\t\tcase " << previousstate << ":\n";
			}
			computeShader<< "\t\t\tv = " << TransToStr(Lawleaf->transition()) << ";\n";
		}
		computeShader<< "\t\t\tbreak;\n\t}";
	}

	virtual void exitProg(CAsyntaxParser::ProgContext *ctx) override{
		TopLawToShader(ctx->law());
	}

};

std::tuple<std::string,std::string> navigateTree(std::string caDefinition){
	antlr4::ANTLRInputStream input(caDefinition);
	CAsyntaxLexer lexer(&input);
	antlr4::CommonTokenStream tokens(&lexer);

	tokens.fill();
	CAsyntaxParser parser(&tokens);
	CAsyntaxParser::ProgContext* tree = parser.prog();
	CAListener listener;
	antlr4::tree::ParseTreeWalker::DEFAULT.walk(&listener, tree);
	return std::make_tuple(listener.genFragmentShader(),listener.genComputeShader());
}

std::tuple<std::string,std::string> readCAFromFile(std::string fname){
	std::string caCode;
	std::ifstream caFile;
	caFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		caFile.open(fname);
		std::stringstream caCodeStream;
		caCodeStream << caFile.rdbuf();
		caFile.close();
		caCode = caCodeStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR" <<std::endl;
	}
	return navigateTree(caCode);
}

#endif // CAPARSE_H_
