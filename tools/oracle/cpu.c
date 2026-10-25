#include <stdint.h>
#include <string.h>
#include <system/adeline.h>

/*
 * cpu.asm's ProcessorSignature and ProcessorFeatureFlags, which the
 * assembly's detection sets and the port takes from lba2.cfg: here the
 * tests set them, in the layout of system/cpu.h, which this file leaves
 * out, its structures having no tags.
 */
struct
{
	U32	Stepping		:4;
	U32	Model			:4;
	U32	Family			:4;
	U32	Type			:2;
	U32	FPU			:1;
	U32	CPUID			:1;
	U32	Manufacturer		:4;
	U32	CacheWriteBack		:1;
	U32	CacheAllocOnWrite	:1;
	U32	CacheDisabled		:1;
	U32	Undefined		:9;
} ProcessorSignature;

struct
{
	U32	FPUOnChip			:1;
	U32	VitualModeExtensions		:1;
	U32	DebugExtensions			:1;
	U32	PageSizeExtensions		:1;
	U32	TimeStampCounter		:1;
	U32	ModelSpecificRegisters		:1;
	U32	PhysicalAddressExtensions	:1;
	U32	MachineCheckException		:1;
	U32	CMPXCHG8BInstruction		:1;
	U32	APIC				:1;
	U32	Reserved1			:2;
	U32	MemoryTypeRangeRegisters	:1;
	U32	GlobalPagingExtensions		:1;
	U32	MachineCheckArchitecture	:1;
	U32	ConditionalMoveInstruction	:1;
	U32	Reserved2			:7;
	U32	MMX				:1;
	U32	Reserved3			:8;
} ProcessorFeatureFlags;

/* Our CPU as the signature and the flags of words sig and flags give it. */
void
cpuwords(uint32_t sig, uint32_t flags)
{
	memcpy(&ProcessorSignature, &sig, sizeof sig);
	memcpy(&ProcessorFeatureFlags, &flags, sizeof flags);
}
