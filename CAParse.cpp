#include "CAParse.h"
#include <string>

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

std::string CAListener::genBadComputeShader(){
	return
	"#version 460 core\n"
	"layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;\n"
	"layout(rgba32f, binding = 1) uniform image2D new;\n"
	"layout(rgba32f, binding = 0) uniform image2D previous;\n"
	"uniform float time;\n"
	"uniform vec2 mouse;\n"
	"uniform vec2 resolution;\n"
	"const int SCREEN_WIDTH = 1920;\n"
	"const int SCREEN_HEIGHT = 1080;\n"
	"shared int sharedData[32][32];\n"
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
	"int ReadFromImage(ivec2 diff){\n"
	"	ivec2 within_group = ivec2(gl_LocalInvocationID.xy) + diff;\n"
	"	return sharedData[within_group.x][within_group.y];\n"
	"}\n"
	"\n"
	"int ReadFromImageHard(ivec2 coords){\n"
	"	return int(imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);\n"
	"}\n"
	"\n"
	"float moore(int state,ivec2 coords){\n"
	"    float s=0;\n"
	"    int v=0;\n"
	"    for(int i=-1;i<2;i++){\n"
	"		for(int j=-1;j<2;j++){\n"
	"			if(i!=0 || j !=0){\n"
	"                v=ReadFromImage(ivec2(i,j));\n"
	"                if (v==state) s+=1;\n"
	"			}\n"
	"		}\n"
	"    }\n"
	"	return s;\n"
	"}\n"
	"\n"
	"float neumann(int state,ivec2 coords){\n"
	"    float s=0;\n"
	"    int v=0;\n"
	"    for(int i=-1;i<2;i+=2){\n"
	"		v=ReadFromImage(ivec2(i,0));\n"
	"		if (v==state) s+=1;\n"
	"		v=ReadFromImage(ivec2(0,i));\n"
	"		if (v==state) s+=1;\n"
	"    }\n"
	"	return s;\n"
	"}\n"
	"\n"
	"void main()\n"
	"{\n"
	"	ivec2 pixel_coords = ivec2((gl_WorkGroupID.xy*30) +\n"
	"								gl_LocalInvocationID.xy)-1;\n"
	"	int r = int(imageLoad(previous, ivec2(mod(pixel_coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);\n"
	"	sharedData[gl_LocalInvocationID.x][gl_LocalInvocationID.y]=r;\n"
	"	\n"
	"	memoryBarrierShared();\n"
	"	barrier();\n"
	"	\n"
	"	if((gl_LocalInvocationID.x == 0 || gl_LocalInvocationID.x == 31 ||\n"
	"		gl_LocalInvocationID.y == 0 || gl_LocalInvocationID.y == 31)){\n"
	"		return;\n"
	"	}\n"
	"	float v=r;\n"
		+ computeShader.str() +
	"\n\timageStore(new, pixel_coords, vec4(v));\n"
	"}\n";
}

std::string CAListener::genComputeShader(){
	return
	"#version 460 core\n"
	"layout(local_size_x = 32, local_size_y = 30, local_size_z = 1) in;\n"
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
	"int ReadFromImage(ivec2 coords){\n"
	"	return int(imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);\n"
	"}\n"
	"\n"
	"float moore(int state,ivec2 coords){\n"
	"    float s=0;\n"
	"    int v=0;\n"
	"    for(int i=-1;i<2;i++){\n"
	"		for(int j=-1;j<2;j++){\n"
	"			if(i!=0 || j !=0){\n"
	"                v=ReadFromImage(coords+ivec2(i,j));\n"
	"                if (v==state) s+=1;\n"
	"			}\n"
	"		}\n"
	"    }\n"
	"	return s;\n"
	"}\n"
	"\n"
	"float neumann(int state,ivec2 coords){\n"
	"    float s=0;\n"
	"    int v=0;\n"
	"    for(int i=-1;i<2;i+=2){\n"
	"		v=ReadFromImage(coords+ivec2(i,0));\n"
	"		if (v==state) s+=1;\n"
	"		v=ReadFromImage(coords+ivec2(0,i));\n"
	"		if (v==state) s+=1;\n"
	"    }\n"
	"	return s;\n"
	"}\n"
	"\n"
	"void main()\n"
	"{\n"
	"	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);\n"
	"	int r = int(imageLoad(previous, pixel_coords).r);\n"
	"	float randy = rand(pixel_coords);\n"
	"	\n"
	"	\n"
	"	float v=r;\n"
		+ computeShader.str() +
	"\n\timageStore(new, pixel_coords, vec4(v));\n"
	"}\n";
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
	return
	"#version 460 core\n"
	"out vec4 FragColor;\n"
	"uniform sampler2D screen;\n"
	"uniform vec3 camera;\n"
	"uniform ivec2 size;\n"
	"in vec2 UVs;\n"
	"void main() {\n"
	"	float r = texture(screen, ((UVs-0.5f)/camera.z + 0.5f) + camera.xy).x;\n"
	"	switch(int(r)){\n"
		+ fragmentShader.str() +
	"		default: FragColor = vec4(0,0,0,1);break;\n"
	"	}\n"
	"}\n";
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
			return "randy";
			*randseen=true;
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
	computeShader<< "\tswitch(r){\n"
		"\t\tcase " << previousstate <<":\n";
	bool randseen=false;
	while(not law_que.empty()){
		CAsyntaxParser::LawContext* Lawleaf=law_que.top();
		law_que.pop();
		if(previousstate!=stateToStr(Lawleaf->stateflag())){
			randseen=false;
			previousstate =stateToStr(Lawleaf->stateflag());
			computeShader<< "\t\t\tbreak;\n\t\tcase " << previousstate << ":\n";
		}
		computeShader<< "\t\t\tv = " << TransToStr(Lawleaf->transition(),&randseen) << ";\n";
	}
	computeShader<< "\t\t\tbreak;\n\t}";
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
