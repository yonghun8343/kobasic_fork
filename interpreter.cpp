#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <map>
#include <vector>
#include <cmath>
#include <stack>
#include <tuple>
#include <limits>
#include <unordered_set>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <windows.h>
#include <cmath>
#include <sstream>


#define MAXLEN 30
#define NUM_FUNCTIONS 32

#define NUMBER 130
#define REM 131

#define BYE 133
#define CALL 134
#define CHANGE 135
#define CLS 136
#define CMD 137
#define DATA 138
#define DEF 139
#define END 140
#define EXIT 141
#define FOR 142
#define TO 143
#define GOSUB 144
#define OF 145
#define INPUT 146
#define THEN 147
#define IF 148
#define GOTO 149
#define LET 150
#define NEXT 151
#define NEW 152
#define ON 153
#define OPTION 154
#define BASE 155
#define POKE 156
#define POP 157
#define PRINT 158
#define USING 159
#define RANDOMIZE 160
#define READ 161
#define RESTORE 162
#define	RETURN 163
#define STOP 164
#define STRING 165
#define SYS 166
#define TIME_STR 167
#define VARLIST 168
#define WAIT 169
#define AND 170
#define OR 171
#define CMP_LE 172
#define CMP_GE 173
#define CMP_NE 174
#define CMP_HASH 175
#define NOT 176
#define FRE 177
#define RND 178
#define TIME 179
#define ABS 180
#define ATN 181
#define CHR 182
#define CLOG 183
#define COS 184
#define EXP 185
#define FIX 186
#define INT 187
#define LCASE 188
#define LEN 189
#define LIN 190
#define STR 191
#define LOG 192
#define PEEK 193
#define SGN 194
#define LEFT 195
#define RIGHT 196
#define STRNG 197
#define MID 198
#define SEG 199
#define SUBSTR 200
#define VARIABLE_NAME 201
#define FUNCTION_NAME 202
#define DOUBLE 203
#define SINGLE 204
#define INTEGER 205
#define BANGREM 206
#define CLEAR 207
#define CLR 208
#define DIM 209
#define GET 210
#define LIST 211
#define STEP 212
#define OPEN 213
#define CLOSE 214
#define STATUS 215
#define PRINT_FILE 216
#define INPUT_FILE 217
#define GET_FILE 218
#define PUT_FILE 219
#define RUN 220
#define SIN 221
#define TAN 222
#define UCASE 223
#define SQR 224
#define CONVERT 225
#define FRAC 226
#define CINT 227
#define CSNG 228
#define CDBL 229
#define ASC 230
#define DEFDBL 231
#define VAL 232
#define XOR 233
#define SPC 234
#define TAB 235
#define POS 236
#define USR 237
#define DEFSTR 238
#define DEFINT 239
#define DEFSNG 240
#define FUN 241
#define UMINUS 242
#define VAR 243
#define CLO 244
#define CMP_EQ 245
#define ARR 246
#define CONT 247
#define UPLUS 248
#define EXTENSION ".kob"

using namespace std;

struct _node;

const string functionNames[NUM_FUNCTIONS] = {
    "FRE", "RND", "TIME", "TIME_STR", "ABS", "ATN", "CHR", "CLOG", "COS", "EXP", "FIX", "INT",
    "LCASE", "LEN", "LIN", "STR", "LOG", "PEEK", "SGN", "SIN", "SPC", "SQR", "TAB", "VAL",
    "UCASE", "USR", "LEFT", "RIGHT", "STRNG", "MID", "SEG", "SUBSTR"
};

struct _AttrVal {
    int tag;
    union {
        int ival;
        char* sval;
        struct _node* pval;
    };
    std::vector<_AttrVal>* arr;
};

using AttrVal = struct _AttrVal;

struct _node {
	int nID;
	AttrVal val;
	struct _node *son;
    struct _node *bro;
	int getLineNumber();
};

using Node = struct _node;

map<string, AttrVal> tab;
int getToken();
void printToken(int);
FILE* fp;
void match(int);
Node* Prog();
Node* Line();
Node* Stmts();
Node* Stmt();
Node* Expr();
Node* Expr0();
Node* Expr1();
Node* Expr2();
Node* Expr3();
Node* Expr4();
Node* Func();
Node* Factor();
Node* UserFunc();
Node* Var();
Node* PrintList();
void PrintSep();
Node* ExprList();
void SliceList();
Node* VarList();
void NumList();
int lookahead;
Node* traverse(Node* node);
AttrVal attrVal;
Node* newNode(int);
void printTree(Node*, int);
void append(Node*, Node*);
void printEnv();
map<string, AttrVal> funList;
AttrVal mkInt(int);
AttrVal mkStr(char*);
AttrVal mkClo(Node*);
AttrVal mkVar(char*);
AttrVal mkFun(char*);
bool isFN(char*);
string getFunctionName(int);
void setFunList();
void printFunList();
map<string, AttrVal> merge(map<string, AttrVal>, map<string, AttrVal>);
void addToEnv(Node*);
void exec(Node*);
AttrVal evaluateExpression(Node* node);
//AttrVal getValueOf(Node*);
bool isComparisonOperator(char);
int dataQueueIndex;
stack<tuple<long int, int, int>> forStack;
stack<long int> gosubStack;
map<int, Node*> linedStmt;
map<Node*, int> Stmtedline;
map<string, Node*> forTab;
stack<Node*> callStack;
int getIndex(Node*);
bool isAllDigits(const string&);
bool continueExecution = true;
bool isBuiltinFunction(string);
AttrVal getBuiltinFunctionResult(string fname, Node* arg);
bool ishangul(char);
const char* toUtf8(const char*);
pair<Node*, Node*> stopPos;
class CommandExecutorFactory;
std::vector<AttrVal> dataQueue;
bool hasKobExtension(const std::string& filename);
void runFile(const char* filename);
void runREPL();
bool isNumberLine(const std::string& line, int& number);
Node* nextTarget = nullptr;
Node* jumpTarget = nullptr;
std::string tokenToString(int token);

bool hasValidExtension(const std::string& filename) {
    std::string ext = filename.substr(filename.find_last_of('.'));
    return ext == EXTENSION;
}

void linkNodes() {
	for (auto it = linedStmt.begin(); it != linedStmt.end(); ++it) {
		Node* currentNode = it->second;
		auto next_it = std::next(it);
        if (next_it != linedStmt.end()) {
            Node* nextNode = next_it->second;
            currentNode->bro = nextNode;
        } else currentNode->bro = nullptr;
    }
}

Node* getFirstNode() {
	return linedStmt.begin()->second;
}

int Node::getLineNumber() {
	return Stmtedline[this];
}

void runFile(const char* filename) {
    if (!hasValidExtension(filename)) {
        std::cerr << "오류: " << EXTENSION << " 확장자만 허용됩니다.\n";
        exit(1);
    }

    fp = fopen(filename, "r");
    if (!fp) {
        std::cerr << "파일을 열 수 없습니다: " << filename << "\n";
        exit(1);
    }

    lookahead = getToken();
    Node* root = Prog();
    append(root, newNode(END));
    
    try {
        exec(root);  
    } catch (const std::exception& e) {
        std::cerr << "예외 발생: " << e.what() << "\n";
    } catch (...) {
        std::cerr << "알 수 없는 예외 발생\n";
    }

    fclose(fp);
}

bool isNumberLine(const std::string& line, int& number) {
    std::istringstream ss(line);
    ss >> number;
    return !ss.fail();
}

std::map<int, std::string> programLines;
void runREPL() {
    while (true) {
        std::string line;
        
        if (!std::getline(std::cin, line)) break;
        
        if (line.empty()) continue;
        
        if (line == "LIST" || line == "list" || line == "목록") {
		    if (programLines.empty()) {
	
		    } else {
		        for (auto it = programLines.begin(); it != programLines.end(); ++it) {
				    int lineNumber = it->first;
				    std::string code = it->second;
				
				    std::cout << code << "\n";
				}
		    }
		    continue;
		}
		
		if (line == "RUN" || line == "run" || line == "실행") {
            tab.clear();
            dataQueue.clear();
            dataQueueIndex = 0;
	        forTab.clear();
	        callStack = std::stack<Node*>();
	        linedStmt.clear();
	        Stmtedline.clear();
		    if (programLines.empty()) {
		        continue;
		    }
		
		    FILE* runFile = fopen("run_buffer.kob", "w+");
		    if (!runFile) {
		        std::cerr << "실행 파일 생성 실패\n";
		        continue;
		    }
		
		    for (auto it = programLines.begin(); it != programLines.end(); ++it) {
		        fputs(it->second.c_str(), runFile);
		        fputc('\n', runFile);
		    }
		
		    rewind(runFile);
		    fp = runFile;
		    lookahead = getToken();
		
		    try {
                Node* prog = Prog();
		        exec(prog);
		    } catch (const std::exception& e) {
		        std::cerr << "실행 중 오류: " << e.what() << "\n";
		    } catch (...) {
		        std::cerr << "알 수 없는 오류 발생\n";
		    }
		
		    fclose(runFile);
		    continue;
		}
        
        int lineNumber;
        if (isNumberLine(line, lineNumber)) {
        	programLines[lineNumber] = line;
            FILE* replIn = fopen("repl_input.kob", "w+");
            if (!replIn) {
                std::cerr << "임시 파일 생성 실패\n";
                continue;
            }

            fputs(line.c_str(), replIn);
            rewind(replIn);
            fp = replIn;
            fclose(replIn);
            continue;
        }

        FILE* replIn = fopen("repl_input.kob", "w+");
        if (!replIn) {
            std::cerr << "임시 파일 생성 실패\n";
            continue;
        }

        fputs(line.c_str(), replIn);
        rewind(replIn);
        fp = replIn;
        lookahead = getToken();
	
        try {
            exec(Prog());
        } catch (const std::exception& e) {
            std::cerr << "오류 발생: " << e.what() << "\n";
 
        } catch (...) {
            std::cerr << "알 수 없는 오류 발생\n";
            
        }
        fclose(replIn);
    }
}

int main(int argc, char *argv[]) {
	if (argc > 1) {
		runFile(argv[1]);
	} else {
		runREPL();
	}
	return 0;
}

