#include "common.h"

int is_identifier(CompilerMemory *cm);
void str_literals(CompilerMemory *cm);
int is_digit(int c);
void string(CompilerMemory *cm);
void char_literal(CompilerMemory *cm);

int peek(CompilerMemory *cm) {
	IncludeContext *s = cm->include + cm->include_index - 1;
	int len = s->len;
	int pos = s->i;
	return pos < len ? cm->source[pos] : EOF;
}

void advance(CompilerMemory *cm) {
	IncludeContext *s = cm->include + cm->include_index - 1;
	s->i++;
}

void pop_include(CompilerMemory *cm) {
	
	cm->include_index--;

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
			
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = PLUS_EQU;
			
		}
		else {
			cm->t.type= PLUS;
							
		}
		break;
	
	case '-':
		advance(cm);
		if (peek(cm) == '-') {
			advance(cm); // consume
			cm->t.type = MINUS_MINUS;
		
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = MINUS_EQU;
			
		}
		else if (peek(cm) == '>') {
			advance(cm);
			cm->t.type = ARROW;
			
		}
		else {
			cm->t.type = MINUS;
			
		}
		break;
	
	case '=':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= CMP;
			
		}
		else {			
			cm->t.type = ASSIGN;
			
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
		else if (peek(cm) == '|') {
			advance(cm); // consume
			cm->t.type = LOGICAL_OR;
			
		}
		else {
			cm->t.type = OR;
			
		}
		break;
	
	case '!':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = NOT_CMP;
		} 
		else {
			cm->t.type = NOT;
			
		}
		break;
	
	case '&':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = AND_EQU;
			
		}
		else if (peek(cm) == '&') {
			advance(cm); // consume
			cm->t.type = LOGICAL_AND;
			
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
			printf(COLOR_ACADEMIC("Invalid operator \"..\"\n"));
			print_line(cm);
			exit(1);				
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
			string(cm);
			break;
		case FILE_MOD:
			filename(cm);
			break;
		};		
		break;

	case '\'':
		advance(cm);
		cm->t.type = CHAR_LITERAL;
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
			
			
		}		
		break;
	}
	
}
















