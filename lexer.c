#include "common.h"

int is_identifier(CompilerMemory *cm);
void str_literals(CompilerMemory *cm);
int is_digit(int c);

int peek(CompilerMemory *cm) {
	IncludeContext *s = cm->include.head;
	int i = cm->include.size - 1;
	s = s + i;
	int len = s->len;
	int pos = s->fpos;
	return pos < len ? s->source[pos] : EOF;
}

void advance(CompilerMemory *cm) {
	IncludeContext *s = cm->include.head;
	int i = cm->include.size - 1;
	s = s + i;
	s->fpos++;
}

int pop_include(CompilerMemory *cm) {	
	
	if(cm->include.size == 0) {
		return 0;
	}
	IncludeContext *s = cm->include.head;
	int i = cm->include.size - 1;
	s = s + i;
	free(s->source);  // release file byte array	
	cm->include.size--;
	
	return 1;
}

void lexer(CompilerMemory *cm) {

	switch (peek(cm)) {
	case ',':
	    advance(cm);
		cm->t.type = COMMA;
		break;
	case '(':
		advance(cm); 
		cm->t.type = OPEN_PAR;
		break;
	case ')':
	    advance(cm);
		cm->t.type= CLOSE_PAR;
		break;
	case '+':
		advance(cm);
		if (peek(cm) == '+') {
			advance(cm);
			cm->t.type = PLUS_PLUS;
			cm->t.info.precedence = PRECEDENCE_PRE_PLUS_PLUS;
		}
		else {
			cm->t.type= PLUS;
			cm->t.info.precedence = PRECEDENCE_PLUS;					
		}
		break;
	case '-':
		advance(cm);
		if (peek(cm) == '-') {
			advance(cm); // consume
			cm->t.type = MINUS_MINUS;
			cm->t.info.precedence = PRECEDENCE_PRE_MINUS_MINUS;
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = MINUS_EQU;
			cm->t.info.precedence = PRECEDENCE_MINUS_EQU;
		}
		else {
			cm->t.type = MINUS;
			cm->t.info.precedence = PRECEDENCE_MINUS;
		}
		break;
	
	case '%':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= MOD_EQU;
		}
		else {
			cm->t.type= MOD;
		}
		break;
	
	case '?':
		advance(cm);
		cm->t.type = QUESTION;
		break;		
	
	case '\n':
		FileReader.last_line = FileReader.pos;
		FileReader.line++;
		Token.type = NEW_LINE; /* token type for preprocessor parser */
		advance();
		break;	
	
	case '#':
		advance(cm);
		if (peek(cm) == '#') {
			advance(cm);
			cm->t.type = CONCAT;
		}		
		cm->t.type = SHARP;
		break;	
	
	case '^':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = XOR_EQU;
		}
		else {
			cm->t.type = XOR;
		}
		break;	
	
	case '|':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OR_EQU;
		}
		else {
			cm->t.type = OR;
		}
		break;
	
	case '&':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = AND_EQU;
		}
		else {
			cm->t.type = AND;
		}
		break;
		
	case '*':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = MUL_EQU;
		}
		else {
			cm->t.type = MUL;
		}
		break;
		
	case '/':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = DIV_EQU;
		}
		else {
			cm->t.type = DIV;
		}
		break;
		
	case '>':
		advance(cm);
		if (peek(cm) == '>') {
			advance(cm); // consume
			if (peek(cm) == '=') {
				advance(cm);
				cm->t.type = SHIFTR_EQU;
			}
			else {
				cm->t.type = SHIFTR;
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = GT_EQU;
		}
		else {
			cm->t.type = GT;
		}
		break;
	
	case '.':
		advance(cm);		
		if (peek(cm) != '.') {
			cm->t.type = DOT;
			break;
		}
		advance(cm);
		if (peek(cm) != '.') {
			
			exit_compiler(cm);			
		}
		advance(cm);
		cm->t.type = THREE_DOT;
		break;
		
	case '<':
		advance(cm);
		if (peek(cm) == '<') {
			advance(cm); // consume
			if (peek(cm) == '=') {
				advance(cm);
				cm->t.type = SHIFTL_EQU;
			}
			else {
				cm->t.type = SHIFTL;
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = LT_EQU;
		}
		else {
			cm->t.type = LT;
		}
		break;
	
	case '"':
		advance(cm);
		switch (cm->lexer_state) {
		case STR_MOD:
			string();
			break;
		case FILE_MOD:
			file_str();
			break;
		};		
		break;

	case '\'':
		advance();
		Token.type = CHAR_LITERAL;
		char_literal();	
		break;
	default:
		if (is_digit(peek(cm))) {
			number(cm);
		}	
		else if (is_identifier(peek(cm))) {
			str_literals(cm);
		}
		else if (peek(cm) == EOF) {
			pop_include(cm);	
		}
		else {
			
			exit_compiler();
		}		
		break;
	}
	
}
















