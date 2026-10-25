#include <stdint.h>
#include <string.h>

/*
 * lib386/system/cpu.asm's words, as its ProcessorIdentification leaves
 * them under DOS on an Intel Pentium MMX (P55C, stepping 3): Chooser
 * then gives the game the forms for MMX. The game's /Cpu parameters
 * change them after (dispcpu.c's ParamsCPU). cpu.h declares the
 * structures without tags: this file, which leaves it out, gives each
 * the same layout.
 */

struct
{
	uint32_t	Stepping		:4;
	uint32_t	Model			:4;
	uint32_t	Family			:4;
	uint32_t	Type			:2;
	uint32_t	FPU			:1;
	uint32_t	CPUID			:1;
	uint32_t	Manufacturer		:4;
	uint32_t	CacheWriteBack		:1;
	uint32_t	CacheAllocOnWrite	:1;
	uint32_t	CacheDisabled		:1;
	uint32_t	Undefined		:9;
} ProcessorSignature;

struct
{
	uint32_t	FPUOnChip			:1;
	uint32_t	VitualModeExtensions		:1;
	uint32_t	DebugExtensions			:1;
	uint32_t	PageSizeExtensions		:1;
	uint32_t	TimeStampCounter		:1;
	uint32_t	ModelSpecificRegisters		:1;
	uint32_t	PhysicalAddressExtensions	:1;
	uint32_t	MachineCheckException		:1;
	uint32_t	CMPXCHG8BInstruction		:1;
	uint32_t	APIC				:1;
	uint32_t	Reserved1			:2;
	uint32_t	MemoryTypeRangeRegisters	:1;
	uint32_t	GlobalPagingExtensions		:1;
	uint32_t	MachineCheckArchitecture	:1;
	uint32_t	ConditionalMoveInstruction	:1;
	uint32_t	Reserved2			:7;
	uint32_t	MMX				:1;
	uint32_t	Reserved3			:8;
} ProcessorFeatureFlags;

typedef struct
{
	uint32_t	Entries		:16;
	uint32_t	Ways		:8;
	uint32_t	Reserved	:8;
} TLB;

typedef struct
{
	uint32_t	LineSize	:8;
	uint32_t	Tags		:4;
	uint32_t	Ways		:4;
	uint32_t	Size		:16;
} CACHE;

TLB	Processor4KBDataTLB;
TLB	Processor4KBInstructionTLB;
TLB	Processor4MBDataTLB;
TLB	Processor4MBInstructionTLB;
CACHE	ProcessorL1DataCache;
CACHE	ProcessorL1InstructionCache;
CACHE	ProcessorL2Cache;
char	ProcessorManufacturerIDString[13];

enum
{
	Signature = 0x11C543,	/* model 543h, the FPU, CPUID, Intel, the cache write-back */
	Features = 0x008001BF,	/* CPUID's: the FPU, VME, DE, PSE, TSC, MSR, MCE, CX8, MMX */
	Cache = 0x00104120,	/* each L1: 16 KB, 4 ways, a tag, lines of 32 bytes */
	Tlb4k = 0x00040040,	/* the data's: 64 entries, 4 ways */
	Tlb4m = 0x00040008,	/* 8 entries, 4 ways */
	Tlbcode = 0x00040020,	/* the code's 4 KB pages: 32 entries, 4 ways */
};

/* v's 32 bits into a word of cpu.asm's */
static void
word(void *w, uint32_t v)
{
	memcpy(w, &v, sizeof v);
}

/* ProcessorIdentification is cpu.asm's ProcessorIdentification: the Pentium MMX's words. */
void
ProcessorIdentification(void)
{
	word(&ProcessorSignature, Signature);
	word(&ProcessorFeatureFlags, Features);
	memcpy(ProcessorManufacturerIDString, "GenuineIntel", 13);
	word(&Processor4KBDataTLB, Tlb4k);
	word(&Processor4MBDataTLB, Tlb4m);
	word(&Processor4KBInstructionTLB, Tlbcode);
	word(&Processor4MBInstructionTLB, 0);
	word(&ProcessorL1DataCache, Cache);
	word(&ProcessorL1InstructionCache, Cache);
	word(&ProcessorL2Cache, 0);
}