int getToken() {
	char c;
	char buffer[MAXLEN];

	if (lookahead == REM) {
	    while (c = fgetc(fp)) {
	        if (c == '\n' || c == EOF) {
	            break;
	        }
	    }
    }

	int i = 0;
	while (c = fgetc(fp)) {

		if (c == '\n') return '\n';
		if (isspace(c)) continue;

		if (isComparisonOperator(c)) {
			buffer[i++] = c;
			while (c = fgetc(fp)) {
				if (isComparisonOperator(c)) {
					buffer[i++] = c;
				}
				else {
					ungetc(c, fp);
					buffer[i] = '\0';
					break;
				}
			}
			if (i == 1) {
				return buffer[0];
			}
			else if (i == 2) {
				if (!strcmp(buffer, ">=")) return CMP_GE;
				else if (!strcmp(buffer, "<=")) return CMP_LE;
				else if (!strcmp(buffer, "<>") || !strcmp(buffer, "><")) return CMP_NE;
			}
			else return -1;
		}

		if (isdigit(c)) {
			buffer[i++] = c;
			while (c = fgetc(fp)) {
				if (isdigit(c)) {
					buffer[i++] = c;
				}
				else {
					ungetc(c, fp);
					buffer[i] = '\0';
					break;
				}
			}
			attrVal = mkInt(atoi(buffer));
			return NUMBER;
		}

		if (c == '"') {
			while (c = fgetc(fp)) {
				if (c != '"') {
					buffer[i++] = c;
					if (i >= sizeof(buffer) - 1) {
		                throw std::runtime_error("문자열이 너무 깁니다");
		            }
				}
				else {
					buffer[i] = '\0';
					break;
				}
				if (c == EOF || c == '\n') {
		            throw std::runtime_error("문자열 리터럴이 닫히지 않았습니다");
		        }
			}
			attrVal = mkStr(buffer);
			return STRING;
		}

        if (c == '.' || c == '&' || c == '|') {
            buffer[i++] = c;
            c = fgetc(fp);
            if (c == '.' || c == '&' || c == '|') {
                buffer[i++] = c;
                buffer[i++] = '\0';
                if (!strcmp(buffer, "..")) return TO;
                else if (!strcmp(buffer, "&&")) return AND;
                else if (!strcmp(buffer, "||")) return OR;
            }
            else {
                char bitwiseOperator = buffer[i - 1];
                ungetc(c, fp);
                buffer[i] = '\0'; 
                return bitwiseOperator;
            }
        }

		if (isalpha(c) || ishangul(c)) {
			buffer[i++] = c;
			while (c = fgetc(fp)) {
				if (isalpha(c) || c == '_' || isdigit(c) || ishangul(c) || c == '$') {
					buffer[i++] = c;
				}
				else {
					ungetc(c, fp);
					buffer[i] = '\0';
					for(char* c = buffer; *c = toupper(*c); c++);
					if (!strcmp(buffer, "REM") || !strcmp(buffer, toUtf8("주석"))) return REM;
					else if (!strcmp(buffer, "DEF") || !strcmp(buffer, toUtf8("함수"))) return DEF;
					else if (!strcmp(buffer, "BYE")) return BYE;
					else if (!strcmp(buffer, "CONT") || !strcmp(buffer, toUtf8("재개"))) return CONT;
					else if (!strcmp(buffer, "CMD")) return CMD;
					else if (!strcmp(buffer, "CALL")) return CALL;
					else if (!strcmp(buffer, "CHANGE")) return CHANGE;
					else if (!strcmp(buffer, "CLS")) return CLS;
					else if (!strcmp(buffer, "DATA")|| !strcmp(buffer, toUtf8("자료"))) return DATA;
					else if (!strcmp(buffer, "END")|| !strcmp(buffer, toUtf8("끝"))) return END;
					else if (!strcmp(buffer, "EXIT")) return EXIT;
					else if (!strcmp(buffer, "FOR") || !strcmp(buffer, toUtf8("반복"))) return FOR;
					else if (!strcmp(buffer, "TO") || !strcmp(buffer, "..")) return TO;
					else if (!strcmp(buffer, "GOSUB") || !strcmp(buffer, toUtf8("순회"))) return GOSUB;
					else if (!strcmp(buffer, "OF")) return OF;
					else if (!strcmp(buffer, "INPUT") || !strcmp(buffer, toUtf8("입력"))) return INPUT;
					else if (!strcmp(buffer, "THEN") || !strcmp(buffer, toUtf8("참이면"))) return THEN;
					else if (!strcmp(buffer, "IF") || !strcmp(buffer, toUtf8("조건"))) return IF;
					else if (!strcmp(buffer, "GOTO") || !strcmp(buffer, toUtf8("분기"))) return GOTO;
					else if (!strcmp(buffer, "LET") || !strcmp(buffer, toUtf8("변수"))) return LET;
					else if (!strcmp(buffer, "NEXT") || !strcmp(buffer, toUtf8("다음"))) return NEXT;
					else if (!strcmp(buffer, "NEW")|| !strcmp(buffer, toUtf8("초기화"))) return NEW;
					else if (!strcmp(buffer, "ON")|| !strcmp(buffer, toUtf8("검사"))) return ON;
					else if (!strcmp(buffer, "OPTION")) return OPTION;
					else if (!strcmp(buffer, "BASE")) return BASE;
					else if (!strcmp(buffer, "POKE")) return POKE;
					else if (!strcmp(buffer, "POP")) return POP;
					else if (!strcmp(buffer, "PRINT") || !strcmp(buffer, toUtf8("출력"))) return PRINT;
					else if (!strcmp(buffer, "USING")) return USING;
					else if (!strcmp(buffer, "RANDOMIZE")) return RANDOMIZE;
					else if (!strcmp(buffer, "READ")|| !strcmp(buffer, toUtf8("읽기"))) return READ;
					else if (!strcmp(buffer, "RESTORE")|| !strcmp(buffer, toUtf8("첫자료"))) return RESTORE;
					else if (!strcmp(buffer, "RETURN")|| !strcmp(buffer, toUtf8("복귀"))) return RETURN;
					else if (!strcmp(buffer, "STOP")|| !strcmp(buffer, toUtf8("중지"))) return STOP;
					else if (!strcmp(buffer, "STRING")) return STRING;
					else if (!strcmp(buffer, "SYS")) return SYS;
					else if (!strcmp(buffer, "TIME_STR")) return TIME_STR;
					else if (!strcmp(buffer, "VARLIST")) return VARLIST;
					else if (!strcmp(buffer, "WAIT")) return WAIT;
					else if (!strcmp(buffer, "AND")) return AND;
					else if (!strcmp(buffer, "OR")) return OR;
					else if (!strcmp(buffer, "CMP_HASH")) return CMP_HASH;
					else if (!strcmp(buffer, "NOT")) return NOT;
					else if (!strcmp(buffer, "FRE")) return FRE;
					else if (!strcmp(buffer, "RND")) return RND;
					else if (!strcmp(buffer, "TIME")) return TIME;
					else if (!strcmp(buffer, "ABS")) return ABS;
					else if (!strcmp(buffer, "ATN")) return ATN;
					else if (!strcmp(buffer, "CHR")) return CHR;
					else if (!strcmp(buffer, "CLOG")) return CLOG;
					else if (!strcmp(buffer, "COS")) return COS;
					else if (!strcmp(buffer, "EXP")) return EXP;
					else if (!strcmp(buffer, "FIX")) return FIX;
					else if (!strcmp(buffer, "INT")) return INT;
					else if (!strcmp(buffer, "LCASE")) return LCASE;
					else if (!strcmp(buffer, "LEN")) return LEN;
					else if (!strcmp(buffer, "LIN")) return LIN;
					else if (!strcmp(buffer, "STR")) return STR;
					else if (!strcmp(buffer, "LOG")) return LOG;
					else if (!strcmp(buffer, "PEEK")) return PEEK;
					else if (!strcmp(buffer, "SGN")) return SGN;
					else if (!strcmp(buffer, "LEFT")) return LEFT;
					else if (!strcmp(buffer, "RIGHT")) return RIGHT;
					else if (!strcmp(buffer, "STRNG")) return STRNG;
					else if (!strcmp(buffer, "MID")|| !strcmp(buffer, toUtf8("중간"))) return MID;
					else if (!strcmp(buffer, "SEG")) return SEG;
					else if (!strcmp(buffer, "SUBSTR")) return SUBSTR;
					else if (!strcmp(buffer, "DOUBLE")) return DOUBLE;
					else if (!strcmp(buffer, "SINGLE")) return SINGLE;
					else if (!strcmp(buffer, "INTEGER")) return INTEGER;
					else if (!strcmp(buffer, "BANGREM")) return BANGREM;
					else if (!strcmp(buffer, "CLEAR")) return CLEAR;
					else if (!strcmp(buffer, "CLR")) return CLR;
					else if (!strcmp(buffer, "DIM")|| !strcmp(buffer, toUtf8("배열"))) return DIM;
					else if (!strcmp(buffer, "GET")) return GET;
					else if (!strcmp(buffer, "LIST")) return LIST;
					else if (!strcmp(buffer, "STEP")|| !strcmp(buffer, toUtf8("폭"))) return STEP;
					else if (!strcmp(buffer, "OPEN")) return OPEN;
					else if (!strcmp(buffer, "CLOSE")) return CLOSE;
					else if (!strcmp(buffer, "STATUS")) return STATUS;
					else if (!strcmp(buffer, "PRINT_FILE")) return PRINT_FILE;
					else if (!strcmp(buffer, "INPUT_FILE")) return INPUT_FILE;
					else if (!strcmp(buffer, "GET_FILE")) return GET_FILE;
					else if (!strcmp(buffer, "PUT_FILE")) return PUT_FILE;
					else if (!strcmp(buffer, "RUN")) return RUN;
					else if (!strcmp(buffer, "SIN")) return SIN;
					else if (!strcmp(buffer, "TAN")) return TAN;
					else if (!strcmp(buffer, "SQR")) return SQR;
					else if (!strcmp(buffer, "INT")) return INT;
					else if (!strcmp(buffer, "FRAC")) return FRAC;
					else if (!strcmp(buffer, "CINT")) return CINT;
					else if (!strcmp(buffer, "CSNG")) return CSNG;
					else if (!strcmp(buffer, "CDBL")) return CDBL;
					else if (!strcmp(buffer, "ASC")) return ASC;
					else if (!strcmp(buffer, "VAL")) return VAL;
					else if (!strcmp(buffer, "XOR")) return XOR;
					else if (!strcmp(buffer, "SPC")) return SPC;
					else if (!strcmp(buffer, "TAB")) return TAB;
					else if (!strcmp(buffer, "POS")) return POS;
					else if (!strcmp(buffer, "USR")) return USR;
					else if (!strcmp(buffer, "DEFSTR")) return DEFSTR;
					else if (!strcmp(buffer, "DEFINT")) return DEFINT;
					else if (!strcmp(buffer, "DEFSNG")) return DEFSNG;
					else if (!strcmp(buffer, "DEFDBL")) return DEFDBL;
					else if (!strcmp(buffer, "CONVERT")) return CONVERT;
					else if (!strcmp(buffer, "UCASE")) return UCASE;
					attrVal.sval = (char*)malloc(strlen(buffer) + 1);
					strcpy(attrVal.sval, buffer);
					if (isFN(buffer)) {
						return FUNCTION_NAME;
					}
					else {
						return VARIABLE_NAME;
					}
				}
			}
		}
		
		if (c == '!') {
			return NOT;
		}
		else if (c == '?') return PRINT;
		return c;
	}
	return -1;
}



