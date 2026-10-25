/* arena.c's: memory the image and ours each have at one address */
extern uint8_t	*arena;		/* the side running's */
extern uint8_t	*arenas[2];	/* the image's and ours, always */
extern size_t	narena;		/* their bytes */
void	arenareserve(void);
void	arenainit(size_t);
void	arenaside(int);
int	arenaprobe(void (*)(void), unsigned);
