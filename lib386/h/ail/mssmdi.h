/*
 * mssmdi.h: the port's MIDI driver, which stands for the .MDI driver
 * MSS 3.6B loaded on DOS and called in real mode. Read after mss.h and
 * mssdig.h.
 *
 * A driver is an image in memory, as a .MDI file was: an Mdidriver, a
 * Digdriver first whose VDI_HDR holds "AIL3MDI" in its ID, its device's
 * name in dev_name, and 0 in num_IO_configurations and
 * environment_string, and whose ddt and dst are NULL, then the MIDI
 * driver's tables. The port installs it with
 * AIL_install_MDI_driver_image(&m, sizeof m, &io), io the device's I/O
 * parameters. MSS copies the image and calls the copy's call with a
 * request's registers, as mssdig.h says, the driver's Digdriver the
 * copy's first member. The driver answers in them, AX its result:
 *
 *	DRV_INIT		the driver loaded
 *	DRV_GET_INFO		MSS reads ddt and dst after it
 *	DRV_SERVE		hdr.service_rate times a second, where it is above 0
 *	DRV_PARSE_ENV		hdr.IO read from the string in hdr.scratch
 *	DRV_VERIFY_IO		AX 1 where hdr.IO names the device, 0 otherwise
 *	DRV_INIT_DEV		the device set up at hdr.IO
 *	DRV_SHUTDOWN_DEV	the device let go
 *	MDI_INIT_INS_MGR	AX 1 where the instruments are ready, 0 otherwise
 *	MDI_MIDI_XMIT		the CX messages in dst->MIDI_data sent: a status
 *				and its data, 2 or 3 bytes, each, or a system
 *				exclusive message alone
 *	MDI_INSTALL_T_SET	the timbres of the TIMB chunk in dst->MIDI_data
 *				installed, from the file in dst->GTL_filename
 *				where it names one: AX 1, or 0 and in BX the
 *				bank, high, and the patch of the first missing
 *	MDI_GET_T_STATUS	AX 1 where the timbre of bank CH and patch CL
 *				is installed, 0 otherwise
 *	MDI_PROT_UNPROT_T	the timbre of bank CH and patch CL protected,
 *				for DX 1, or freed, for DX 0
 *
 * A TIMB chunk is "TIMB", its size in 4 bytes from the most significant,
 * the count of its timbres in 2 bytes from the least, then each timbre's
 * patch and bank. MSS leaves the other registers of MDI_MIDI_XMIT as its
 * stack held them, and the driver reads CX alone. It serves the
 * sequences on a timer at MDI_SERVICE_RATE that msstick runs.
 *
 * The tables' addresses of strings are real-mode ones, which linearof
 * turns into DOS's memory below 1 MB, or 0 for none.
 */

/* the requests of a MIDI driver, in AX */
enum
{
	MDI_HW_VOLUME = 0x500,
	MDI_INIT_INS_MGR = 0x501,
	MDI_MIDI_XMIT = 0x502,
	MDI_INSTALL_T_SET = 0x503,
	MDI_GET_T_STATUS = 0x504,
	MDI_PROT_UNPROT_T = 0x505,
	MDI_VSE = 0x506,
};

typedef struct _MDI_DDT MDI_DDT;
typedef struct _MDI_DST MDI_DST;
typedef struct Mdidriver Mdidriver;

/* the driver's description table */
struct _MDI_DDT
{
	U32	library_environment;	/* the real-mode address of the name of the environment's variable of the library's directory */
	U32	GTL_suffix;	/* that of the suffix of the timbres' file, after MSS's prefix */
	U16	num_voices;
	U16	max_melodic_channel;
	U16	min_melodic_channel;
	U16	percussion_channel;
};

/* the driver's state table, MSS's to write */
struct _MDI_DST
{
	char	library_directory[128];	/* the variable's value */
	char	GTL_filename[128];	/* the timbres' file, the prefix and the suffix */
	U8	MIDI_data[512];	/* the messages to send, a TIMB chunk */
};

/* a MIDI driver in memory */
struct Mdidriver
{
	Digdriver	d;
	MDI_DDT	*ddt;
	MDI_DST	*dst;
};