void printToken(int token) {
	if (token == STRING) {
	    cerr << "STRING(" << attrVal.sval << ")";
	}
	else if (token == CONT) {
		cerr << "CONT";
	}
	else if (token == NUMBER) {
		cerr << "NUM(" << attrVal.ival << ")";
	}
	else if (token == REM) {
		cerr << "REM";
	}
	else if (token == BYE) {
		cerr << "BYE";
	}
	else if (token == CMD) {
		cerr << "CMD";
	}
	else if (token == CALL) {
		cerr << "CALL";
	}
	else if (token == CHANGE) {
		cerr << "CHANGE";
	}
	else if (token == CLS) {
		cerr << "CLS";
	}
	else if (token == DATA) {
		cerr << "DATA";
	}
	else if (token == END) {
		cerr << "END";
	}
	else if (token == DEF) {
		cerr << "DEF";
	}
	else if (token == EXIT) {
		cerr << "EXIT";
	}
	else if (token == CALL) {
		cerr << "CALL";
	}
	else if (token == FOR) {
		cerr << "FOR";
	}
	else if (token == TO) {
		cerr << "TO";
	}
	else if (token == GOSUB) {
		cerr << "GOSUB";
	}
	else if (token == OF) {
	    cerr << "OF";
	}
	else if (token == INPUT) {
	    cerr << "INPUT";
	}
	else if (token == THEN) {
	    cerr << "THEN";
	}
	else if (token == IF) {
	    cerr << "IF";
	}
	else if (token == GOTO) {
	    cerr << "GOTO";
	}
	else if (token == LET) {
	    cerr << "LET";
	}
	else if (token == NEXT) {
	    cerr << "NEXT";
	}
	else if (token == NEW) {
	    cerr << "NEW";
	}
	else if (token == ON) {
	    cerr << "ON";
	}
	else if (token == OPTION) {
	    cerr << "OPTION";
	}
	else if (token == BASE) {
	    cerr << "BASE";
	}
	else if (token == POKE) {
	    cerr << "POKE";
	}
	else if (token == POP) {
	    cerr << "POP";
	}
	else if (token == PRINT) {
	    cerr << "PRINT";
	}
	else if (token == USING) {
	    cerr << "USING";
	}
	else if (token == RANDOMIZE) {
	    cerr << "RANDOMIZE";
	}
	else if (token == READ) {
	    cerr << "READ";
	}
	else if (token == RESTORE) {
	    cerr << "RESTORE";
	}
	else if (token == RETURN) {
	    cerr << "RETURN";
	}
	else if (token == STOP) {
	    cerr << "STOP";
	}
	else if (token == SYS) {
	    cerr << "SYS";
	}
	else if (token == TIME_STR) {
	    cerr << "TIME_STR";
	}
	else if (token == VARLIST) {
	    cerr << "VARLIST";
	}
	else if (token == WAIT) {
	    cerr << "WAIT";
	}
	else if (token == AND) {
	    cerr << "AND";
	}
	else if (token == OR) {
	    cerr << "OR";
	}
	else if (token == CMP_LE) {
	    cerr << "CMP_LE";
	}
	else if (token == CMP_GE) {
	    cerr << "CMP_GE";
	}
	else if (token == CMP_NE) {
	    cerr << "CMP_NE";
	}
	else if (token == CMP_HASH) {
	    cerr << "CMP_HASH";
	}
	else if (token == NOT) {
	    cerr << "NOT";
	}
	else if (token == FRE) {
	    cerr << "FRE";
	}
	else if (token == RND) {
	    cerr << "RND";
	}
	else if (token == TIME) {
	    cerr << "TIME";
	}
	else if (token == ABS) {
	    cerr << "ABS";
	}
	else if (token == ATN) {
	    cerr << "ATN";
	}
	else if (token == CHR) {
	    cerr << "CHR";
	}
	else if (token == CLOG) {
	    cerr << "CLOG";
	}
	else if (token == COS) {
	    cerr << "COS";
	}
	else if (token == EXP) {
	    cerr << "EXP";
	}
	else if (token == FIX) {
	    cerr << "FIX";
	}
	else if (token == INT) {
	    cerr << "INT";
	}
	else if (token == LCASE) {
	    cerr << "LCASE";
	}
	else if (token == LEN) {
	    cerr << "LEN";
	}
	else if (token == LIN) {
	    cerr << "LIN";
	}
	else if (token == STR) {
	    cerr << "STR";
	}
	else if (token == LOG) {
	    cerr << "LOG";
	}
	else if (token == PEEK) {
	    cerr << "PEEK";
	}
	else if (token == SGN) {
	    cerr << "SGN";
	}
	else if (token == LEFT) {
	    cerr << "LEFT";
	}
	else if (token == RIGHT) {
	    cerr << "RIGHT";
	}
	else if (token == STRNG) {
	    cerr << "STRNG";
	}
	else if (token == MID) {
	    cerr << "MID";
	}
	else if (token == SEG) {
	    cerr << "SEG";
	}
	else if (token == SUBSTR) {
	    cerr << "SUBSTR";
	}
	else if (token == VARIABLE_NAME) {
	    cerr << "VARIABLE_NAME";
	}
	else if (token == DOUBLE) {
	    cerr << "DOUBLE";
	}
	else if (token == SINGLE) {
	    cerr << "SINGLE";
	}
	else if (token == INTEGER) {
	    cerr << "INTEGER";
	}
	else if (token == BANGREM) {
	    cerr << "BANGREM";
	}
	else if (token == CLEAR) {
	    cerr << "CLEAR";
	}
	else if (token == CLR) {
	    cerr << "CLR";
	}
	else if (token == DIM) {
	    cerr << "DIM";
	}
	else if (token == GET) {
	    cerr << "GET";
	}
	else if (token == LIST) {
	    cerr << "LIST";
	}
	else if (token == STEP) {
	    cerr << "STEP";
	}
	else if (token == OPEN) {
	    cerr << "OPEN";
	}
	else if (token == CLOSE) {
	    cerr << "CLOSE";
	}
	else if (token == STATUS) {
	    cerr << "STATUS";
	}
	else if (token == PRINT_FILE) {
	    cerr << "PRINT_FILE";
	}
	else if (token == INPUT_FILE) {
	    cerr << "INPUT_FILE";
	}
	else if (token == GET_FILE) {
	    cerr << "GET_FILE";
	}
	else if (token == PUT_FILE) {
	    cerr << "PUT_FILE";
	}
	else if (token == RUN) {
	    cerr << "RUN";
	}
	else if (token == SIN) {
	    cerr << "SIN";
	}
	else if (token == TAN) {
	    cerr << "TAN";
	}
	else if (token == SQR) {
	    cerr << "SQR";
	}
	else if (token == INT) {
	    cerr << "INT";
	}
	else if (token == FRAC) {
	    cerr << "FRAC";
	}
	else if (token == CINT) {
	    cerr << "CINT";
	}
	else if (token == CSNG) {
	    cerr << "CSNG";
	}
	else if (token == CDBL) {
	    cerr << "CDBL";
	}
	else if (token == ASC) {
	    cerr << "ASC";
	}
	else if (token == VAL) {
	    cerr << "VAL";
	}
	else if (token == XOR) {
	    cerr << "XOR";
	}
	else if (token == SPC) {
	    cerr << "SPC";
	}
	else if (token == TAB) {
	    cerr << "TAB";
	}
	else if (token == POS) {
	    cerr << "POS";
	}
	else if (token == USR) {
	    cerr << "USR";
	}
	else if (token == DEFSTR) {
	    cerr << "DEFSTR";
	}
	else if (token == DEFINT) {
	    cerr << "DEFINT";
	}
	else if (token == DEFSNG) {
	    cerr << "DEFSNG";
	}
	else if (token == DEFDBL) {
	    cerr << "DEFDBL";
	}
	else if (token == CONVERT) {
	    cerr << "CONVERT";
	}
	else if (token == UCASE) {
	    cerr << "UCASE";
	}
	else if (token == CMP_EQ) {
		cerr << "CMP_EQ";
	}
	else if (token == FUN) {
	    cerr << "FUN(" << attrVal.sval << ")";
	}
	else if (token == UMINUS) {
		cerr << "UMINUS";
	}
	else if (token == VAR) {
		cerr << "VAR(" << attrVal.sval << ")";
	}
	else if (token == '\n') {
		cerr << "newline";
	}
	else cerr << static_cast<char>(token);
}

void match(int expected) {
    if (lookahead == expected) {
        lookahead = getToken();
    }
    else {
    	cerr << "구문 오류: 필요한 토큰은 ";
		printToken(expected);
		cerr << "이지만, 현재 토큰은 ";
		printToken(lookahead);
		cerr << "입니다.\n";
    	//throw std::runtime_error(ss.str());
    	exit(1);
    }
}

Node* Prog() {
	Node* lines = newNode(0);
	setFunList();
	// tab = merge(tab, funList);
    while (lookahead != -1) {
    
    	Node* line = Line();
    	append(lines, line);
    	/*
    	if (line->nID == END) {
    		return lines;
		}
		*/
		
        while (lookahead == '\n')
        	match('\n');
    }
    // printTree(lines, 0);

    // append(lines, newNode(END));

    return lines;
}

Node* Line() {
	Node* node;
	while (lookahead == '\n') {
		match('\n');
	}
	int lineNumber;
    if (lookahead == NUMBER) {
    	lineNumber = attrVal.ival;
        match(NUMBER);
    	node = Stmts();
    	linedStmt[lineNumber] = node;
    	Stmtedline[node] = lineNumber;
    }

    else {
		node = Stmts();
	}
    return node;
}

Node* Stmts() {
	Node* node;
    node = Stmt();
    
    if (lookahead == ':') {
        match(':');
        append(node, Stmts());
    }
    return node;
}

