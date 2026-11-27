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
		advance();
		if (peek() == '=') {
			advance();
			t->type = MOD_EQU;
		}
		else {
			t->type = MOD;
		}
		break;
	
	case '?':
		advance();
		t->type = QUESTION;
		break;		
	case '\n':
		FileReader.last_line = FileReader.pos;
		FileReader.line++;
		Token.type = NEW_LINE; /* token type for preprocessor parser */
		advance();
		break;	
	case '#':
		advance();
		if (peek() == '#') {
			advance();
			Token.type = CONCAT;
		}		
		Token.type = SHARP;
		break;	
	case '^':
		advance();
		if (peek() == '=') {
			advance(); // consume
			Token.type = XOR_EQU;
		}
		else {
			Token.type = XOR;
		}
		break;	
	case '|':
		advance();
		if (peek() == '=') {
			advance(); // consume
			Token.type = OR_EQU;
		}
		else {
			Token.type = OR;
		}
		break;
	case '&':
		advance();
		if (peek() == '=') {
			advance(); // consume
			Token.type = AND_EQU;
		}
		else {
			Token.type = AND;
		}
		break;	
	case '*':
		advance();
		if (peek() == '=') {
			advance(); // consume
			Token.type = MUL_EQU;
		}
		else {
			Token.type = MUL;
		}
		break;
	case '/':
		advance();
		if (peek() == '=') {
			advance(); // consume
			Token.type = DIV_EQU;
		}
		else {
			Token.type = DIV;
		}
		break;	
	case '>':
		advance();
		if (peek() == '>') {
			advance(); // consume
			if (peek() == '=') {
				advance();
				Token.type = SHIFTR_EQU;
			}
			else {
				Token.type = SHIFTR;
			}
		}
		else if (peek() == '=') {
			advance(); // consume
			Token.type = GT_EQU;
		}
		else {
			Token.type = GT;
		}
		break;
	
	case '.':
		advance(cm);		
		if (peek() != '.') {
			Token.type = DOT;
			break;
		}
		advance(cm);
		if (peek() != '.') {
			
			exit_compiler();			
		}
		advance(cm);
		Token.type = THREE_DOT;
		break;
		
	case '<':
		advance();
		if (peek() == '<') {
			advance(); // consume
			if (peek() == '=') {
				advance();
				Token.type = SHIFTL_EQU;
			}
			else {
				Token.type = SHIFTL;
			}
		}
		else if (peek() == '=') {
			advance(); // consume
			Token.type = LT_EQU;
		}
		else {
			Token.type = LT;
		}
		break;
	
	case '"':
		advance();
		switch (Token.state) {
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
		if (is_digit(peek())) {
			number();
		}	
		else if (is_identifier(s)) {
			str_literals(s,t);
		}
		else {

			exit_compiler();
		}		
		break;
	}
	
	if (peek(s) == EOF) {
		

	}

}
















