#include "common.h"

int is_identifier(CompilerMemory *cm);
void str_literals(CompilerMemory *cm);
int is_digit(int c);
void string(CompilerMemory *cm);
void char_literal(CompilerMemory *cm);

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
	
	case ';':
	    advance(cm);
		cm->t.type = SEMICOLOMN;
		break;

	case '(':
		advance(cm); 
		cm->t.type = OPEN_PAR;
		break;
	
	case ')':
	    advance(cm);
		cm->t.type= CLOSE_PAR;
		break;
	
	case '[':
		advance(cm); 
		cm->t.type = OPEN_BRACKET;
		break;
	
	case ']':
	    advance(cm);
		cm->t.type= CLOSE_BRACKET;
		break;	
	
	case '+':
		advance(cm);
		if (peek(cm) == '+') {
			advance(cm);
			cm->t.type = PLUS_PLUS;
			cm->t.info.precedence = PRECEDENCE_PRE_PLUS_PLUS;
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = PLUS_EQU;
			cm->t.info.precedence = PRECEDENCE_PLUS_EQU;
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
		else if (peek(cm) == '>') {
			advance(cm);
			cm->t.type = ARROW;
			cm->t.info.precedence = PRECEDENCE_ARROW;
		}
		else {
			cm->t.type = MINUS;
			cm->t.info.precedence = PRECEDENCE_MINUS;
		}
		break;
	
	case '=':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= CMP;
			cm->t.info.precedence = PRECEDENCE_CMP;
		}
		else {			
			cm->t.type = ASSIGN;
			cm->t.info.precedence = PRECEDENCE_ASSIGN;
		}
		break;
	
	case '%':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= MOD_EQU;
			cm->t.info.precedence = PRECEDENCE_MOD_EQU;
		}
		else {
			cm->t.type= MOD;
			cm->t.info.precedence = PRECEDENCE_MOD;
		}
		break;
	
	case '?':
		advance(cm);
		cm->t.type = QUESTION;
		cm->t.info.precedence = PRECEDENCE_QUESTION;
		break;		
	
	case ':':
		advance(cm);
		cm->t.type = COLOMN;
		break;	
	
	case '~':
		advance(cm);
		cm->t.type = INVERT;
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
			cm->t.info.precedence = PRECEDENCE_XOR_EQU;
		}
		else {
			cm->t.type = XOR;
			cm->t.info.precedence = PRECEDENCE_XOR;
		}
		break;	
	
	case '|':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OR_EQU;
			cm->t.info.precedence = PRECEDENCE_OR_EQU;
		}
		else if (peek(cm) == '|') {
			advance(cm); // consume
			cm->t.type = LOGICAL_OR;
			cm->t.info.precedence = PRECEDENCE_LOGICAL_OR;
		}
		else {
			cm->t.type = OR;
			cm->t.info.precedence = PRECEDENCE_OR;
		}
		break;
	
	case '!':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = NOT_CMP;
			cm->t.info.precedence = PRECEDENCE_NOT_CMP;
		} 
		else {
			cm->t.type = NOT;
			cm->t.info.precedence = PRECEDENCE_NOT;
		}
		break;
	
	case '&':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = AND_EQU;
			cm->t.info.precedence = PRECEDENCE_AND_EQU;
		}
		else if (peek(cm) == '&') {
			advance(cm); // consume
			cm->t.type = LOGICAL_AND;
			cm->t.info.precedence = PRECEDENCE_LOGICAL_AND;
		}
		else {
			cm->t.type = AND;
			cm->t.info.precedence = PRECEDENCE_ AND;
		}
		break;
		
	case '*':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = MUL_EQU;
			cm->t.info.precedence = PRECEDENCE_MUL_EQU;
		}
		else {
			cm->t.type = MUL;
			cm->t.info.precedence = PRECEDENCE_MUL;
		}
		break;
		
	case '/':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = DIV_EQU;
			cm->t.info.precedence = PRECEDENCE_DIV_EQU;
		}
		else {
			cm->t.type = DIV;
			cm->t.info.precedence = PRECEDENCE_DIV;
		}
		break;
		
	case '>':
		advance(cm);
		if (peek(cm) == '>') {
			advance(cm); // consume
			if (peek(cm) == '=') {
				advance(cm);
				cm->t.type = SHIFTR_EQU;
				cm->t.info.precedence = PRECEDENCE_SHIFTR_EQU;
			}
			else {
				cm->t.type = SHIFTR;
				cm->t.info.precedence = PRECEDENCE_SHIFTR;
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = GT_EQU;
			cm->t.info.precedence = PRECEDENCE_GT_EQU;
		}
		else {
			cm->t.type = GT;
			cm->t.info.precedence = PRECEDENCE_GT;
		}
		break;
	
	case '.':
		advance(cm);		
		if (peek(cm) != '.') {
			cm->t.type = DOT;
			cm->t.info.precedence = PRECEDENCE_DOT;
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
				cm->t.info.precedence = PRECEDENCE_SHIFTL_EQU;
			}
			else {
				cm->t.type = SHIFTL;
				cm->t.info.precedence = PRECEDENCE_SHIFTL;
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = LT_EQU;
			cm->t.info.precedence = PRECEDENCE_LT_EQU;
		}
		else {
			cm->t.type = LT;
			cm->t.info.precedence = PRECEDENCE_LT;
		}
		break;
	
	case '"':
		advance(cm);
		switch (cm->lexer_state) {
		case STR_MOD:
			string(cm);
			break;
		case FILE_MOD:
			file_str(cm);
			break;
		};		
		break;

	case '\'':
		advance(cm);
		cm->t.type= CHAR_LITERAL;
		char_literal(cm);	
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
