Node* Stmt() {
	Node* node = newNode(lookahead);
    if (lookahead == REM) {
        match(REM);
    } else if (lookahead == LIST) {
        match(LIST);
    }else if (lookahead == NEW) {
        match(NEW);
    } else if (lookahead == BYE) {
        match(BYE);
    } else if (lookahead == CLS) {
        match(CLS);
	} else if (lookahead == CMD) {
        match(CMD);
    } else if (lookahead == POP) {
        match(POP);
    } else if (lookahead == CALL) {
        match(CALL);
        node->son = Expr();
    } else if (lookahead == CHANGE) {
        match(CHANGE);
        node->son = Var();
		match(TO);
        append(node->son, Var());
    } else if (lookahead == DATA) {
        match(DATA);
        node->son = ExprList();
    } else if (lookahead == DEF) {
		match(DEF);
        node->son = UserFunc();
        string functionName = string(node->son->val.sval);
        AttrVal val;
        val.tag = FUN;
        val.pval = node->son;
        funList[functionName] = val;
		tab[functionName] = val;
        match('=');
        append(node->son->son, Expr());
    } else if (lookahead == DEFDBL) {
        match(DEFDBL);
        node->son = VarList();
    } else if (lookahead == DEFINT) {
        match(DEFINT);
        node->son = VarList();
    } else if (lookahead == DEFSNG) {
        match(DEFSNG);
        node->son =VarList();
    } else if (lookahead == DEFSTR) {
        match(DEFSTR);
        node->son = VarList();
    } else if (lookahead == DIM) {
        match(DIM);
        node->son = VarList();
    } else if (lookahead == END) {
        match(END);
    } else if (lookahead == EXIT) {
        match(EXIT);
    } else if (lookahead == FOR) {
        match(FOR);
        node->son = Var();
        match('=');
        append(node->son, Expr());
        match(TO);
        append(node->son, Expr());
        if (lookahead == STEP) {
            match(STEP);
            append(node->son, Expr());
		}
    } else if (lookahead == GOSUB) {
        match(GOSUB);
        if (lookahead == NUMBER) {
        	node->son = newNode(NUMBER);
			node->son->val.ival = attrVal.ival;
			node->son->val.tag = INT;
            match(NUMBER);
        } else {
            node->son = Expr();
            if (lookahead == OF) {
                append(node->son, newNode(OF));
				match(OF);
                append(node->son, ExprList());
            }
        }
    } else if (lookahead == GOTO) {
        match(GOTO);
        if (lookahead == NUMBER) {
        	node->son = newNode(NUMBER);
        	node->son->val.ival = attrVal.ival;
        	node->son->val.tag = INT;
            match(NUMBER);
        } else {
            node->son = Expr();
            if (lookahead == OF) {
                append(node->son, newNode(OF));
				match(OF);
                append(node->son, ExprList());
            }
        }
    } else if (lookahead == INPUT) {
        match(INPUT);
        node->son = VarList();
		append(node->son, PrintList());
    } else if (lookahead == IF) {
        match(IF);
        node->son = Expr();
        if (lookahead == THEN) {
        	append(node->son, newNode(THEN));
            match(THEN);
            if (lookahead == NUMBER) {
            	append(node->son, newNode(NUMBER));
                match(NUMBER);
            } else {
                append(node->son, Stmts());
            }
        } else if (lookahead == GOTO) {
    		append(node->son, newNode(GOTO));
    		Node* tmp = node->son;
            match(GOTO);
            append(node->son, newNode(NUMBER));
            for(; tmp->bro; tmp = tmp->bro);
        	tmp->val.ival = attrVal.ival;
            match(NUMBER);
        }
    } else if (lookahead == LET) {
        match(LET);
        if (lookahead == TIME_STR) {
        	match(TIME_STR);
	        match('=');
	        node->son = newNode('=');
	        node->son->son = newNode(TIME_STR);
	        append(node->son->son, Expr());
		} else {
        node->son = newNode('=');
        node->son->son = Var();
        match('=');
        append(node->son->son, Expr());
    	}
    	addToEnv(node->son);
    } else if (lookahead == NEXT) {
        match(NEXT);
        if (lookahead == VARIABLE_NAME) {
            node->son = VarList();
        }
    } else if (lookahead == ON) {
        match(ON);
        node->son = Expr();
        if (lookahead == GOTO) {
            match(GOTO);
            append(node->son, newNode(GOTO));
            node->son->bro->son = ExprList();
        } else if (lookahead == GOSUB) {
            match(GOSUB);
            append(node->son, newNode(GOSUB));
            node->son->bro->son = ExprList();
        }
    } else if (lookahead == OPTION) {
        match(OPTION);
        match(BASE);
        node->son = newNode(BASE);
        append(node->son, Expr());
    } else if (lookahead == POKE) {
        match(POKE);
        node->son = Expr();
        match(',');
        append(node->son, Expr());
    } else if (lookahead == PRINT) {
        match(PRINT);
        if (lookahead == USING) {
        	node->son = newNode(USING);
            match(USING);
            append(node->son, Expr());
            match(';');
            append(node->son, PrintList());
        } else {
            node->son = PrintList();
        }
    } else if (lookahead == RANDOMIZE) {
        match(RANDOMIZE);
        if (lookahead != '\n') {
            node->son = Expr();
        }
    } else if (lookahead == READ) {
        match(READ);
        node->son = VarList();
    } else if (lookahead == RESTORE) {
        match(RESTORE);
        if (lookahead != '\n') {
            node->son = Expr();
        }
    } else if (lookahead == RETURN) {
        match(RETURN);
    } else if (lookahead == STOP) {
        match(STOP);
    } else if (lookahead == CONT) {
    	match(CONT);
	} else if (lookahead == STRING) {
    	node->val.sval = attrVal.sval;
    	node->val.tag = STRING;
        match(STRING);
        node->son = Expr();
    } else if (lookahead == SYS) {
        match(SYS);
        node->son = Expr();
    } else if (lookahead == TIME_STR) {
        match(TIME_STR);
        match('=');
        node = newNode('=');
	    node->son = newNode(TIME_STR);
        append(node->son, Expr());
        addToEnv(node);
    } else if (lookahead == VARLIST) {
        match(VARLIST);
    } else if (lookahead == WAIT) {
        match(WAIT);
        node->son = Expr();
    } else {
        node = newNode('=');
        node->son = Var();
        match('=');
        append(node->son, Expr());
    }
    return node;
}

Node* Expr() {
	return Expr0();
}

Node* Expr0() {
	Node* left;
	Node* node;

    left = Expr1();
    while (lookahead == AND || lookahead == OR) {
        node = newNode(lookahead);
        match(lookahead);
        node->son = left;
        append(left, Expr1());
        left = node;
    }
    return left;
}

Node* Expr1() {
	Node* left;
	Node* node;

    left = Expr2();
    while (lookahead == '=' || lookahead == '<' || lookahead == '>' ||
        lookahead == CMP_LE || lookahead == CMP_GE || lookahead == CMP_NE || lookahead == CMP_HASH) {
        node = newNode(lookahead);
        if (lookahead == '=') {
			node = newNode(CMP_EQ);
		}
        match(lookahead);
        node->son = left;
        append(left, Expr2());
        left = node;
    }
    return left;
}

Node* Expr2() {
    Node* left;
	Node* node;

    left = Expr3();
    while (lookahead == '+' || lookahead == '-' || lookahead == '&') {
        node = newNode(lookahead);
        match(lookahead);
        node->son = left;
        append(left, Expr3());
        left = node;
    }
    return left;
}

Node* Expr3() {
    Node* left;
    Node* node;

    left = Expr4();

    while (lookahead == '*' || lookahead == '/' || lookahead == '^') {
        node = newNode(lookahead);
        match(lookahead);
        node->son = left;
        append(left, Expr4());
        left = node;
    }
    return left;
}

Node* Expr4() {
    if (lookahead == '+' || lookahead == '-' || lookahead == NOT) {
    	Node* node;
    	if (lookahead == '-')
    		node = newNode(UMINUS);
    	else if (lookahead == '+')
    		node = newNode(UPLUS);
    	else node = newNode(NOT);
    	node->val.ival = lookahead;
        match(lookahead);
        node->son = Func();
        return node;
    }
    return Func();
}

Node* Func() {
	/*
    <func> ::= <factor>
    <factor> ::= NUMBER | STRING | <var> | <userfunc> | '(' <expr> ')'
    */
    if (lookahead == NUMBER || lookahead == STRING || lookahead == VARIABLE_NAME || lookahead == FUNCTION_NAME || lookahead == '(') {
    	return Factor();
	}

	/*
	<fn0> ::= FRE | RND | TIME | TIME_STR
	<func> ::= <fn0> '(' ')'
			| <fn0> '(' <expr> ')'
	*/
	else if (lookahead == FRE || lookahead == RND || lookahead == TIME || lookahead == TIME_STR) {
		Node* node = newNode(FUN);
		node->val.ival = lookahead;
		match(lookahead);
		match('(');
		if(lookahead != ')') {
			node->son = Expr();
		}
		match(')');
		return node;
	}

	/*
	<fn1> ::= ABS | ATN | CHR | CLOG | COS | EXP | FIX | INT | LCASE | LEN | LIN | STR | LOG | PEEK | SGN | SIN | SPC | SQR | TAB | VAL | UCASE | USR
	<func> ::= <fn1> '(' <expr> ')'

	*/
	else if (lookahead == ABS || lookahead == ATN || lookahead == CHR || lookahead == CLOG || lookahead == COS || lookahead == EXP || lookahead == FIX
	|| lookahead == INT || lookahead == LCASE || lookahead == LEN || lookahead == LIN || lookahead == STR || lookahead == LOG || lookahead == PEEK || lookahead == SGN
	|| lookahead == SIN || lookahead == SPC || lookahead == SQR || lookahead == TAB || lookahead == VAL || lookahead == UCASE || lookahead == USR) {
		Node* node = newNode(FUN);
		char *fname = const_cast<char*>(getFunctionName(lookahead).c_str());
		node->val.sval = (char *) malloc(strlen(fname) + 1);
		strcpy(node->val.sval, fname);
    	match(lookahead);
    	match('(');
		node->son = Expr();
    	match(')');
    	return node;
	}

	/*
	<fn2> ::= LEFT | RIGHT | STRNG
	<func> ::= <fn2> '(' <expr> ',' <expr> ')'
	*/
	else if (lookahead == LEFT || lookahead == RIGHT || lookahead == STRNG) {
		Node* node = newNode(FUN);
		char *fname = const_cast<char*>(getFunctionName(lookahead).c_str());
		node->val.sval = (char *) malloc(strlen(fname) + 1);
		strcpy(node->val.sval, fname);
		match(lookahead);
		match('(');
		node->son = Expr();
		match(',');
		append(node->son, Expr());
		match(')');
		return node;
	}

	/*
	<fnx> ::= MID | SEG | SUBSTR
	<func> ::= <fnx> '(' <expr> ',' <expr> ',' <expr> ')'
	*/
	else if (lookahead == MID || lookahead == SEG || lookahead == SUBSTR) {
		Node* node = newNode(FUN);
		char *fname = const_cast<char*>(getFunctionName(lookahead).c_str());
		node->val.sval = (char *) malloc(strlen(fname) + 1);
		strcpy(node->val.sval, fname);
		match(lookahead);
		match('(');
		node->son = Expr();
		match(',');
		append(node->son, Expr());
		match(',');
		append(node->son, Expr());
		match(')');
		return node;
	}
	else {
        throw std::runtime_error("구문 오류");
    }
}

