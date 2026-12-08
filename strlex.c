#include "common.h"

int peek(CompilerMemory *cm)
void advance(CompilerMemory *cm);

void invalid_byte(CompilerMemory *cm) {
	printf(COLOR_ACADEMIC("Invalid character in source file\n"));	
	print_line(cm);
	printf(COLOR_INFO("Source file encoding should be UTF8\n"));	
	exit(1);
}

unsigned int codepoint(CompilerMemory *cm) {
	
	unsigned int cp;	
	IncludeContext *cx = cm->include + cm->include_index - 1; 
	int len = cx->len;
	int pos = cx->i;
	int c = pos + 0 < len ? cm->source[pos + 0] : EOF;
	
	if ((c & 0x80) == 0x00) {	
		cp = c;
	} else if ((c & 0xE0) == 0xC0) {		
		int c2 = pos + 1 < len ? cm->source[pos+1] : EOF;
		if (c2 == EOF)
			invalid_byte(cm);
		cp = ((c & 0x1F) << 6) | (c2 & 0x3F);
	} else if ((c & 0xF0) == 0xE0) {
		int c2 = pos + 1 < len ? cm->source[pos+1] : EOF;
		int c3 = pos + 2 < len ? cm->source[pos+2] : EOF;
		if (c2 == EOF || c3 == EOF)
			invalid_byte(cm);
		cp = ((c & 0x0F) << 12) |
			((c2 & 0x3F) << 6) |
			(c3 & 0x3F);
	} else if ((c & 0xF8) == 0xF0) {
		int c2 = pos + 1 < len ? cm->source[pos+1] : EOF;
		int c3 = pos + 2 < len ? cm->source[pos+2] : EOF;
		int c4 = pos + 3 < len ? cm->source[pos+3] : EOF;
		if (c2 == EOF || c3 == EOF || c4 == EOF)
			invalid_byte(cm);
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

void check_keyword(CompilerMemory *cm) {
	
	
	
}

void name(CompilerMemory *cm) {
		
		
}

// handle utf8 to data segment
void string(CompilerMemory *cm) {
	
	
}
	
void filename(CompilerMemory *cm) {
	
	

}

void char32_literal(CompilerMemory *cm) {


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
	
	if (peek(cm) == '"') {
		char16_string(cm);	
	} else if(peek(cm) == '\'') {
		char16_literal(cm);
	} else if (peek(cm) == '8') {
		cm->names[cm->iname++] = peek(cm);		
		advance(cm);
		if (peek(cm) == '"') { 
			advance(cm);
			string(cm);
		} else if(peek(cm) == '\'') {
			advance(cm);
			char_literal(cm);		
		} else {
			cm->names[cm->iname++] = peek(cm);
			name(cm);
		}	
	}
	
}

void str_literals(CompilerMemory *cm) {
	
	if(peek(cm) == 'L') {
		cm->names[cm->iname++] = peek(cm);
		advance(cm);
		if(peek(cm) == '"') {
			advance(cm);	
			wide_string(cm);
		} else if(peek(cm) == '\'') {
			advance(cm);	
			wide_char(cm);
		} else {
			cm->names[cm->iname++] = peek(cm);
			name(cm);
		}
		
	} else if(peek(cm) == 'u') {
		cm->names[cm->iname++] = peek(cm);
		advance(cm);	
		u_literals(cm);
	} else if (peek(cm) == 'U') {
		cm->names[cm->iname++] = peek(cm);
		advance(cm);
		if(peek(cm) == '"') {
			advance(cm);	
			char32_string(cm);
		} else if(peek(cm) == '\'') {
			advance(cm);	
			char32_literal(cm);
		} else {
			cm->names[cm->iname++] = peek(cm);
			name(cm);
		}
		
	} else {
		name(cm);
	}

}