/*
 * mssdig.h: the port's digital driver, which stands for the .DIG driver
 * MSS 3.6B loaded on DOS and called in real mode. Read after mss.h.
 *
 * A driver is an image in memory, as a .DIG file was: a Digdriver, its
 * VDI_HDR first, with "AIL3DIG" in its ID, its device's name in
 * dev_name, and 0 in num_IO_configurations and environment_string,
 * which on DOS held real-mode addresses. The port installs it with
 * AIL_install_DIG_driver_image(&d, sizeof d, &io), io the device's I/O
 * parameters. MSS copies the image, as it copied a driver into DOS's
 * memory, and calls the copy's call with a request's registers: the
 * request in AX, the driver's number in BX, the arguments in CX, DX, SI
 * and DI. The driver answers in them, AX its result, as int 66h
 * answered:
 *
 *	DRV_INIT		the driver loaded
 *	DRV_GET_INFO		MSS reads ddt and dst after it
 *	DRV_SERVE		hdr.service_rate times a second, where it is above 0
 *	DRV_PARSE_ENV		hdr.IO read from the string in hdr.scratch
 *	DRV_VERIFY_IO		AX 1 where hdr.IO names the device, 0 otherwise
 *	DRV_INIT_DEV		the device set up at hdr.IO
 *	DRV_SHUTDOWN_DEV	the device let go
 *	DIG_START_P_CMD		the half buffers played in turn, at the rate
 *				in CX, in hertz, and the format in DX, DIG_F_
 *	DIG_STOP_P_REQ		the playback stopped
 *	DIG_VSE			DX the half just filled, after each, where the
 *				format's flags hold DIG_BUFFER_SERVICE
 *
 * The driver plays the formats ddt lists, at their rates, from the two
 * half buffers whose addresses MSS writes in dst before it starts the
 * playback. As the driver starts a half, it writes its number, 0 or 1,
 * in dst->active_buffer, and MSS's service, a timer at
 * DIG_SERVICE_RATE that msstick runs, merges the samples playing into
 * the other half. A port that plays the halves on its own clock calls
 * digserve itself after it writes active_buffer.
 */

/* the requests of a driver, in AX */
enum
{
	DRV_INIT = 0x300,
	DRV_GET_INFO = 0x301,
	DRV_SERVE = 0x302,
	DRV_PARSE_ENV = 0x303,
	DRV_VERIFY_IO = 0x304,
	DRV_INIT_DEV = 0x305,
	DRV_SHUTDOWN_DEV = 0x306,
	DIG_HW_VOLUME = 0x400,
	DIG_START_P_CMD = 0x401,
	DIG_STOP_P_REQ = 0x402,
	DIG_START_R_CMD = 0x403,
	DIG_STOP_R_REQ = 0x404,
	DIG_VSE = 0x405,
};

typedef struct _VDI_CALL VDI_CALL;
typedef struct _DIG_MODE DIG_MODE;
typedef struct _DIG_DDT DIG_DDT;
typedef struct _DIG_DST DIG_DST;
typedef struct Digdriver Digdriver;

/* a request's registers */
struct _VDI_CALL
{
	S16	AX;
	S16	BX;
	S16	CX;
	S16	DX;
	S16	SI;
	S16	DI;
};

/* how a driver plays a format */
struct _DIG_MODE
{
	U16	min_sample_rate;	/* in hertz */
	U16	nom_sample_rate;
	U16	max_sample_rate;
	U16	min_DMA_half_buffer_size;	/* in bytes */
	U16	max_DMA_half_buffer_size;
	U32	flags;	/* DIG_PCM_, DIG_BUFFER_SERVICE, DIG_DUAL_DMA */
};

/* the formats a driver plays: its description table */
struct _DIG_DDT
{
	U8	format_supported[16];	/* 1 for each DIG_F_ it plays */
	DIG_MODE	format_data[16];
};

/* a driver's state table */
struct _DIG_DST
{
	void	*DMA_buffer_A;	/* the half buffers, MSS's */
	void	*DMA_buffer_B;
	S16	active_buffer;	/* the half playing, the driver's: -1 before the first */
};

/* a digital driver in memory */
struct Digdriver
{
	VDI_HDR	hdr;
	DIG_DDT	*ddt;
	DIG_DST	*dst;
	void	(*call)(Digdriver *d, VDI_CALL *r);
};

void	digserve(HDIGDRIVER dig);