Node* Factor() {
	Node* node;
    if (lookahead == NUMBER) {
    	node = newNode(lookahead);
    	node->val.ival = attrVal.ival;
    	node->val.tag = INT;
        match(NUMBER);
        return node;
    } else if (lookahead == STRING) {
    	node = newNode(lookahead);
    	node->val.sval = attrVal.sval;
    	node->val.tag = STRING;
        match(STRING);
        return node;
    } else if (lookahead == VARIABLE_NAME) {
        node = Var();
        return node;
    } else if (lookahead == FUNCTION_NAME) {
        node = UserFunc();
        return node;
    } else if (lookahead == '(') {
        match('(');
        node = Expr();
		match(')');
		return node;
    }
    
    return nullptr;
}

Node* UserFunc() {
	Node* node = newNode(FUN);
	node->val.sval = attrVal.sval;
	node->val.tag = FUN;
    match(FUNCTION_NAME);
    match('(');
	node->son = ExprList();
    match(')');
    return node;
}

Node* Var() {
	Node* node = newNode(VAR);
	node->val.sval = attrVal.sval;
	node->val.tag = VAR;

    if (lookahead == VARIABLE_NAME) {
        match(VARIABLE_NAME);
        if (lookahead == '(') {
            match('(');
            node->son = ExprList();
            match(')');
        } 
    }
    
    return node;
}

Node* PrintList() {
    Node* node = newNode(0);
    Node* current = node;

    while (true) {
        if (lookahead == EOF || lookahead == '\n' || lookahead == ':') {
            break;
        }

        if (lookahead == ',' || lookahead == ';') {
            Node* separatorNode = newNode(lookahead);
            append(current, separatorNode);
            match(lookahead);
            current = separatorNode;
        } else {
            Node* exprNode = Expr();
            append(current, exprNode);
            current = exprNode;
        }
    }

    return node;
}


Node* ExprList() {
	Node* node = Expr();
    while (lookahead == ',') {
        match(',');
        append(node, Expr());
    }
    return node;
}

void SliceList() {
    Expr();
    match(':');
    Expr();
}

Node* VarList() {
    Node* node = Var();
    while (lookahead == ',') {
        match(',');
        append(node, Var());
    }
    return node;
}

void NumList() {
    match(NUMBER);
    while (lookahead == ',') {
        match(',');
        match(NUMBER);
    }
}

Node* newNode(int nID) {
    try {
        Node* node = (Node*)malloc(sizeof(Node));
        if (!node) throw std::bad_alloc();
        node->nID = nID;
        node->val.pval = node;
        node->val.tag = CLO;
        node->son = NULL;
        node->bro = NULL;
        return node;
    } catch (const std::bad_alloc& e) {
        std::cerr << "Memory allocation failed: " << e.what() << std::endl;
        exit(1);
    }
}

void printTree(Node *node, int depth) {

	if (node == NULL) {
		return;
	}
	for (int i = 0; i < depth; i++) {
		if(node->nID == 0) break;
		printf("  ");
	}
	int token = node->nID;
	attrVal = node->val;
	printToken(token);
	if(node->nID) printf("\n");
	printTree(node->son, depth + 1);
	printTree(node->bro, depth);
}

void append(Node *head, Node *elmt) {
	Node* tmp = head;
	for(; head->bro; head = head->bro);
	head->bro = elmt;
	head = tmp;
}

AttrVal mkInt(int i) {
	AttrVal val;
	val.ival = i;
	val.tag = INT;
	return val;
}

AttrVal mkStr(char* s) {
	AttrVal val;
	val.sval = (char*)malloc(strlen(s) + 1);
	strcpy(val.sval, s);
	val.tag = STRING;
	return val;
}

AttrVal mkClo(Node* n) {
	AttrVal val;
	val.pval = n;
	val.tag = CLO;
	return val;
}

bool isFN(char* name) {
	string fn = string(name);
	if (funList.find(fn) != funList.end() || lookahead == DEF) return true;
	return false;
}

string getFunctionName(int fn) {
	if (fn == FRE) return "FRE";
	if (fn == RND) return "RND";
	if (fn == TIME) return "TIME";
	if (fn == TIME_STR) return "TIME_STR";
	if (fn == ABS) return "ABS";
	if (fn == ATN) return "ATN";
	if (fn == CHR) return "CHR";
	if (fn == CLOG) return "CLOG";
	if (fn == COS) return "COS";
	if (fn == EXP) return "EXP";
	if (fn == FIX) return "FIX";
	if (fn == INT) return "INT";
	if (fn == LCASE) return "LCASE";
	if (fn == LEN) return "LEN";
	if (fn == LIN) return "LIN";
	if (fn == STR) return "STR";
	if (fn == LOG) return "LOG";
	if (fn == PEEK) return "PEEK";
	if (fn == SGN) return "SGN";
	if (fn == SIN) return "SIN";
	if (fn == SPC) return "SPC";
	if (fn == SQR) return "SQR";
	if (fn == TAB) return "TAB";
	if (fn == VAL) return "VAL";
	if (fn == UCASE) return "UCASE";
	if (fn == USR) return "USR";
	if (fn == LEFT) return "LEFT";
	if (fn == RIGHT) return "RIGHT";
	if (fn == STRNG) return "STRNG";
	if (fn == MID) return "MID";
	if (fn == SEG) return "SEG";
	if (fn == SUBSTR) return "SUBSTR";
	return "__NONE__";
}

void setFunList() {
	AttrVal tmp;
	tmp.tag = FUN;
	tmp.pval = NULL;
	for (int i = 0; i < NUM_FUNCTIONS; i++) {
        funList[functionNames[i]] = tmp;
    }
}

void printFunList() {
	cout << endl << endl;
	cout << "------functionList-----" << endl;
	map<string, AttrVal> m = funList;
	map<string, AttrVal>::iterator iter;
	for (iter = m.begin(); iter != m.end(); iter++) {
		cout << iter->first << endl;
		if (iter->second.pval) {
			printTree(iter->second.pval, 1);
		}
		else cout << "  NULL" << endl;
	}
	cout << "-----------------------" << endl;
}

map<string, AttrVal> merge(map<string, AttrVal> m1, map<string, AttrVal> m2) {
	for (auto &it : m2) {
		m1[it.first] = it.second;
	}
	return m1;
}

void addToEnv(Node* node) {
	char* varName = node->son->val.sval;
	string name(varName);
	if (tab.find(name) == tab.end()) {
		tab[name] = node->son->bro->val;
	}
}

class CommandExecutor {
public:
    virtual void execute(Node* node) = 0;
    virtual AttrVal evaluate(Node* node) { return AttrVal(); }
    virtual ~CommandExecutor() {};
};

class PrintCommand : public CommandExecutor {
public:
    void execute(Node* node) override {
        if (!node) return;

        Node* printList = node->son;
        bool needNewLine = true;

        while (printList) { 
        	if (printList->nID == 0) {
			} else if (printList->nID == ',') {
                std::cout << "\t";
                needNewLine = false;
            } else if (printList->nID == ';') {
                needNewLine = false;
            } else {
                AttrVal value = evaluateExpression(printList);
                printValue(value);
                needNewLine = true;
            }
            printList = printList->bro;
        }

        if (needNewLine) {
            std::cout << std::endl;
        }
    }


private:
    void printValue(const AttrVal& value) {
        switch (value.tag) {
            case INT:
                std::cout << value.ival;
                break;
            case STRING:
                std::cout << value.sval;
                break;
            default:
                break;
        }
    }
};

class InputCommand : public CommandExecutor {
public:
    void execute(Node* node) override {
        if (!node || !node->son) {
            throw std::runtime_error("Invalid INPUT statement");
        }

        Node* varNode = node->son;
        std::vector<Node*> varNodes;

        while (varNode) {
            varNodes.push_back(varNode);
            varNode = varNode->bro;
            if (varNode->nID == 0) break;
        }

        for (Node* varNode : varNodes) {
            if (varNode->val.tag != VAR) {
                throw std::runtime_error("입력 명령에는 변수 형태의 인자가 필요합니다.");
            }
            std::string varName = varNode->val.sval;
            std::string inputStr;
            std::cout.flush();
        	//std::cerr << "Enter value for " << varName << ":";
            cin >> inputStr;
            if (inputStr.empty()) {
		        std::cerr << varName << "에 대한 입력이 제공되지 않았습니다." << std::endl << std::flush;
		        continue;
		    }
		    if (!varNode->son) {
		    	if (varName.back() == '$') {
		    		char* cstr = new char[inputStr.length() + 1];
	                strcpy(cstr, inputStr.c_str());
	                tab[varName] = mkStr(cstr);
	                delete[] cstr;
				}
	            else {
					if (!isdigit(inputStr[0]) && !(inputStr[0] == '-' && isdigit(inputStr[1]))) {
	                	std::cerr << "입력 자료형이 잘못되었습니다." << std::endl;
	                	return;
	            	}
	            	tab[varName] = mkInt(std::stoi(inputStr));
				}
	        }
	        else {
			    std::string arrName = varNode->val.sval;
			    std::vector<int> indices;
			    Node* idxNode = varNode->son;
			
			    while (idxNode) {
			        indices.push_back(evaluateExpression(idxNode).ival);
			        idxNode = idxNode->bro;
			    }
			
			    try {
			        AttrVal& target = getArrayElement(arrName, indices);
			
			        if (arrName.back() == '$') {
			            char* cstr = new char[inputStr.length() + 1];
			            strcpy(cstr, inputStr.c_str());
			            target = mkStr(cstr);
			            delete[] cstr;
			        } else {
			            if (!isdigit(inputStr[0]) && !(inputStr[0] == '-' && isdigit(inputStr[1]))) {
			                std::cerr << "정수 배열에는 정수를 입력해야 합니다." << std::endl;
			                return;
			            }
			            target = mkInt(std::stoi(inputStr));
			        }
			    } catch (std::exception& e) {
			        std::cerr << "배열 입력 오류: " << e.what() << std::endl;
			    }
			}
        }
    }
private:
	AttrVal& getArrayElement(const std::string& name, const std::vector<int>& indices) {
	    if (tab.find(name) == tab.end() || tab[name].tag != ARR) {
	        throw std::runtime_error("정의되지 않은 배열입니다: " + name);
	    }
	
	    AttrVal& arrayVal = tab[name];
	    Node* dimNode = arrayVal.pval;
	
	    std::vector<int> dimensions;
	    Node* temp = dimNode;
	    while (temp) {
	        dimensions.push_back(temp->val.ival + 1);
	        temp = temp->bro;
	    }
	
	    if (dimensions.size() != indices.size()) {
	        throw std::runtime_error("배열 인덱스 개수가 맞지 않습니다.");
	    }
	
	    int flatIndex = 0;
	    int multiplier = 1;
	    for (int i = indices.size() - 1; i >= 0; i--) {
	        if (indices[i] < 0 || indices[i] >= dimensions[i]) {
	            throw std::runtime_error("배열 인덱스가 범위를 벗어났습니다.");
	        }
	        flatIndex += indices[i] * multiplier;
	        multiplier *= dimensions[i];
	    }
	
	    return (*arrayVal.arr)[flatIndex];
	}
};


class EndCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            std::exit(0);
        }
    };
    
    class GotoCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son) return;
            
            Node* lineNumberNode = node->son;
            if (lineNumberNode->val.tag != INT) {
                throw std::runtime_error("분기 명령의 줄 번호는 반드시 정수여야 합니다.");
            }
    
            int targetLineNumber = lineNumberNode->val.ival;
    
            Node* targetNode = getNodeForLineNumber(targetLineNumber);
            if (!targetNode) {
                throw std::runtime_error("분기 명령에서 지정한 줄 번호를 찾을 수 없습니다.");
            }
            jumpTarget = targetNode;
        }
    
    private:
        Node* getNodeForLineNumber(int lineNumber) {
            for (const auto& pair : Stmtedline) {
                if (pair.second == lineNumber) {
                    return pair.first;
                }
            }
            return nullptr;
        }
    };
    
    class IfCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son || !node->son->bro) {
                throw std::runtime_error("조건문 구조가 올바르지 않습니다");
            }
    
            Node* conditionNode = node->son;
            Node* bodyNode = node->son->bro;
    
            AttrVal conditionValue = evaluateExpression(conditionNode);
            if (conditionValue.tag != INT) {
                throw std::runtime_error("조건에는 참/거짓 값만 사용할 수 있습니다.");
            }
    
            if (conditionValue.ival) {
                if (bodyNode->bro->nID == GOSUB) {
                    callStack.push(node->bro);
                    int targetLine = bodyNode->bro->son->val.ival;
    
                    if (linedStmt.find(targetLine) != linedStmt.end()) {
                        jumpTarget = linedStmt[targetLine];
                    } else {
                        throw std::runtime_error("순회 대상 줄 번호가 정의되어 있지 않습니다.");
                    }
                } else {
                    exec(bodyNode);
                }
            }
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    
    class OperatorCommand : public CommandExecutor {
    private:
        std::string op;
    
    public:
        OperatorCommand(const std::string& operatorSymbol) : op(operatorSymbol) {}
    
        void execute(Node* node) override {
    
        }
    
        AttrVal evaluate(Node* node) override {
            if (!node || !node->son || !node->son->bro) return AttrVal();
            AttrVal leftValue = evaluateExpression(node->son);
            AttrVal rightValue = evaluateExpression(node->son->bro);
            return calculate(leftValue, rightValue);
        }
    
    private:
        AttrVal calculate(AttrVal left, AttrVal right) {
            AttrVal result;
    
            if (left.tag != right.tag) {
                throw std::runtime_error("연산에 사용하는 값들은 같은 자료형이여야 합니다.");
            }
            if (op == "+") {
                if (left.tag == STRING && right.tag == STRING) {
                    char* combined = new char[strlen(left.sval) + strlen(right.sval) + 1];
                    strcpy(combined, left.sval);
                    strcat(combined, right.sval);
                    result.tag = STRING;
                    result.sval = combined;
                } else {
                    result.tag = INT;
                    result.ival = left.ival + right.ival;
                }
            } else if (op == "-") {
                result.tag = INT;
                result.ival = left.ival - right.ival;
            } else if (op == "*") {
                result.tag = INT;
                result.ival = left.ival * right.ival;
            } else if (op == "/") {
                if (right.ival == 0) throw std::runtime_error("0으로 나눌 수 없습니다.");
                result.tag = INT;
                result.ival = left.ival / right.ival;
            } else if (op == "&") {
                result.tag = INT;
                result.ival = left.ival & right.ival;
            } else if (op == "|") {
                result.tag = INT;
                result.ival = left.ival | right.ival;
            } else if (op == "^") {
                result.tag = INT;
                result.ival = pow(left.ival, right.ival);
            } else if (op == "==") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) == 0);
                }
                else {
                    result.ival = (left.ival == right.ival);
                }
            } else if (op == "<") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) < 0);
                }
                else {
                    result.ival = (left.ival < right.ival);
                }
            } else if (op == ">") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) > 0);
                }
                else {
                    result.ival = (left.ival > right.ival);
                }
            } else if (op == "<=") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) <= 0);
                }
                else {
                    result.ival = (left.ival <= right.ival);
                }
            } else if (op == ">=") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) >= 0);
                }
                else {
                    result.ival = (left.ival >= right.ival);
                }
            } else if (op == "!=") {
                result.tag = INT;
                if (left.tag == STRING) {
                    result.ival = (strcmp(left.sval, right.sval) != 0);
                }
                else {
                    result.ival = (left.ival != right.ival);
                }
            } else if (op == "&&") {
                result.tag = INT;
                result.ival = (left.ival && right.ival);
            } else if (op == "||") {
                result.tag = INT;
                result.ival = (left.ival || right.ival);
            } else {
                throw std::invalid_argument("지원하지 않는 연산자입니다.");
            }
            return result;
        }
    };
    
    class UnaryOperatorCommand : public CommandExecutor {
    private:
        std::string op;
    
    public:
        UnaryOperatorCommand(const std::string& operatorSymbol) : op(operatorSymbol) {}
    
        void execute(Node* node) override {
    
        }
    
        AttrVal evaluate(Node* node) override {
            if (!node || !node->son) return AttrVal();
    
            AttrVal operandValue = evaluateExpression(node->son);
            return calculate(operandValue);
        }
    
    private:
        AttrVal calculate(AttrVal operand) {
            AttrVal result;
            if (op == "UMINUS") {
                if (operand.tag != INT) {
                    throw std::runtime_error("음수 부호 연산(-)은 정수에만 사용할 수 있습니다.");
                }
                result.tag = INT;
                result.ival = -operand.ival;
            } else if (op == "UPLUS") {
            	if (operand.tag != INT) {
                    throw std::runtime_error("양수 부호 연산(+)은 정수에만 사용할 수 있습니다.");
                }
                result.tag = INT;
                result.ival = +operand.ival;
			} else if (op == "NOT") {
                if (operand.tag != INT) {
                    throw std::runtime_error("논리 부정 연산은 정수형 논리값에만 사용할 수 있습니다.");
                }
                result.tag = INT;
                result.ival = !operand.ival;
            } else {
                throw std::invalid_argument("지원하지 않는 단항 연산자입니다: " + op);
            }
            return result;
        }
    };
    
    class RemCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
    
        }
    };
    
    class GosubCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son) return;
    
            Node* lineNumberNode = node->son;
            if (lineNumberNode->val.tag != INT) {
                throw std::runtime_error("순회에 사용할 줄 번호는 반드시 정수여야 합니다.");
            }
    
            int targetLineNumber = lineNumberNode->val.ival;
    
            callStack.push(node->bro);
    
            Node* targetNode = getNodeForLineNumber(targetLineNumber);
            if (!targetNode) {
                throw std::runtime_error("순회 대상 줄 번호를 찾을 수 없습니다.");
            }
    
            jumpTarget = targetNode;
        }
    
    private:
        Node* getNodeForLineNumber(int lineNumber) {
            for (const auto& pair : Stmtedline) {
                if (pair.second == lineNumber) {
                    return pair.first;
                }
            }
            return nullptr;
        }
    };
    
    class ReturnCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (callStack.empty()) {
                throw std::runtime_error("순회 호출 없이 복귀를 실행할 수 없습니다.");
            }
    
            Node* returnNode = callStack.top();
            callStack.pop();
    
            jumpTarget = returnNode;
        }
    };
    
    class ForCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son || !node->son->bro || !node->son->bro->bro) {
                throw std::runtime_error("잘못된 반복문 구조입니다.");
            }
    
            Node* varNode = node->son;
            Node* startNode = varNode->bro;
            Node* endNode = startNode->bro;
            Node* stepNode = endNode->bro;
        
            AttrVal startValue = evaluateExpression(startNode);
            AttrVal endValue = evaluateExpression(endNode);
    
            if (varNode->val.tag != VAR || startValue.tag != INT || endValue.tag != INT) {
                throw std::runtime_error("반복문 구성 요소가 올바르지 않습니다.");
            }
            
            if (stepNode) {
                AttrVal stepValue = evaluateExpression(stepNode);
                if (stepValue.tag != INT) throw std::runtime_error("폭 항목은 정수여야 합니다.");
            }
    
            std::string varName = varNode->val.sval;
            int start = startValue.ival;
    
            tab[varName] = mkInt(start);
            forTab[varName] = node;
        }
    };
    
    class NextCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            Node* varNode = node->son;
            if (!varNode || varNode->val.tag != VAR) {
                throw std::runtime_error("다음 명령에는 반복할 변수 하나가 필요합니다.");
            }
    
            std::string varName = varNode->val.sval;
    
            if (forTab.find(varName) == forTab.end()) {
                throw std::runtime_error("변수 " + varName + "에 해당하는 반복문을 찾을 수 없습니다.");
            }
    
            Node* startNode = forTab[varName];
    
            int stepValue = 1;
            Node* stepNode = startNode->son->bro->bro->bro;
            if (stepNode) {
                stepValue = evaluateExpression(stepNode).ival;
            }
    
            int currentValue = tab[varName].ival;
            currentValue += stepValue;
            tab[varName] = mkInt(currentValue);
            int endValue = evaluateExpression(startNode->son->bro->bro).ival;
            
            if ((stepValue > 0 && currentValue <= endValue) || (stepValue < 0 && currentValue >= endValue)) {
                nextTarget = startNode->bro;
            } else {
                tab.erase(varName);
                forTab.erase(varName);
            }
        }
    };
    
    class AssignmentCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son || !node->son->bro) {
                throw std::runtime_error("대입문의 형식이 올바르지 않습니다.");
            }
    
            Node* varNode = node->son;
            Node* exprNode = varNode->bro;
    
            AttrVal value = evaluateExpression(exprNode);
    
            if (varNode->val.tag == VAR) {
                std::string varName = varNode->val.sval;
                if (tab.find(varName) != tab.end() && tab[varName].tag == ARR) {
                    if (varName.back() == '$') {
			            if (value.tag != STRING) {
			                throw std::runtime_error("문자열 배열에 정수를 대입할 수 없습니다: " + varName);
			            }
			        } else {
			            if (value.tag != INT) {
			                throw std::runtime_error("정수 배열에 문자열을 대입할 수 없습니다: " + varName);
			            }
			        }
					assignArrayElement(varNode, value);
                } else {
                	if (varName.back() == '$') {
			            if (value.tag != STRING) {
			                throw std::runtime_error("문자열 변수에 정수를 대입할 수 없습니다: " + varName);
			            }
			        } else {
			            if (value.tag != INT) {
			                throw std::runtime_error("정수 변수에 문자열을 대입할 수 없습니다: " + varName);
			            }
			        }
                    tab[varName] = value;
                }
            } else {
                throw std::runtime_error("대입문의 좌측에는 값을 저장할 수 있는 항목이 필요합니다.");
            }
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    
    private:
        void assignArrayElement(Node* node, const AttrVal& value) {
            std::string arrayName = node->val.sval;
            if (tab.find(arrayName) == tab.end() || tab[arrayName].tag != ARR) {
                throw std::runtime_error("정의되지 않은 배열입니다: " + arrayName);
            }
    
            std::vector<int> indices;
            Node* indexNode = node->son;
            while (indexNode) {
                AttrVal indexVal = evaluateExpression(indexNode);
                if (indexVal.tag != INT) {
                    throw std::runtime_error("배열 접근 시 정수형 위치가 필요합니다.");
                }
                indices.push_back(indexVal.ival);
                indexNode = indexNode->bro;
            }
    
            AttrVal arrayVal = tab[arrayName];
            Node* dimensionsNode = arrayVal.pval;
            std::vector<int> dimensions;
            while (dimensionsNode) {
                dimensions.push_back(dimensionsNode->val.ival + 1);
                dimensionsNode = dimensionsNode->bro;
            }
    
            if (indices.size() != dimensions.size()) {
                throw std::runtime_error("배열에 필요한 첨자의 개수가 맞지 않습니다.");
            }
    
            int flatIndex = 0;
            int multiplier = 1;
            for (int i = indices.size() - 1; i >= 0; --i) {
                if (indices[i] < 0 || indices[i] >= dimensions[i]) {
                    throw std::runtime_error("배열 인덱스가 유효한 범위를 초과했습니다.");
                }
                flatIndex += indices[i] * multiplier;
                multiplier *= dimensions[i];
            }
    
            (*arrayVal.arr)[flatIndex] = value;
        }
    };
    
    class DimCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son) {
                throw std::runtime_error("배열 선언문 형식이 올바르지 않습니다.");
            }
    
            Node* arrayNode = node->son;
            std::string arrayName = arrayNode->val.sval;
            std::vector<int> dimensions;
    
            Node* dimNode = arrayNode->son;
            Node* temp = dimNode;
            while (dimNode) {
                AttrVal dimVal = evaluateExpression(dimNode);
                if (dimVal.tag != INT) {
                    throw std::runtime_error("배열의 차원 크기는 정수여야 합니다.");
                }
                dimensions.push_back(dimVal.ival + 1);
                dimNode = dimNode->bro;
            }
            dimNode = temp;
    
            int totalSize = 1;
            for (int dim : dimensions) {
                totalSize *= dim;
            }
    
            AttrVal arrayVal;
            arrayVal.tag = ARR;
            arrayVal.arr = new std::vector<AttrVal>(totalSize);
            for (int i = 0; i < totalSize; ++i) {
                if (arrayName.back() == '$') {
                    (*arrayVal.arr)[i].tag = STRING;
                    (*arrayVal.arr)[i].sval = strdup("");
                }
                else {
                    (*arrayVal.arr)[i].tag = INT;
                    (*arrayVal.arr)[i].ival = 0;
                }
            }
            arrayVal.pval = dimNode;
            tab[arrayName] = arrayVal;
        }
    };
    
    class DataCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son) {
                throw std::runtime_error("Invalid DATA statement");
            }
    
            Node* dataNode = node->son;
            while (dataNode) {
                AttrVal dataValue = evaluateExpression(dataNode);
                dataQueue.push_back(dataValue);
                dataNode = dataNode->bro;
            }
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class ReadCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son) {
                throw std::runtime_error("Invalid READ statement");
            }
    
            Node* varNode = node->son;
            while (varNode) {
                if (dataQueueIndex >= dataQueue.size()) {
                    cout << dataQueueIndex << " " <<dataQueue.size();
                    throw std::runtime_error("READ past end of data");
                }
    
                if (varNode->val.tag == VAR) {
                    std::string varName = varNode->val.sval;
                    if (tab.find(varName) != tab.end() && tab[varName].tag == ARR) {
                        readArrayElement(varNode);
                    } else {
                        tab[varName] = dataQueue[dataQueueIndex++];
                    }
                } else if (varNode->val.tag == ARR) {
                    readArrayElement(varNode);
                } else {
                    throw std::runtime_error("Unsupported variable type in READ statement");
                }
    
                varNode = varNode->bro;
            }
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    
    private:
        void readArrayElement(Node* node) {
            std::string arrayName = node->val.sval;
            if (tab.find(arrayName) == tab.end() || tab[arrayName].tag != ARR) {
                throw std::runtime_error("Undefined array: " + arrayName);
            }
    
            std::vector<int> indices;
            Node* indexNode = node->son;
            while (indexNode) {
                AttrVal indexVal = evaluateExpression(indexNode);
                if (indexVal.tag != INT) {
                    throw std::runtime_error("Array indices must be integers");
                }
                indices.push_back(indexVal.ival);
                indexNode = indexNode->bro;
            }
    
            AttrVal arrayVal = tab[arrayName];
            Node* dimensionsNode = arrayVal.pval;
            std::vector<int> dimensions;
            while (dimensionsNode) {
                dimensions.push_back(dimensionsNode->val.ival);
                dimensionsNode = dimensionsNode->bro;
            }
    
            if (indices.size() != dimensions.size()) {
                throw std::runtime_error("Incorrect number of indices2");
            }
    
            int flatIndex = 0;
            int multiplier = 1;
            for (int i = indices.size() - 1; i >= 0; --i) {
                if (indices[i] < 0 || indices[i] >= dimensions[i]) {
                    throw std::runtime_error("Array index out of bounds");
                }
                flatIndex += indices[i] * multiplier;
                multiplier *= dimensions[i];
            }
    
            (*arrayVal.arr)[flatIndex] = dataQueue[dataQueueIndex++];
        }
    };
    
    class RestoreCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            dataQueueIndex = 0;
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class NewCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            tab.clear();
            dataQueue.clear();
            dataQueueIndex = 0;
	        forTab.clear();
	        callStack = std::stack<Node*>();
	        linedStmt.clear();
	        Stmtedline.clear();
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class OnCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
            if (!node || !node->son || !node->son->bro) {
                throw std::runtime_error("Invalid ON statement");
            }
    
            AttrVal conditionValue = evaluateExpression(node->son);
            if (conditionValue.tag != INT) {
                throw std::runtime_error("Condition for ON statement must be an integer");
            }
    
            int condition = conditionValue.ival;
            Node* jumpNode = node->son->bro;
    
            while (jumpNode && condition > 1) {
                jumpNode = jumpNode->bro;
                condition--;
            }
    
            if (jumpNode) {
                int lineNumber = jumpNode->val.ival;
                if (linedStmt.find(lineNumber) != linedStmt.end()) {
                    jumpTarget = linedStmt[lineNumber];
                } else {
                    throw std::runtime_error("Line number not found in ON statement");
                }
            }
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class StopCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
    		
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class ContCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
    
        }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    class ListCommand : public CommandExecutor {
    public:
        void execute(Node* node) override {
    
		   }
    
        AttrVal evaluate(Node* node) override {
            return AttrVal();
        }
    };
    
    
    AttrVal evaluateArrayElement(Node* node) {
        if (!node || !node->son) {
            throw std::runtime_error("잘못된 배열 접근입니다.");
        }
    
        std::string arrayName = node->val.sval;
        if (tab.find(arrayName) == tab.end() || tab[arrayName].tag != ARR) {
            throw std::runtime_error("정의되지 않은 배열입니다: " + arrayName);
        }
    
        std::vector<int> indices;
        Node* indexNode = node->son;
        while (indexNode) {
            AttrVal indexVal = evaluateExpression(indexNode);
            if (indexVal.tag != INT) {
                throw std::runtime_error("배열 첨자는 정수여야 합니다.");
            }
            indices.push_back(indexVal.ival);
            indexNode = indexNode->bro;
        }
    
        AttrVal arrayVal = tab[arrayName];
        Node* dimensionsNode = arrayVal.pval;
        int dimensionCount = 0;
        while (dimensionsNode) {
            dimensionCount++;
            dimensionsNode = dimensionsNode->bro;
        }
    
        if (dimensionCount != indices.size()) {
            throw std::runtime_error("첨자의 개수가 올바르지 않습니다.");
        }
    
        std::vector<int> dimensions;
    
        dimensionsNode = arrayVal.pval;
        Node* currentDimNode = dimensionsNode;
        while (currentDimNode) {
            dimensions.push_back(currentDimNode->val.ival + 1);
            currentDimNode = currentDimNode->bro;
        }
    
        int flatIndex = 0;
        int multiplier = 1;
    
        for (int i = indices.size() - 1; i >= 0; i--) {
            flatIndex += indices[i] * multiplier;
            multiplier *= dimensions[i];
        }
        return (*arrayVal.arr)[flatIndex];
    }
    
    class CommandExecutorFactory {
    public:
        static CommandExecutor* getExecutor(int token) {
            switch (token) {
                case PRINT:
                    return new PrintCommand();
                case INPUT:
                    return new InputCommand();
                case IF:
                    return new IfCommand();
                case CMP_EQ:
                    return new OperatorCommand("==");
                case '<':
                    return new OperatorCommand("<");
                case '>':
                    return new OperatorCommand(">");
                case CMP_LE:
                    return new OperatorCommand("<=");
                case CMP_GE:
                    return new OperatorCommand(">=");
                case CMP_NE:
                    return new OperatorCommand("!=");
                case '+':
                    return new OperatorCommand("+");
                case '-':
                    return new OperatorCommand("-");
                case '*':
                    return new OperatorCommand("*");
                case '/':
                    return new OperatorCommand("/");
                case '&':
                    return new OperatorCommand("&");
                case '|':
                    return new OperatorCommand("|");
                case '^':
                    return new OperatorCommand("^");
                case AND:
                    return new OperatorCommand("&&");
                case OR:
                    return new OperatorCommand("||");
                case UMINUS:
                    return new UnaryOperatorCommand("UMINUS");
                case UPLUS:
                    return new UnaryOperatorCommand("UPLUS");
                case NOT:
                    return new UnaryOperatorCommand("NOT");
                case END:
                    return new EndCommand();
                case GOTO:
                    return new GotoCommand();
                case REM:
                    return new RemCommand();
                case GOSUB:
                    return new GosubCommand();
                case RETURN:
                    return new ReturnCommand();
                case FOR:
                    return new ForCommand();
                case NEXT:
                    return new NextCommand();
                case '=':
                    return new AssignmentCommand();
                case DIM:
                    return new DimCommand();
                case DATA:
                    return new DataCommand();
                case READ:
                    return new ReadCommand();
                case RESTORE:
                    return new RestoreCommand();
                case NEW:
                    return new NewCommand();
                case ON:
                    return new OnCommand();
                case STOP:
                    return new StopCommand();
                case CONT:
                    return new ContCommand();
                case LIST:
                    return new ListCommand();
                default:
                    return nullptr;
            }
        }
    };
    
    AttrVal callFunction(Node* functionNode, const std::vector<AttrVal>& args) {
        if (!functionNode || !functionNode->son) {
            throw std::runtime_error("잘못된 함수 정의입니다.");
        }
    
    
        Node* param = functionNode->son;
    
        std::map<std::string, AttrVal> localTab = tab;
    
        for (size_t i = 0; i < args.size(); ++i) {
            if (!param->bro) {
                throw std::runtime_error("인자가 너무 많습니다.");
            }
            std::string paramName = param->val.sval;
            localTab[paramName] = args[i];
            param = param->bro;
        }
    
        Node* body = param;
    
        if (body->bro) {
            throw std::runtime_error("인자가 부족합니다.");
        }
    
        std::map<std::string, AttrVal> oldTab = tab;
        tab = localTab;
    
        AttrVal result = evaluateExpression(body);
    
        tab = oldTab;
        return result;
    }
    
    AttrVal evaluateFunction(Node* node) {
        std::string functionName = node->val.sval;
        Node* argNode = node->son;
        std::vector<AttrVal> args;
    
        while (argNode) {
            args.push_back(evaluateExpression(argNode));
            argNode = argNode->bro;
        }
    
        if (funList.find(functionName) != funList.end() && funList[functionName].tag == FUN) {
            Node* functionDefinitionNode = funList[functionName].pval;
            return callFunction(functionDefinitionNode, args);
        } else {
            throw std::runtime_error("정의되지 않은 함수입니다: " + functionName);
        }
    }
    
    AttrVal evaluateExpression(Node* node) {
        if (node->val.tag == CLO) {
            CommandExecutor* executor = CommandExecutorFactory::getExecutor(node->nID);
            if (executor) {
                AttrVal result = executor->evaluate(node);
                delete executor;
                return result;
            } else {
            	std::string word = (node->val.tag == STRING || node->val.tag == VAR || node->val.tag == FUN)
                   ? std::string(node->val.sval)
                   : "(알 수 없는 명령어)";
    			throw std::runtime_error("이 문장은 실행할 수 없습니다: \"" + word + "\n");
			}
        } else if (node->val.tag == INT) {
            return mkInt(node->val.ival);
        } else if (node->val.tag == STRING) {
            AttrVal val;
            val.tag = STRING;
            val.sval = new char[strlen(node->val.sval) + 1];
            strcpy(val.sval, node->val.sval);
            return val;
        } else if (node->val.tag == VAR) {
            std::string varName = node->val.sval;
            if ((tab.find(varName) != tab.end()) && (tab[varName].tag == ARR)) {
                return evaluateArrayElement(node);
            } else if (tab.find(varName) != tab.end()) {
                return tab[varName];
            } else {
                throw std::runtime_error("정의되지 않은 변수입니다: " + varName);
            }
        } else if (node->val.tag == FUN) {
            return evaluateFunction(node);
        } else {
            throw std::runtime_error("지원하지 않는 표현식 유형입니다.");
        }
    }
    

    void exec(Node* start) {
        Node* current = start;
        while (current) {
    
    
            CommandExecutor* executor = CommandExecutorFactory::getExecutor(current->nID);
            if (executor) {
                executor->execute(current);
                delete executor;
            }
    
            if (jumpTarget) {
                current = jumpTarget;
                jumpTarget = nullptr;
            } else if (nextTarget) {
                current = nextTarget;
                nextTarget = nullptr;
            } else {
                current = current->bro;
            }
        }
    }

