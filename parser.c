#include "common.h"

void lexer(CompilerMemory *cm);

void push_include(CompilerMemory *cm, const char *file) {
	
	if(cm->include_index >= 4 * 1024) {
		printf(COLOR_ACADEMIC("Error : Max allowed included should be 4096 \n"));
		exit(1);
	}
	
	if(strlen(file) >= 128) {
		printf(COLOR_ACADEMIC("Error : Max file path length should be : 128 \n"));
		exit(1);
	}
	
	FILE *f = fopen(file, "rb");
	if(!f) {
		printf(COLOR_ACADEMIC("Error : Can not open file : %s \n"));
		exit(1);
	}

	fseek(f, 0, SEEK_END);
	int size = ftell(f);	
	
	if(size >= 512 * 1024) {
		printf(COLOR_ACADEMIC("Error : Max allowed file size should be 512KB \n"));	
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

int hash_function(const unsigned char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % (16 * 1024); 
}

void parser(const char *main) {
	
	CompilerMemory cm = {0};
	push_include(&cm,main);	
	int index;
	
	while(1) {
		lexer(&cm);
		printf("%d\t",cm.t.type);
	}
		
	
}