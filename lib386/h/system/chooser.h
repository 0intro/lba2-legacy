/*
 * chooser.asm's, for the translations of the routines that pick the form
 * of a computation that suits the CPU (rot3d.asm and its kin).
 */

extern VOID_FUNC	*Chooser_RtnMF;	/* the form for MMX and the 387, if any */
extern VOID_FUNC	*Chooser_RtnM;	/* for MMX */
extern VOID_FUNC	*Chooser_RtnF;	/* for the 387 */
extern VOID_FUNC	*Chooser_RtnI;	/* for integers alone */

VOID_FUNC	*Chooser(void);
