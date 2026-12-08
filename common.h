#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#define COLOR_INFO(msg)      "\033[94m" msg "\033[0m"  
#define COLOR_ACADEMIC(msg)  "\033[95m" msg "\033[0m"  
   
typedef enum Type {

	IDENTIFIER = 1,
	STR,
	UTF8_STR,
	CHAR16_STR,	
	CHAR32_STR,
	CHAR_LITERAL,
	UTF8_LITERAL,	
	CHAR16_LITERAL,	
	CHAR32_LITERAL,
	ULL_LITERAL,
	LL_LITERAL,
	UL_LITERAL,
	L_LITERAL,
	U_LITERAL,
	INTEGER_LITERAL,
	DOUBLE_LITERAL,
	FLOAT_LITERAL,
	LONG_DOUBLE_LITERAL,
	
	PREPROCESSOR_DEFINE,
	PREPROCESSOR_INCLUDE, PREPROCESSOR_FILE_STR,
	PREPROCESSOR_IFNDEF,
	PREPROCESSOR_IFDEF,
	PREPROCESSOR_ELIF,
	PREPROCESSOR_ENDIF,
	PREPROCESSOR_ELIFDEF,
	PREPROCESSOR_ELIFNDEF,
	PREPROCESSOR_UNDEF,
	PREPROCESSOR_EMBED, EMBED_IF_EMPTY, EMBED_SUFFIX, EMBED_PREFIX, EMBED_LIMIT,
	PREPROCESSOR_LINE,
	PREPROCESSOR_ERROR,
	PREPROCESSOR_WARNING,
	PREPROCESSOR_PRAGMA,
	PREPROCESSOR_CONCAT,
	PREPROCESSOR_DEFINED,
	
	TOKEN_NEW_LINE,
	PREPROCESSOR_SHARP,
	
	KEYWORD_EXTERN,
	KEYWORD_STATIC,
	KEYWORD_INLINE,
	KEYWORD_ALIGNAS,
	KEYWORD_TYPEDEF,
	KEYWORD_CONSTEXPR,
	KEYWORD_FALSE,
	KEYWORD_NULLPTR,
	KEYWORD_TRUE,
	KEYWORD_REGISTER,
	KEYWORD_RESTRICT,
	KEYWORD_STATIC_ASSERT,
	KEYWORD_THREAD_LOCAL,
	KEYWORD__STATIC_ASSERT,
	KEYWORD__THREAD_LOCAL,
	KEYWORD_TYPEOF,
	KEYWORD_TYPEOF_UNQUAL,
	KEYWORD_VOLATILE,
	KEYWORD__ATOMIC,
	KEYWORD__ALIGNAS,
	KEYWORD__BOOL,
	KEYWORD_LONG,
	KEYWORD_INT,
	KEYWORD_AUTO,
	KEYWORD_BOOL,
	KEYWORD_UNSIGNED,
	KEYWORD_STRUCT,
	KEYWORD_ENUM,
	KEYWORD_UNION,
	KEYWORD_DOUBLE,
	KEYWORD_FLOAT,	
	KEYWORD_CHAR,
	KEYWORD_SHORT,
	KEYWORD_SIGNED,	
	KEYWORD_CONST,
	KEYWORD_VOID,
	KEYWORD_GENERIC,
	KEYWORD_NO_RETURN,
	KEYWORD_COMPLEX,
	KEYWORD_IMAGINARY,
	

	INSTRUCT_WHILE,
	INSTRUCT_FOR,
	INSTRUCT_IF,
	INSTRUCT_ELSE,
	INSTRUCT_GOTO,
	INSTRUCT_BREAK,
	INSTRUCT_CASE,
	INSTRUCT_CONTINUE,
	INSTRUCT_DEFAULT,
	INSTRUCT_DO,
	INSTRUCT_RETURN,
	INSTRUCT_SWITCH,


	INSTRUCT_THREE_DOT,
	INSTRUCT_SEMICOLOMN,
	
	OPERATOR_PLUS_EQU,
	OPERATOR_MINUS_EQU,
	OPERATOR_ASSIGN,
	OPERATOR_CMP,
	OPERATOR_DIV_EQU,
	OPERATOR_MUL_EQU,
	OPERATOR_AND,
	OPERATOR_AND_EQU,
	OPERATOR_OR,
	OPERATOR_OR_EQU,
	OPERATOR_XOR,
	OPERATOR_XOR_EQU,
	OPERATOR_PLUS_PLUS,
	OPERATOR_MINUS_MINUS,
	OPERATOR_SHIFTR,
	OPERATOR_SHIFTR_EQU,
	OPERATOR_SHIFTL,
	OPERATOR_SHIFTL_EQU,
	OPERATOR_MOD_EQU,
	OPERATOR_LOGICAL_AND,
	OPERATOR_LOGICAL_OR,
	OPERATOR_NOT_CMP,
	OPERATOR_GT,
	OPERATOR_LT,
	OPERATOR_GT_EQU,
	OPERATOR_LT_EQU,
	OPERATOR_QUESTION,
	OPERATOR_COLOMN,
	OPERATOR_PLUS,
	OPERATOR_MINUS,
	OPERATOR_MOD,
	OPERATOR_DIV,
	OPERATOR_MUL,	
	OPERATOR_ALIGNOF,
	OPERATOR__ALIGNOF,
	OPERATOR_SIZEOF,	
	OPERATOR_INVERT,		
	OPERATOR_NOT,
	OPERATOR_ARROW,
	OPERATOR_DOT,
	OPERATOR_OPEN_BRACKET,
	OPERATOR_CLOSE_BRACKET,
	OPERATOR_OPEN_PAR,
	OPERATOR_CLOSE_PAR,

	OPERATOR_COMMA,
	
	OPERATOR_UNARY_PLUS,
	OPERATOR_UNARY_MINUS,
	OPERATOR_DEREF,
	OPERATOR_ADDRESSOF,
	OPERATOR_PRE_MINUS_MINUS,
	OPERATOR_PRE_PLUS_PLUS,
	OPERATOR_POST_PLUS_PLUS,
	OPERATOR_POST_MINUS_MINUS
	
} Type;

