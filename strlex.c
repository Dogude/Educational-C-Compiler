#include "common.h"

int peek(CompilerMemory *cm)
void advance(CompilerMemory *cm);

int is_digit(int c) {
	return c >= '0' && c <= '9';
}

void invalid_byte(CompilerMemory *cm) {
	printf(COLOR_ERROR "Invalid character in source code\n" COLOR_RESET);	
	print_line(cm);
	printf();
	exit_compiler(cm);
	
}

unsigned int codepoint(CompilerMemory *cm) {

	unsigned int cp;
	int c = peek(cm); 

	if ((c & 0x80) == 0x00) {	
		cp = c;
	}
	else if ((c & 0xE0) == 0xC0) {		
		int c2 = peek(cm);
		advance(cm);
		if (c2 == EOF) invalid_byte(cm);
		cp = ((c & 0x1F) << 6) | (c2 & 0x3F);
	}	
	else if ((c & 0xF0) == 0xE0) {
		int c2 = peek(cm);
		advance(cm);
		int c3 = peek(cm);
		advance(cm);
		if (c2 == EOF || c3 == EOF)  invalid_byte(cm);
		cp = ((c & 0x0F) << 12) |
			((c2 & 0x3F) << 6) |
			(c3 & 0x3F);
	}
	else if ((c & 0xF8) == 0xF0) {
		int c2 = peek(cm);
		advance(cm);
		int c3 = peek(cm);
		advance(cm);	
		int c4 = peek(cm);
		advance(cm);
		if (c2 == EOF || c3 == EOF || c4 == EOF)  invalid_byte(cm);
		cp = ((c & 0x07) << 18) |
			((c2 & 0x3F) << 12) |
			((c3 & 0x3F) << 6) |
			(c4 & 0x3F);
	}
	return cp;
}

int is_identifier(CompilerMemory *cm) {

	unsigned int cp = codepoint(cm);

	if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || cp == '_') {
		return 1;
	}

	if (cp < 0x80) return 0;

	if (cp >= 0x2600 && cp <= 0x27BF) return 0; 
	if (cp >= 0x1F000 && cp <= 0x1FFFF) return 0; 
	if (cp >= 0xD800 && cp <= 0xDFFF) return 0; 
	if (cp >= 0xFE00 && cp <= 0xFE0F) return 0;

	if (cp <= 0x10FFFF) {
		return 1;
	}

	return 0;
}

int is_identifier_continue(CompilerMemory *cm) {
	
	if (peek(cm) >= '0' && peek(cm) <= '9') return 1;
	return is_identifier(cm);

}

int is_xdigit(int c) {
	return (c >= 'a' && c <= 'f') ||
		(c >= 'A' && c <= 'F') ||
		(c >= '0' && c <= '9');
}

void check_keyword(CompilerMemory *cm) {
	

}

unsigned int encode_utf16_val(unsigned int cp) {
	
	if (cp <= 0xFFFF) {	
		return cp;
	}
	else {
		unsigned int v = cp - 0x10000;
		uint16_t a = (uint16_t)(0xD800 + (v >> 10));
		uint16_t b = (uint16_t)(0xDC00 + (v & 0x3FF));
		unsigned int val = a | b << 16;
		return val;
	}
}

void name(CompilerMemory *cm) {
		
	while (is_identifier_continue()) {
		if (ctx.len >= MAX_NAME_LEN - 1) {
			printf(COLOR_ACADEMIC "Identifier(Name) length can not exceed %d characters\n" COLOR_RESET,MAX_NAME_LEN);

			exit_compiler();
		}
		name_buf[ctx.len++] = peek();
		advance();
	}
		
	name_buf[ctx.len] = '\0';
	
	check_keyword(t);

}

// handle utf8 to data segment
void string(CompilerMemory *cm) {

	Token.index = 0;
	int c = peek(cm);
	while (c != "\"" && Token.index < MAX_STR_LEN) {	
		write_to_data(c);
		Token.index++;
		advance();
		c = peek();	
	}
}
	
void filename(CompilerMemory *cm) {
	
	Token.index = 0;
	int c = peek();
	
	while (c != '\n' && c != '"' && Token.index < FILE_LEN) {			
		Token.lexeme[Token.index++] = c;
		advance();
		c = peek();
		if (c == '\\') {
			Token.lexeme[Token.index] = c;
			advance();
			if (peek() == '\n')
				advance();
			else
				Token.index++;
		}
	}
	 
	if (c != '"') {

		exit_compiler();

	}
	
	advance();
	Token.lexeme[Token.index] = '\0';
	Token.type = FILE_STR;

}

void char32_literal(CompilerMemory *cm) {

	Token.index = 0;
	int c = peek();
	
}

void char32_string(CompilerMemory *cm) {


}

void char16_literal(CompilerMemory *cm) {


}

void char16_string(CompilerMemory *cm) {


}

void wide_string(CompilerMemory *cm) {
	
	
}


void char_literal(CompilerMemory *cm) {



}

void wide_char(CompilerMemory *cm) {



}

void u_literals(CompilerMemory *cm) {
	
	enum { INITAL , UTF8 };
	int u_state = INITAL; // base case
	
	while (1) {
		switch (u_state) {

		case INITAL:
			switch (peek(cm)) {
			case '"':
				advance(cm);
				char16_string(cm);
				return;
			case '\'':
				advance(cm);
				char16_literal(cm);
				return;
			case '8':
				u_state = UTF8;
				break;
			default:
				Token.lexeme[Token.index++] = peek(cm);
				advance(cm);
				name(cm);
				return;
			};
			break;

		case UTF8:
			switch (peek(cm)) {
			case '"':
				advance(cm);
				Token.type = UTF8_STR;
				string(cm); // both "" and u8"" are utf8 strings
				return;
			case '\'':
				Token.type = UTF8_LITERAL;
				char_literal(cm); // both ' ' and u8' ' are utf8 char literals
				return;
			default:
				Token.lexeme[Token.index++] = peek(cm);
				advance(cm);
				name(cm);
				return;
			};
			break;
		};

	} // end while

}

// may be continue as identifier
void str_literals(IncludeContext * s , Token * t) {

	Token.index = 0;
		
	switch (peek()) {
	
	case 'L':
		Token.lexeme[Token.index++] = peek();
		advance();
		if (peek() == '"') {
			advance();
			wide_string();
		}
		else if (peek() == '\'') {
			advance();
			wide_char();
		}
		else {
			name();
		}
		break;
	
	case 'u':
		Token.lexeme[Token.index++] = peek();
		advance();
		u_literals();
		break;
	
	case 'U':
		Token.lexeme[Token.index++] = peek();
		advance();
		if (peek() == '"') {
			advance();
			char32_string();
		}
		else if (peek() == '\'') {
			advance();
			char32_literal();
		}
		else {
			name();
		}
		break;
	
	default:
		name();
		break;
	
	};
	
}