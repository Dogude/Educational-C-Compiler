#include "common.h"

void parser(const char *main);

// -Wl,--stack,6291456
int main(int argc , char **argv) {
	    
	parser(argv[1]);
		
	return 0;

}