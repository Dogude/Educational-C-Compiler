/* Heap managed memory approach */

typedef struct Vector {
	void *head;
	int size;
	int capacity;		
} Vector ;

void push(Vector *v , void *target , int ob_size, int cap) {

	char *ptr = v->head;
	int size = v->size;
	int capacity = v->capacity;
	
	if(!ptr) {	
		void *p = malloc(cap * ob_size);	
		if(!p) {
			
			exit_compiler();
		}	
		memcpy(p, target, ob_size);	
		v->head = p;
		v->size = 1;
		v->capacity = cap;	
	}
	else if(size < capacity) {		
		memcpy(ptr + (size * ob_size), target, ob_size);
		v->size++;			
	} 
	else {	
		int new_cap = capacity * 2;
		void *p = realloc(ptr ,new_cap * ob_size);
		if(!p) {
			
			exit_compiler();			
		}	
		v->head = p;
		ptr = v->head;
		memcpy(ptr + (size * ob_size), target, ob_size);
		v->capacity = new_cap;		
		v->size++;		
	}

}

void pop(Vector *v) { 
	
	v->size-- ;	

}

void * get(Vector *v , int s , int i ) {

	char *base = v->head;
	return base + i * s ; 

}

void exit_compiler(CompilerMemory *cm)  {
	
	free(cm->token.head);		
	free(cm->opcode.head);		
	free(cm->data.head);		
	free(cm->symbol.head);		
	free(cm->id.head);		
	while(pop_include(cm));	 // pop_include returns integer
	free(cm->include.head);					
	exit(1);
}

enum Precedence {

    // L    
    PRECEDENCE_COMMA,
    // L

    // R
	PRECEDENCE_XOR_EQU = 1,
	PRECEDENCE_OR_EQU = 1,
	PRECEDENCE_AND_EQU = 1,
	PRECEDENCE_SHIFTR_EQU = 1,
    PRECEDENCE_SHIFTL_EQU = 1,
    PRECEDENCE_MUL_EQU = 1,
    PRECEDENCE_DIV_EQU = 1,
    PRECEDENCE_MOD_EQU = 1,
    PRECEDENCE_PLUS_EQU = 1, 
    PRECEDENCE_MINUS_EQU = 1,
    PRECEDENCE_ASSIGN = 1,
    PRECEDENCE_COLOMN = 6,
	PRECEDENCE_QUESTION = 6,
	// R

	// L
	PRECEDENCE_LOGICAL_OR = 7,
	PRECEDENCE_LOGICAL_AND = 8,
	PRECEDENCE_OR = 9,
	PRECEDENCE_XOR = 10,
	PRECEDENCE_AND = 11,
	PRECEDENCE_NOT_CMP = 12,
    PRECEDENCE_CMP = 12,
    PRECEDENCE_GT_EQU = 13,
    PRECEDENCE_GT = 13,
    PRECEDENCE_LT_EQU = 13,
	PRECEDENCE_LT = 13,  
    PRECEDENCE_SHIFTR = 14,	
	PRECEDENCE_SHIFTL = 14,
	PRECEDENCE_MINUS = 15,
    PRECEDENCE_PLUS = 15,
	PRECEDENCE_MOD = 16,
	PRECEDENCE_DIV = 16,
	PRECEDENCE_MUL = 16,	
	// L

	// R
	PRECEDENCE_ALIGNOF = 25,
	PRECEDENCE__ALIGNOF = 25,
	PRECEDENCE_SIZEOF = 25,	
	PRECEDENCE_INVERT = 25,		
	PRECEDENCE_NOT = 25,
	PRECEDENCE_UNARY_PLUS = 25,
	PRECEDENCE_UNARY_MINUS = 25,
	PRECEDENCE_DEREF = 25,
	PRECEDENCE_PRE_MINUS_MINUS = 25,
	PRECEDENCE_PRE_PLUS_PLUS = 25,
	// R
	
	// L
	PRECEDENCE_POST_MINUS_MINUS = 26,
	PRECEDENCE_POST_PLUS_PLUS = 26,
	PRECEDENCE_ARROW = 26,
	PRECEDENCE_DOT = 26,
	PRECEDENCE_OPEN_BRACKET =26 ,
	PRECEDENCE_CLOSET_BRACKET = 26,
	PRECEDENCE_OPEN_PAR = 26,
	PRECEDENCE_CLOSE_PAR = 26,
	// L

};