enum LexerState {
	STR_MOD , FILE_MOD
};

typedef unsigned int UINT;
typedef unsigned short USHORT;
typedef unsigned char UCHAR;
typedef unsigned long long ULONG;
typedef unsigned short uint16_t;

#pragma pack(push, 1)
struct PE {

    // 32 bit Structure of PE 
    UINT Signature;
    
    // COFF Header
    USHORT Machine;
    USHORT NumberOfSections;
    UINT TimeDateStamp;
    UINT PointerToSymbolTable;
    UINT NumberOfSymbolTable;
    USHORT SizeOfOptionalHeader; // 0xF0 in 64 bit  , 0xE0 in 32 bit
    USHORT Characteristics;
    
    // Optional header start
    // Standard COFF Fields
    USHORT Magic; // 0x10B
    UCHAR MajorLinkerVersion;
    UCHAR MinorLinkerVersion;
    UINT SizeOfCode;
    UINT SizeOfInitializedData;
    UINT SizeOfUninitializedData;
    UINT AddressOfEntryPoint; // will be offset of "main" function
    UINT BaseOfCode;
    UINT BaseOfData;

    // Windows Specific Fields
    UINT ImageBase;  // switch to 64bit , delete BaseOfData
    UINT SectionAlignment;
    UINT FileAlignment;
    USHORT MajorOperatingSystemVersion;
    USHORT MinorOperatingSystemVersion;
    USHORT MajorImageVersion;
    USHORT MinorImageVersion;
    USHORT MajorSubsystemVersion;
    USHORT MinorSubsystemVersion;
    UINT Win32VersionValue; // zeros filled
    UINT SizeOfImage; // Important
    UINT SizeOfHeaders; // Important
    UINT CheckSum;
    USHORT Subsystem; // GUI or Console
    USHORT DllCharacteristics;
    UINT SizeOfStackReserve;  // switch to 64bit
    UINT SizeOfStackCommit;  // switch to 64bit
    UINT SizeOfHeapReserve;  // switch to 64bit
    UINT SizeOfHeapCommit; // switch to 64bit
    UINT LoaderFlags; // Zeros filled
    UINT NumberOfRvaAndSizes; // 0x10 

    // DataDirectories   
    UINT ExportTable; // RVA    
    UINT SizeOfExportTable;

    UINT ImportTable;
    UINT SizeOfImportTable;

    UINT ResourceTable;
    UINT SizeOfResourceTable;

    UINT ExceptionTable;
    UINT SizeOfExceptionTable;

    UINT CertificateTable;
    UINT SizeOfCertificateTable;

    UINT BaseRelocationTable;
    UINT SizeOfBaseRelocationTable;

    UINT Debug;
    UINT SizeOfDebug;

    UINT ArchitectureData;
    UINT SizeOfArchitectureData;

    UINT GlobalPtr;   UINT ZERO1;

    UINT TLSTable;
    UINT SizeOfTLSTable;

    UINT LoadConfigTable;
    UINT SizeOfLoadConfigTable; 

    UINT BoundImport;
    UINT SizeOfBoundImport;

    UINT ImportAddressTable;
    UINT SizeOfImportAddressTable;

    UINT DelayImportDescriptor;
    UINT SizeOfDelayImportDescriptor;

    UINT CLRRuntimeHeader;
    UINT SizeOfCLRRuntimeHeader;

    UINT ZERO2;   UINT ZERO3;
    // Optional header end
};

struct PESection {
    char name[8];
    unsigned int VirtualSize;
    unsigned int VirtualAddress;
    unsigned int SizeOfRawData;
    unsigned int PointerToRawData;
    unsigned int PointerToRelocations;
    unsigned int PointerToLinenumbers;
    unsigned short NumberOfRelocations;
    unsigned short NumberOfLinenumbers;
    unsigned int Characteristics;
};
#pragma pack(pop)

typedef struct IncludeContext {
	char filename[128];
	int len;
	int i;
	int line; 
	int last_line;
} IncludeContext;

typedef struct Symbol {
	union {
        int macro_offset;
        int mem_offset;
        size_t c1;
        double c2;
        float c3;
    } info ; 
	
	int id;
    int type;
} Symbol ;

typedef struct Token {	
	union {
		size_t c1;
		double c2;
		float c3;
		int mem_offset; 
		int symbol_index;
	} info ;

	int type;
} Token ;

void print_line(CompilerMemory *cm) {
		
	const unsigned char *source = cm->source;	
	IncludeContext *s = cm->include + cm->include_index - 1;
	const char *filename = s->filename;
	int start = s->last_line;
	int end = s->i;
	int line = s->line;
	
	printf(COLOR_ACADEMIC("Error occured in the file : %s , Line : %d\n"), filename, line);
	printf(COLOR_INFO("\n\t\t%.*s\n"),end - start, source + start);		

}

typedef struct {

	Token t;
	unsigned char source[512*1024];
	
	Token operator[64];
	Token operand[64];
	
	Token macros[8 * 1024];
	short macros_index;
	
	Symbol symbol[16 * 1024];
	short symbol_index;
	
	unsigned char opcode[16 * 1024];
	short opcode_index;
	
	unsigned char data[16 * 1024];
	short data_index;
	
	IncludeContext include[4 * 1024];
	short include_index;
		
	short parser_state;
	short lexer_state;
	short stack_limit;

} CompilerMemory;






