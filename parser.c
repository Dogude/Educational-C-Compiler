#include "common.h"

void lexer(CompilerMemory *cm);

void push_include(CompilerMemory *cm, const char *file) {
	
	if(cm->include_index >= 4 * 1024) {
		printf(COLOR_ACADEMIC("Error : Max allowed included file limit is 4096\n"));
		exit(1);
	}
	
	FILE *f = fopen(file, "rb");
	if(!f){
		printf(COLOR_ACADEMIC("Can not open file : %s\n"));
		exit(1);
	}

	fseek(f, 0, SEEK_END);
	int size = ftell(f);	
	
	if(size >= 512 * 1024) {
		printf(COLOR_ACADEMIC("Error : Max allowed file size is 512KB\n"));	
		exit(1);
	}
	
	fseek(f, 0, 0);
	fread(cm->source,1,size,f);
	fclose(f);
	
	IncludeContext *c = cm->include + cm->include_index++; 

	strcpy(c->filename,file);	
	c->i = 0;
	c->last_line = 0;
	c->line = 1;
	c->len = size;
	
}

int hash_function(CompilerMemory *cm, const unsigned char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % 16 * 1024; 
}

void parser(const char *main) {
	
	CompilerMemory cm = {0};
	push_include(&cm,main);
	cm.parser_state = START;
	cm.lexer_state = STR_MOD;
	
	switch (cm.parser_state) {

	case START:
		start(&cm);
		break;

	case PREPROCESSOR:
		preprocessor(&cm);
		break;

	case EMBED_DIRECTIVE:
		embed_directive(&cm);
		break;

	case PRAGMA_DIRECTIVE:
		pragma_directive(&cm);
		break;

	default:
		break;
	}
	
}