bool isComparisonOperator(char c) {
	return (c == '>' || c == '<' || c == '=');
}

bool isAllDigits(const string& str) {
    for (char c : str) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

bool isBuiltinFunction(string fname) {
	for (int i = 0; i < NUM_FUNCTIONS; i++) {
		if (fname == functionNames[i]) {
			return true;
		}
	}
	return false;
}

bool ishangul(char c) {
	if (c == EOF) return false;
	return (c & 0x80);
}
/*
#ifdef _WIN32
const char* toUtf8(const char* ansi) {
    WCHAR unicode[MAXLEN];
    char utf8[MAXLEN * 3];
    MultiByteToWideChar(CP_ACP, 0, ansi, -1, unicode, sizeof(unicode) / sizeof(WCHAR));
    WideCharToMultiByte(CP_UTF8, 0, unicode, -1, utf8, sizeof(utf8), NULL, NULL);
    return _strdup(utf8);
}
#else 
*/
const char* toUtf8(const char* ansi) {
    return ansi;
}
//#endif


std::string tokenToString(int token) {
    switch (token) {
        //case STRING: return "STRING(" + attrVal.sval + ")";
        //case NUMBER: return "NUM(" + std::to_string(attrVal.ival) + ")";
       // case VAR: return "VAR(" + attrVal.sval + ")";
        //case FUN: return "FUN(" + attrVal.sval + ")";
        case '\n': return "newline";
        case CONT: return "CONT";
        case REM: return "REM";
        case BYE: return "BYE";
        case CMD: return "CMD";
        case CALL: return "CALL";
        case CHANGE: return "CHANGE";
        case CLS: return "CLS";
        case DATA: return "DATA";
        case END: return "END";
        case DEF: return "DEF";
        case EXIT: return "EXIT";
        case FOR: return "FOR";
        case TO: return "TO";
        case GOSUB: return "GOSUB";
        case OF: return "OF";
        case INPUT: return "INPUT";
        case THEN: return "THEN";
        case IF: return "IF";
        case GOTO: return "GOTO";
        case LET: return "LET";
        case NEXT: return "NEXT";
        case NEW: return "NEW";
        case ON: return "ON";
        case OPTION: return "OPTION";
        case BASE: return "BASE";
        case POKE: return "POKE";
        case POP: return "POP";
        case PRINT: return "PRINT";
        case USING: return "USING";
        case RANDOMIZE: return "RANDOMIZE";
        case READ: return "READ";
        case RESTORE: return "RESTORE";
        case RETURN: return "RETURN";
        case STOP: return "STOP";
        case SYS: return "SYS";
        case TIME_STR: return "TIME_STR";
        case VARLIST: return "VARLIST";
        case WAIT: return "WAIT";
        case AND: return "AND";
        case OR: return "OR";
        case CMP_LE: return "CMP_LE";
        case CMP_GE: return "CMP_GE";
        case CMP_NE: return "CMP_NE";
        case CMP_HASH: return "CMP_HASH";
        case CMP_EQ: return "CMP_EQ";
        case NOT: return "NOT";
        case FRE: return "FRE";
        case RND: return "RND";
        case TIME: return "TIME";
        case ABS: return "ABS";
        case ATN: return "ATN";
        case CHR: return "CHR";
        case CLOG: return "CLOG";
        case COS: return "COS";
        case EXP: return "EXP";
        case FIX: return "FIX";
        case INT: return "INT";
        case LCASE: return "LCASE";
        case LEN: return "LEN";
        case LIN: return "LIN";
        case STR: return "STR";
        case LOG: return "LOG";
        case PEEK: return "PEEK";
        case SGN: return "SGN";
        case LEFT: return "LEFT";
        case RIGHT: return "RIGHT";
        case STRNG: return "STRNG";
        case MID: return "MID";
        case SEG: return "SEG";
        case SUBSTR: return "SUBSTR";
        case VARIABLE_NAME: return "VARIABLE_NAME";
        case DOUBLE: return "DOUBLE";
        case SINGLE: return "SINGLE";
        case INTEGER: return "INTEGER";
        case BANGREM: return "BANGREM";
        case CLEAR: return "CLEAR";
        case CLR: return "CLR";
        case DIM: return "DIM";
        case GET: return "GET";
        case LIST: return "LIST";
        case STEP: return "STEP";
        case OPEN: return "OPEN";
        case CLOSE: return "CLOSE";
        case STATUS: return "STATUS";
        case PRINT_FILE: return "PRINT_FILE";
        case INPUT_FILE: return "INPUT_FILE";
        case GET_FILE: return "GET_FILE";
        case PUT_FILE: return "PUT_FILE";
        case RUN: return "RUN";
        case SIN: return "SIN";
        case TAN: return "TAN";
        case SQR: return "SQR";
        case FRAC: return "FRAC";
        case CINT: return "CINT";
        case CSNG: return "CSNG";
        case CDBL: return "CDBL";
        case ASC: return "ASC";
        case VAL: return "VAL";
        case XOR: return "XOR";
        case SPC: return "SPC";
        case TAB: return "TAB";
        case POS: return "POS";
        case USR: return "USR";
        case DEFSTR: return "DEFSTR";
        case DEFINT: return "DEFINT";
        case DEFSNG: return "DEFSNG";
        case DEFDBL: return "DEFDBL";
        case CONVERT: return "CONVERT";
        case UCASE: return "UCASE";
        case UMINUS: return "UMINUS";
        case UPLUS: return "UPLUS";
        default:
            if (token >= 32 && token < 127)
                return std::string(1, static_cast<char>(token));
            else
                return "UNKNOWN_TOKEN(" + std::to_string(token) + ")";
    }
}
