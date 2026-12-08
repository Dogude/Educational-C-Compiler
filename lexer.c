#include "common.h"

int is_identifier(CompilerMemory *cm);
void str_literals(CompilerMemory *cm);
int is_digit(int c);
void string(CompilerMemory *cm);
void char_literal(CompilerMemory *cm);
void number(CompilerMemory *cm);

int peek(CompilerMemory *cm) {
	IncludeContext *s = cm->include + cm->include_index - 1;
	int len = s->len;
	int pos = s->i;
	return pos < len ? cm->source[pos] : EOF;
}

void advance(CompilerMemory *cm) {
	
	IncludeContext *s = cm->include + cm->include_index - 1;
	
	int c = peek(cm);
	
	if ((c & 0x80) == 0x00) {	
		s->i++;
	} else if ((c & 0xE0) == 0xC0) {		
		s->i += 2;
	} else if ((c & 0xF0) == 0xE0) {
		s->i += 3;
	} else if ((c & 0xF8) == 0xF0) {
		s->i += 4;
	}
	
}

void pop_include(CompilerMemory *cm) {
	
	cm->include_index--;
	
	if(cm->include_index == 0) {
		exit(1);
	}
	
	IncludeContext *s = cm->include + cm->include_index - 1;
	
	FILE *f = fopen(s->filename,"rb");
	
	if(!f) {
		printf(COLOR_ACADEMIC("Error : File can not open %s"), s->filename);
		exit(1);
	}	
	
	fseek(f, 0, SEEK_END);
	int size = ftell(f);
	if(size >= 512 * 1024) {
		printf(COLOR_ACADEMIC("Error : Max allowed file size should be 512KB \n"));	
		exit(1);
	}
	
	fseek(f,0,s->i);
	int i = s->i;
	fread(cm->source,1, size - i,f);
	fclose(f);
	
}

void lexer(CompilerMemory *cm) {
	
	switch (peek(cm)) {
	case ',':
	    advance(cm);
		cm->t.type = OPERATOR_COMMA;
		break;
	
	case ';':
	    advance(cm);
		cm->t.type = OPERATOR_SEMICOLOMN;
		break;

	case '(':
		advance(cm); 
		cm->t.type = OPERATOR_OPEN_PAR;
		break;
	
	case ')':
	    advance(cm);
		cm->t.type= OPERATOR_CLOSE_PAR;
		break;
	
	case '[':
		advance(cm); 
		cm->t.type = OPERATOR_OPEN_BRACKET;
		break;
	
	case ']':
	    advance(cm);
		cm->t.type= OPERATOR_CLOSE_BRACKET;
		break;	
	
	case '+':
		advance(cm);
		if (peek(cm) == '+') {
			advance(cm);
			cm->t.type = OPERATOR_PLUS_PLUS;
			
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = OPERATOR_PLUS_EQU;
			
		}
		else {
			cm->t.type= OPERATOR_PLUS;					
		}
		break;
	
	case '-':
		advance(cm);
		if (peek(cm) == '-') {
			advance(cm); // consume
			cm->t.type = OPERATOR_MINUS_MINUS;
		
		}
		else if (peek(cm) == '=') {
			advance(cm);
			cm->t.type = OPERATOR_MINUS_EQU;
			
		}
		else if (peek(cm) == '>') {
			advance(cm);
			cm->t.type = OPERATOR_ARROW;
			
		}
		else {
			cm->t.type = OPERATOR_MINUS;
			
		}
		break;
	
	case '=':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= OPERATOR_CMP;
			
		}
		else {			
			cm->t.type = OPERATOR_ASSIGN;
			
		}
		break;
	
	case '%':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm);
			cm->t.type= OPERATOR_MOD_EQU;		
		}
		else {
			cm->t.type= OPERATOR_MOD;
			
		}
		break;
	
	case '?':
		advance(cm);
		cm->t.type = OPERATOR_QUESTION;
		break;		
	
	case ':':
		advance(cm);
		cm->t.type = OPERATOR_COLOMN;
		break;	
	
	case '~':
		advance(cm);
		cm->t.type = OPERATOR_INVERT;
		break;	
	
	case '\n': {
		IncludeContext *s = cm->include + cm->include_index - 1
		s->last_line = s->i;
		s->line++;		
		cm->t.type = TOKEN_NEW_LINE; /* token type for preprocessor parser */
		advance(cm);
		break;	
	}
	
	case '#':
		advance(cm);
		if (peek(cm) == '#') {
			advance(cm);
			cm->t.type = PREPROCESSOR_CONCAT;
		}		
		cm->t.type = PREPROCESSOR_SHARP;
		break;	
	
	case '^':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_XOR_EQU;
			
		}
		else {
			cm->t.type = OPERATOR_XOR;	
		}
		break;	
	
	case '|':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_OR_EQU;
			
		}
		else if (peek(cm) == '|') {
			advance(cm); // consume
			cm->t.type = OPERATOR_LOGICAL_OR;
			
		}
		else {
			cm->t.type = OPERATOR_OR;
			
		}
		break;
	
	case '!':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_NOT_CMP;
		} 
		else {
			cm->t.type = OPERATOR_NOT;
			
		}
		break;
	
	case '&':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_AND_EQU;
			
		}
		else if (peek(cm) == '&') {
			advance(cm); // consume
			cm->t.type = OPERATOR_LOGICAL_AND;
			
		}
		else {
			cm->t.type = OPERATOR_AND;
			
		}
		break;
		
	case '*':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_MUL_EQU;
			
		}
		else {
			cm->t.type = OPERATOR_MUL;	
		}
		break;
		
	case '/':
		advance(cm);
		if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_DIV_EQU;
		}
		else {
			cm->t.type = OPERATOR_DIV;
		}
		break;
		
	case '>':
		advance(cm);
		if (peek(cm) == '>') {
			advance(cm); // consume
			if (peek(cm) == '=') {
				advance(cm);
				cm->t.type = OPERATOR_SHIFTR_EQU;
			}
			else {
				cm->t.type = OPERATOR_SHIFTR;
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_GT_EQU;
		}
		else {
			cm->t.type = OPERATOR_GT;
		}
		break;
	
	case '.':
		advance(cm);		
		if (peek(cm) != '.') {
			cm->t.type = OPERATOR_DOT;
			break;
		}
		advance(cm);
		if (peek(cm) != '.') {			
			printf(COLOR_ACADEMIC("Invalid operator \"..\"\n"));
			print_line(cm);
			exit(1);				
		}
		advance(cm);
		cm->t.type = INSTRUCT_THREE_DOT;
		break;
		
	case '<':
		advance(cm);
		if (peek(cm) == '<') {
			advance(cm); // consume
			if (peek(cm) == '=') {
				advance(cm);
				cm->t.type = OPERATOR_SHIFTL_EQU;
			}
			else {
				cm->t.type = OPERATOR_SHIFTL;				
			}
		}
		else if (peek(cm) == '=') {
			advance(cm); // consume
			cm->t.type = OPERATOR_LT_EQU;		
		}
		else {
			cm->t.type = OPERATOR_LT;			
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
			cm->iname = 0;
			number(cm);
		} else if (is_identifier(cm)) {
			cm->iname = 0;
			str_literals(cm);
		} else if (peek(cm) == EOF) {
			cm->t.type = EOF;
		} else {		
			printf(COLOR_ACADEMIC("Invalid character in source file\n"));
			print_line(cm);
			exit(1);
		}
		break;
	}
	
}
















