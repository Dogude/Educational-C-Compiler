/* Heap managed memory approach */

typedef struct Vector {
	void *head;
	int size;
	int capacity;		
} Vector ;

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

